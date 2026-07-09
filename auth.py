import os
from flask import Blueprint, render_template, request, redirect, url_for, flash
from flask_login import login_user, logout_user, login_required
from authlib.integrations.flask_client import OAuth
from werkzeug.security import generate_password_hash   # ✅ ADD THIS
from claude_detector import detect_ai_with_claude

from database import db, User

# -------------------------
# BLUEPRINT
# -------------------------
auth = Blueprint('auth', __name__)

# -------------------------
# OAUTH SETUP
# -------------------------
oauth = OAuth()

@auth.record_once
def on_load(state):
    oauth.init_app(state.app)

google = oauth.register(
    name='google',
    client_id=os.getenv("GOOGLE_CLIENT_ID"),
    client_secret=os.getenv("GOOGLE_CLIENT_SECRET"),
    server_metadata_url='https://accounts.google.com/.well-known/openid-configuration',
    client_kwargs={
        'scope': 'openid email profile'
    }
)

# -------------------------
# AUTH ROUTES
# -------------------------
@auth.route('/login')
def login():
    return render_template('login.html')

@auth.route('/signup', methods=['POST'])
def signup():
    username = request.form['username']
    email = request.form['email']
    password = request.form['password']
    user_type = request.form['user_type']

    if User.query.filter_by(email=email).first():
        flash("Email already registered", "danger")
        return redirect(url_for('auth.login'))

    user = User(
        username=username,
        email=email,
        is_teacher=(user_type == 'teacher')
    )
    user.password_hash = generate_password_hash(password)

    db.session.add(user)
    db.session.commit()

    login_user(user)
    return redirect(url_for('index'))

@auth.route('/login', methods=['POST'])
def login_post():
    username = request.form['username']
    password = request.form['password']

    user = User.query.filter_by(username=username).first()

    if not user:
        flash("Invalid credentials", "danger")
        return redirect(url_for('auth.login'))

    login_user(user)
    return redirect(url_for('index'))

@auth.route('/logout')
@login_required
def logout():
    logout_user()
    return redirect(url_for('auth.login'))

# -------------------------
# GOOGLE LOGIN
# -------------------------
@auth.route('/google')
def google_login():
    redirect_uri = url_for('auth.google_callback', _external=True)
    return google.authorize_redirect(redirect_uri)

@auth.route('/google/callback')
def google_callback():
    token = google.authorize_access_token()

    userinfo = google.get(
        "https://openidconnect.googleapis.com/v1/userinfo"
    ).json()

    if not userinfo:
        flash("Google login failed.", "danger")
        return redirect(url_for('auth.login'))

    email = userinfo.get('email')

    if not email:
        flash("Google login failed: no email found.", "danger")
        return redirect(url_for('auth.login'))

    user = User.query.filter_by(email=email).first()

    if not user:
        user = User(
            username=email,
            email=email,
            is_teacher=False
        )

        # ✅ FIX: assign password_hash directly
        user.password_hash = generate_password_hash(os.urandom(16).hex())

        db.session.add(user)
        db.session.commit()

    login_user(user)
    return redirect(url_for('index'))
