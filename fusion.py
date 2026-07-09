import math

# Logistic-style fusion for AI probability
# This replaces fixed weighted averaging

def sigmoid(x):
    return 1 / (1 + math.exp(-x))

def fuse_scores(
    local_conf,
    similarity_conf,
    claude_conf,
    detector_features: dict,
    language: str,
    difficulty: str = "medium"
):

    """
    Research-backed probabilistic fusion.
    Normalizes and combines signals.
    """

    # --- Language bias correction ---
    # Python/Java naturally look more "AI-like"
    # --- Language bias correction ---
    lang_bias = {
        "c": -0.1,
        "cpp": -0.05,
        "java": 0.05,
        "python": 0.1
    }.get(language, 0.0)

    # --- Difficulty bias correction ---
    difficulty_bias = {
        "easy": -0.15,
        "medium": 0.0,
        "hard": 0.15
    }.get(difficulty, 0.0)
    # --- Normalize inputs ---
    local = local_conf * 1.5           # local model is conservative
    sim = (similarity_conf - 0.5) * 2  # center similarity around 0
    claude = (claude_conf - 0.5) * 2 if claude_conf > 0 else 0

        # --- Detector-based signals ---
    token_sim = detector_features.get("token", 0.0)          # [0,1]
    semantic_sim = detector_features.get("semantic", 0.0)    # cosine sim
    stylometry = detector_features.get("stylometry", 0.0)    # entropy diff
    edit_score = detector_features.get("edit", 0.0)          # [0,1]

    # Normalize
    token = (token_sim - 0.5) * 2
    semantic = (semantic_sim - 0.5) * 2
    style = stylometry * 1.2
    edit = (0.5 - edit_score) * 2   # fewer edits → more suspicious


    # --- Linear combination (learned-style) ---
    z = (
    1.0 * local +
    1.2 * sim +
    1.4 * claude +
    1.3 * token +
    1.1 * semantic +
    0.8 * style +
    0.9 * edit +
    lang_bias +
    difficulty_bias
)


    # --- Final probability ---
    prob = sigmoid(z)

    return {
        "ai_probability": round(prob, 3),
        "risk_level": (
            "High" if prob > 0.85 else
            "Medium" if prob > 0.6 else
            "Low"
        ),
        "signals_used": {
            "local_model": local_conf,
            "similarity": similarity_conf,
            "claude": claude_conf,
            "token_similarity": token_sim,
            "semantic_similarity": semantic_sim,
            "stylometry": stylometry,
            "edit_score": edit_score,
            "language_bias": lang_bias
        }
    }

