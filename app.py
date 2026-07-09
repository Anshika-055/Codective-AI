import os
import re
import json
import time
import random
import hashlib
import logging
import datetime
from auth import oauth

from io import BytesIO
from dotenv import load_dotenv
from flask import Flask, request, jsonify, session, render_template, redirect, url_for, flash, send_file
from flask_cors import CORS
from flask_login import LoginManager, login_required, current_user
from werkzeug.utils import secure_filename

import numpy as np
from openai import OpenAI

from similarity_analyzer import SimilarityAnalyzer, compute_cluster_data

from ai_detector_local import AIDetectorLocal
from database import db, User, Assignment, Submission, SimilarityResult
from auth import auth as auth_blueprint
from student import student as student_blueprint
from teacher import teacher as teacher_blueprint
from config import Config
from claude_detector import detect_ai_with_claude
from fusion import fuse_scores


# Remove any proxy env variables that break OpenAI httpx client
for var in ["HTTP_PROXY", "HTTPS_PROXY", "http_proxy", "https_proxy", "ALL_PROXY", "all_proxy"]:
    if var in os.environ:
        del os.environ[var]

# -------------------------
# CONFIGURATION
# -------------------------
load_dotenv()

app = Flask(__name__)
app.config.from_object(Config)
oauth.init_app(app)

# Initialize database
db.init_app(app)

# Initialize Flask-Login
login_manager = LoginManager()
login_manager.init_app(app)
login_manager.login_view = 'auth.login'

@login_manager.user_loader
def load_user(user_id):
    return User.query.get(user_id)

CORS(app)

logging.basicConfig(level=logging.INFO)
logger = logging.getLogger(__name__)

# Initialize OpenAI client
client = OpenAI(api_key=os.getenv("OPENAI_API_KEY"))

# Initialize Local AI Detector
ai_detector = AIDetectorLocal()
ai_detector.threshold = 0.6  # Lowered for more sensitivity

UPLOAD_FOLDER = app.config['UPLOAD_FOLDER']
ALLOWED_EXTENSIONS = app.config['ALLOWED_EXTENSIONS']
CACHE_DIR = app.config['CACHE_DIR']
os.makedirs(UPLOAD_FOLDER, exist_ok=True)
os.makedirs(CACHE_DIR, exist_ok=True)
CACHE_TTL_SECONDS = app.config['CACHE_TTL_SECONDS']

# Register blueprints
app.register_blueprint(auth_blueprint)
app.register_blueprint(student_blueprint)
app.register_blueprint(teacher_blueprint)

# -------------------------
# HELPERS
# -------------------------
def detect_language(filename):
    ext = filename.lower().rsplit('.', 1)[-1]
    return {
        'c': 'c',
        'cpp': 'cpp',
        'java': 'java',
        'py': 'python'
    }.get(ext)

def allowed_file(filename):
    return '.' in filename and filename.rsplit('.', 1)[1].lower() in ALLOWED_EXTENSIONS

def extract_text_from_pdf(file):
    import PyPDF2
    pdf_reader = PyPDF2.PdfReader(file)
    text = ""
    for page in pdf_reader.pages:
        text += page.extract_text() or ""
    return text

def _question_hash(question):
    return hashlib.sha256(question.encode('utf-8')).hexdigest()

def _cache_path(qhash):
    return os.path.join(CACHE_DIR, f"{qhash}.json")

def _load_cached_references(qhash):
    path = _cache_path(qhash)
    if not os.path.exists(path):
        return None
    try:
        with open(path, 'r', encoding='utf-8') as f:
            data = json.load(f)
        if time.time() - data.get('ts', 0) > CACHE_TTL_SECONDS:
            return None
        return data.get('references')
    except:
        return None

def _save_cached_references(qhash, refs):
    path = _cache_path(qhash)
    with open(path, 'w', encoding='utf-8') as f:
        json.dump({'ts': time.time(), 'references': refs}, f)

# -------------------------
# ROUTES
# -------------------------
@app.route('/')
def index():
    if current_user.is_authenticated:
        if current_user.is_teacher:
            return redirect(url_for('teacher.dashboard'))
        else:
            return redirect(url_for('student.dashboard'))
    return render_template('index.html')

