def ensemble_score(features):
    weights = {
        "token": 0.35,
        "ast": 0.30,
        "entropy": 0.20,
        "edit": 0.15
    }

    score = 0.0
    for k, w in weights.items():
        score += w * features.get(k, 0)

    return score