# -------------------------
# MULTI-PROMPT AI REFERENCE GENERATION
# -------------------------
def generate_reference_solutions(question, language, n_variants=5, use_cache=True):

    qhash = _question_hash(question)
    if use_cache:
        cached = _load_cached_references(qhash)
        if cached:
            logger.info("✅ Using cached reference solutions")
            return cached

    prompts = [
    f"You are an expert {language} programmer. Write a clean, well-commented solution for:\n\n{question}",
    f"As a competitive programmer, write an optimized and readable {language} solution for:\n\n{question}",
    f"As a {language} mentor, explain the logic using comments and best practices for:\n\n{question}",
    f"Write a compact, efficient {language} solution for:\n\n{question}\n\nDo not include comments.",
    f"Write a modular, maintainable {language} solution with minimal comments for:\n\n{question}"
]

    selected_prompts = random.sample(prompts, min(n_variants, len(prompts)))
    generated = []

    for idx, prompt in enumerate(selected_prompts):
        try:
            logger.info(f"🧠 Generating reference {idx+1}/{n_variants}")
            response = client.chat.completions.create(
                model="gpt-3.5-turbo",
                messages=[
                    {"role": "system", "content": "You are an expert C programmer."},
                    {"role": "user", "content": prompt}
                ],
                temperature=0.2,
                max_tokens=1500
            )
            content = response.choices[0].message.content.strip()
            generated.append(content)
        except Exception as e:
            logger.error(f"❌ OpenAI generation error: {e}")

    if not generated:
        raise Exception("No reference solutions could be generated.")

    _save_cached_references(qhash, generated)
    return generated

# -------------------------
# AI SIMILARITY DETECTION (BOOSTED STRUCTURE + LOGIC)
# -------------------------
def detect_ai_similarity(student_code, question, language, difficulty='medium', n_variants=5):
    try:
        refs = generate_reference_solutions(
    question,
    language,
    n_variants,
    use_cache=True
)

    except Exception as e:
        return {'error': f"Reference generation failed: {e}"}

    best_score = -1
    best_match = None
    results = []

    for idx, ref in enumerate(refs):
        try:
            sim = SimilarityAnalyzer.calculate_similarity(
            student_code,
            ref,
            question,
            language=language,
            difficulty=difficulty
        )
           # Heavier weight on structure & logic
            structure_boost = sim.get('structure', 0.0) * 0.20
            logic_boost = sim.get('logic', 0.0) * 0.10
            overall = float(sim.get('overall', 0.0)) + structure_boost + logic_boost
            overall = min(overall, 1.0)

            results.append({'variant': idx+1, 'overall': overall, 'similarity': sim, 'reference_solution': ref})
            if overall > best_score:
                best_score = overall
                best_match = {'variant': idx+1, 'similarity': sim, 'reference_solution': ref}
        except Exception as e:
            logger.error(f"❌ Similarity error variant {idx+1}: {e}")

    avg_similarity = float(np.mean([r['overall'] for r in results])) if results else 0.0
    highest_similarity = float(best_score) if best_score >= 0 else 0.0

    return {
        'highest_similarity': highest_similarity,
        'average_similarity': avg_similarity,
        'best_match': best_match,
        'all_variants': results
    }

# -------------------------
# UPLOAD QUESTION
# -------------------------
@app.route('/api/upload-question', methods=['POST'])
@login_required
def upload_question():
    try:
        if 'file' not in request.files:
            return jsonify({'success': False, 'error': 'No file provided'}), 400

        file = request.files['file']
        if file.filename == '':
            return jsonify({'success': False, 'error': 'No file selected'}), 400

        if not allowed_file(file.filename):
            return jsonify({'success': False, 'error': 'Invalid file type'}), 400

        filename = secure_filename(file.filename)
        path = os.path.join(UPLOAD_FOLDER, filename)
        file.save(path)

        if filename.lower().endswith('.pdf'):
            with open(path, 'rb') as f:
                text = extract_text_from_pdf(f)
        else:
            with open(path, 'r', encoding='utf-8') as f:
                text = f.read()

        session['question'] = text
        preview = text[:200] + "..." if len(text) > 200 else text
        return jsonify({'success': True, 'filename': filename, 'preview': preview})

    except Exception as e:
        logger.error(f"Error uploading question: {e}", exc_info=True)
        return jsonify({'success': False, 'error': str(e)}), 500

# -------------------------
# AI DETECTION (HYBRID CONFIDENCE + 3 LABELS)
# -------------------------
@app.route('/api/ai-detection', methods=['POST'])
@login_required
def ai_detection():
    try:
        # --- 1. Validate file ---
        if 'file' not in request.files:
            return jsonify({'error': 'No file provided'}), 400

        file = request.files['file']
        if file.filename == '':
            return jsonify({'error': 'No file selected'}), 400

        ALLOWED_CODE_EXTS = ('.c', '.cpp', '.java', '.py')

        if not file.filename.lower().endswith(ALLOWED_CODE_EXTS):
            return jsonify({
                'error': 'Invalid file type. Only .c, .cpp, .java, .py accepted.'
            }), 400
        ext = file.filename.lower().rsplit('.', 1)[-1]

        language = {
                'c': 'c',
                'cpp': 'cpp',
                'java': 'java',
                'py': 'python'
            }.get(ext)


        # --- 2. Determine assignment ID (frontend must send it) ---
        assignment_id = request.form.get("assignment_id")
        if not assignment_id:
            return jsonify({"error": "Missing assignment_id"}), 400

        assignment = Assignment.query.get(assignment_id)
        if not assignment:
            return jsonify({"error": "Assignment not found"}), 404

        # --- 3. Load question from DB instead of session ---
        question = assignment.description.strip()
        if not question:
            return jsonify({'error': 'This assignment has no question text.'}), 400

        # --- 4. Save student code ---
        filename = secure_filename(file.filename)
        path = os.path.join(UPLOAD_FOLDER, filename)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        file.save(path)

        with open(path, 'r', encoding='utf-8') as f:
            student_code = f.read()

        # --- 5. Local model check ---
        try:
            local_conf, is_ai_local = ai_detector.predict(student_code)
            logger.info(f"Local model confidence={local_conf:.3f}")
        except Exception as e:
            logger.warning(f"Local model error: {e}")
            local_conf, is_ai_local = 0.0, False

        # --- 6. API similarity check ---
            # --- 6. API similarity check ---
        api_result = detect_ai_similarity(
    student_code,
    question,
    language,
    assignment.difficulty
)

        if 'error' in api_result:
            return jsonify(api_result), 500

        sim = api_result['best_match']['similarity']
        high = api_result['highest_similarity']
        avg = api_result['average_similarity']
        api_conf = float(high)
        # --- 6.5 Detector features (student vs reference) ---
        reference_code = api_result["best_match"]["reference_solution"]

        detector_features = SimilarityAnalyzer.detector_features(
    student_code,
    reference_code
)

        # --- 7. Claude semantic check (ONLY if ambiguous) ---
        claude_conf = 0.0
        claude_result = None

        intermediate_conf = max(local_conf, api_conf)

        if intermediate_conf < 0.75:
            claude_result = detect_ai_with_claude(
                student_code,
                question,
                language,
                similarity_hint=intermediate_conf
            )

            if claude_result and "ai_probability" in claude_result:
                claude_conf = float(claude_result["ai_probability"])
        # --- Step 1: compute similarity (THIS WAS MISSING) ---

# --- Step 2: extract detector features ---

        # --- 8. Final confidence fusion (ALWAYS runs) ---
        fusion_result = fuse_scores(
    local_conf=local_conf,
    similarity_conf=api_conf,
    claude_conf=claude_conf,
    detector_features=detector_features,
    language=language,
    difficulty=assignment.difficulty
)

        final_conf = fusion_result["ai_probability"]



            # --- 9. Final label ---
        if final_conf >= 0.85:
            label = "AI-generated"
        elif final_conf >= 0.60:
            label = "Possibly AI (Review Manually)"
        else:
            label = "Human-written"

        # --- 10. Build final response (ALWAYS) ---
        response = {
            "ai_probability": round(final_conf, 3),
            "label": label,
            "is_ai_generated": label != "Human-written",
            "language": language,

            "features": {
                "token_similarity": f"{sim['token'] * 100:.1f}%",
                "structure_similarity": f"{sim['structure'] * 100:.1f}%",
                "variable_naming": f"{sim['variable'] * 100:.1f}%",
                "logic_flow": f"{sim['logic'] * 100:.1f}%",
                "comments": f"{sim['comments'] * 100:.1f}%"
            },

            "conclusion": label,
            "reference_solution": api_result["best_match"]["reference_solution"],

            "signals": {
                "local": round(local_conf, 3),
                "openai": round(api_conf, 3),
                "claude": round(claude_conf, 3)
            }
        }


        # --- 11. Optional Claude explanation ---
        if claude_result:
            response["claude_analysis"] = {
                "ai_probability": claude_result.get("ai_probability"),
                "signals": claude_result.get("signals"),
                "explanation": claude_result.get("explanation")
            }

        return jsonify(response)




    except Exception as e:
        logger.error(f"Error in ai_detection: {e}", exc_info=True)
        return jsonify({'error': f"Unexpected error: {e}"}), 500

# -------------------------
# STUDENT SIMILARITY
# -------------------------
@app.route('/api/student-similarity', methods=['POST'])
@login_required
def student_similarity():
    try:
        # 1. Validate files
        if 'files' not in request.files:
            return jsonify({'error': 'No files provided'}), 400

        files = request.files.getlist('files')
        if len(files) < 2:
            return jsonify({'error': 'Upload at least 2 files'}), 400

        # 2. Load files
        ALLOWED_CODE_EXTS = ('.c', '.cpp', '.java', '.py')

        data = []
        for file in files:
            if not file.filename.lower().endswith(ALLOWED_CODE_EXTS):
                continue


            filename = secure_filename(file.filename)
            path = os.path.join(UPLOAD_FOLDER, filename)
            file.save(path)
            def detect_language(filename):
                ext = filename.lower().split('.')[-1]
                return {
                    'c': 'c',
                    'cpp': 'cpp',
                    'java': 'java',
                    'py': 'python'
                }.get(ext, 'unknown')

            with open(path, 'r', encoding='utf-8') as f:
                code = f.read()

            language = detect_language(filename)

            data.append({
                    "filename": filename,
                    "code": code,
                    "language": language   # ✅ THIS IS THE KEY LINE
                })

        if len(data) < 2:
            return jsonify({
                'overall_similarity': 0,
                'pairwise_similarities': [],
                'cluster_data': None,
                'warning': 'Need at least 2 valid C submissions.'
            })

        # ---------------------------
        # 3. Pairwise similarity list
        # ---------------------------
        sims = []
        total = 0
        count = 0
        assignment_id = request.form.get("assignment_id")
        difficulty = "medium"
        question = ""

        if assignment_id:
            assignment = Assignment.query.get(assignment_id)
            if assignment:
                difficulty = assignment.difficulty
                question = assignment.description

        for i in range(len(data)):
            for j in range(i + 1, len(data)):
                language = data[i]['language']
                sim = SimilarityAnalyzer.calculate_similarity(
                    data[i]['code'],
                    data[j]['code'],
                    question,
                    language,
                    difficulty
                )
                sims.append({
                    'file1': data[i]['filename'],
                    'file2': data[j]['filename'],
                    'similarity': sim
                })
                total += sim['overall']
                count += 1

        avg = total / count if count else 0

        # ---------------------------
        # 4. Build similarity matrix
        # ---------------------------
        sim_matrix = []
        for i in range(len(data)):
            row = []
            for j in range(len(data)):
                if i == j:
                    row.append(1.0)
                else:
                    language = data[i]['language']

                    sim = SimilarityAnalyzer.calculate_similarity(
                    data[i]["code"],
                    data[j]["code"],
                    question,
                    language,
                    difficulty
                )["overall"]

                    row.append(sim)
            sim_matrix.append(row)

        # ---------------------------
        # 5. Build submissions list
        # ---------------------------
        submissions_list = []
        for idx, item in enumerate(data, start=1):
            submissions_list.append({
                "id": idx,
                "filename": item["filename"],
                "student": {"username": item["filename"].split('.')[0]},
                "code": item["code"]
            })

        # ---------------------------
        # 6. Compute clusters (NEW)
        # ---------------------------
        try:
            cluster_data = compute_cluster_data(
            submissions_list,
            sim_matrix,
            sims,
            difficulty=difficulty
        )
        except Exception as e:
            print("CLUSTER ERROR:", e)
            cluster_data = None

        # ---------------------------
        # 7. Return JSON response
        # ---------------------------
        return jsonify({
            'overall_similarity': avg,
            'pairwise_similarities': sims,
            'cluster_data': cluster_data
        })

    except Exception as e:
        logger.error(f"Student similarity error: {e}", exc_info=True)
        return jsonify({'error': f"Unexpected error: {e}"}), 500

# GET SUBMISSION FILE
# -------------------------
@app.route('/api/get_submission_file/<int:submission_id>')
@login_required
def get_submission_file(submission_id):
    submission = Submission.query.get_or_404(submission_id)
    
    # Check if user has access to this submission
    if not current_user.is_teacher or submission.assignment.teacher_id != current_user.id:
        return jsonify({'error': 'Access denied'}), 403
    
    # Check if file exists
    if not os.path.exists(submission.file_path):
        return jsonify({'error': 'File not found'}), 404
    
    # Return file
    return send_file(submission.file_path, as_attachment=True, download_name=submission.filename)

# -------------------------
# TEACHER STATS
# -------------------------
@app.route('/api/teacher/stats')
@login_required
def teacher_stats():
    if not current_user.is_teacher:
        return jsonify({'error': 'Access denied'}), 403
    
    # Get assignments for current teacher
    assignments = Assignment.query.filter_by(teacher_id=current_user.id).all()
    
    # Prepare data for chart
    labels = [assignment.title for assignment in assignments]
    submissions = [len(assignment.submissions) for assignment in assignments]
    
    return jsonify({
        'labels': labels,
        'submissions': submissions
    })

# -------------------------
# MAIN
# -------------------------
if __name__ == '__main__':
    logger.info("🚀 Starting Flask app with hybrid AI detection & improved accuracy...")
    with app.app_context():
        db.create_all()
    app.run(debug=True, use_reloader=False)
