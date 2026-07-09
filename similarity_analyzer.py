import re
import math
import numpy as np
from sklearn.preprocessing import StandardScaler
from sklearn.decomposition import PCA
from sklearn.cluster import KMeans
from sklearn.metrics import silhouette_score

from sklearn.cluster import AgglomerativeClustering

from collections import Counter
from pycparser import c_parser, c_ast
from preprocessing import Preprocessor
from detectors.token_winnowing import winnow, jaccard
from detectors.stylometry import identifier_entropy
from features import embedding_similarity

# C keywords for preprocessing
C_KEYWORDS = [
    'auto', 'break', 'case', 'char', 'const', 'continue', 'default', 'do', 'double', 'else', 'enum',
    'extern', 'float', 'for', 'goto', 'if', 'int', 'long', 'register', 'return', 'short', 'signed',
    'sizeof', 'static', 'struct', 'switch', 'typedef', 'union', 'unsigned', 'void', 'volatile', 'while'
]
def auto_detect_k(embeddings, k_min=2, k_max=8):
    n = len(embeddings)
    if n <= 2: return 1
    if n == 3: return 2
    k_max = min(k_max, n-1)

    best_k = 1
    best_score = -1

    for k in range(k_min, k_max+1):
        try:
            km = KMeans(n_clusters=k, random_state=42)
            labels = km.fit_predict(embeddings)
            score = silhouette_score(embeddings, labels)
            if score > best_score:
                best_score = score
                best_k = k
        except:
            continue

    return max(best_k, 1)
def compute_cluster_data(submissions, embeddings, pairwise_sims=None, difficulty='medium'):
    """
    High-similarity-only clustering:
    Two submissions are in the same cluster only if their similarity >= 0.80.
    """

    # Need pairwise similarity data
    if pairwise_sims is None or len(submissions) < 2:
        return {
            "samples": [],
            "clusters": {},
            "message": "Not enough submissions for similarity clustering."
        }

    n = len(submissions)
    names = [s["student"]["username"] for s in submissions]

    # Build graph (adjacency list)
    graph = {i: [] for i in range(n)}

    for sim in pairwise_sims:
        f1 = sim["file1"]
        f2 = sim["file2"]
        score = sim["similarity"]["overall"]

       # HIGH SIMILARITY RULE (LANGUAGE-AWARE)
        lang_i = submissions[next(idx for idx, s in enumerate(submissions) if s["filename"] == f1)].get("language", "c")

        if difficulty == 'easy':
            threshold = 0.88
        elif difficulty == 'medium':
            threshold = 0.78
        else:
            threshold = 0.68

        if score >= threshold:
            i = next(idx for idx, s in enumerate(submissions) if s["filename"] == f1)
            j = next(idx for idx, s in enumerate(submissions) if s["filename"] == f2)
            graph[i].append(j)
            graph[j].append(i)


    # FIND CONNECTED COMPONENTS
    visited = set()
    clusters = []
    cluster_labels = {}

    def dfs(node, comp):
        visited.add(node)
        comp.append(node)
        for nxt in graph[node]:
            if nxt not in visited:
                dfs(nxt, comp)

    for i in range(n):
        if i not in visited:
            comp = []
            dfs(i, comp)
            clusters.append(comp)

    # Assign cluster IDs
    for cid, comp in enumerate(clusters):
        for idx in comp:
            cluster_labels[idx] = cid

    # PCA coordinates for plotting
    scaler = StandardScaler()
    scaled = scaler.fit_transform(embeddings)
    try:
        coords = PCA(n_components=2).fit_transform(scaled)
    except Exception:
        coords = np.column_stack((scaled[:, 0], np.zeros(n)))

    # Build output
    sample_output = []
    for i, sub in enumerate(submissions):
        sample_output.append({
            "id": sub["id"],
            "student": sub["student"],
            "filename": sub["filename"],
            "x": float(coords[i][0]),
            "y": float(coords[i][1]),
            "cluster": int(cluster_labels[i])
        })

    cluster_info = {
        cid: {
            "label": f"Cluster {cid}: " + ", ".join(names[idx] for idx in comp),
            "size": len(comp)
        }
        for cid, comp in enumerate(clusters)
    }

    return {
        "samples": sample_output,
        "clusters": cluster_info
    }


def cluster_by_similarity(sim_matrix):
    # similarity → distance
    distance_matrix = 1 - np.array(sim_matrix)

    model = AgglomerativeClustering(
        n_clusters=None,
        affinity="precomputed",
        linkage="average",
        distance_threshold=0.50  # group medium/high similarity
    )

    labels = model.fit_predict(distance_matrix)
    return labels

def auto_detect_k(data):
    n = len(data)
    if n <= 2:
        return 1
    elif n <= 4:
        return 2
    else:
        return min(3, n // 2)


class SimilarityAnalyzer:
    @staticmethod
    def levenshtein_distance(s1, s2):
        if len(s1) < len(s2):
            return SimilarityAnalyzer.levenshtein_distance(s2, s1)
        
        if len(s2) == 0:
            return len(s1)
        
        previous_row = range(len(s2) + 1)
        for i, c1 in enumerate(s1):
            current_row = [i + 1]
            for j, c2 in enumerate(s2):
                insertions = previous_row[j + 1] + 1
                deletions = current_row[j] + 1
                substitutions = previous_row[j] + (c1 != c2)
                current_row.append(min(insertions, deletions, substitutions))
            previous_row = current_row
        
        return previous_row[-1]
    
    @staticmethod
    def token_similarity(code1, code2):
        # Tokenize the codes
        tokens1 = re.findall(r'[a-zA-Z_][a-zA-Z0-9_]*|[+\-*/%=&|<>!]+|\d+|\S', code1)
        tokens2 = re.findall(r'[a-zA-Z_][a-zA-Z0-9_]*|[+\-*/%=&|<>!]+|\d+|\S', code2)
        
        # Calculate Jaccard similarity
        set1 = set(tokens1)
        set2 = set(tokens2)
        intersection = set1.intersection(set2)
        union = set1.union(set2)
        
        if not union:
            return 0
        
        return len(intersection) / len(union)
    
    @staticmethod
    def ast_similarity(code1, code2, language='c'):
        # AST only reliable for C
        if language != 'c':
            return SimilarityAnalyzer.token_similarity(code1, code2)

        try:
            parser = c_parser.CParser()
            ast1 = parser.parse(code1)
            ast2 = parser.parse(code2)

            str1 = str(ast1)
            str2 = str(ast2)

            return 1 - (
                SimilarityAnalyzer.levenshtein_distance(str1, str2)
                / max(len(str1), len(str2))
            )
        except:
            return SimilarityAnalyzer.token_similarity(code1, code2)

    @staticmethod
    def variable_similarity(code1, code2):
        # Extract variable names
        variables1 = re.findall(r'[a-zA-Z_][a-zA-Z0-9_]*', code1)
        variables2 = re.findall(r'[a-zA-Z_][a-zA-Z0-9_]*', code2)
        
        # Filter out C keywords
        variables1 = [v for v in variables1 if v not in C_KEYWORDS]
        variables2 = [v for v in variables2 if v not in C_KEYWORDS]
        
        # Calculate Jaccard similarity
        set1 = set(variables1)
        set2 = set(variables2)
        intersection = set1.intersection(set2)
        union = set1.union(set2)
        
        if not union:
            return 0
        
        return len(intersection) / len(union)
    
    @staticmethod
    def logic_similarity(code1, code2):
        # Extract control structures
        control_structures = ['if', 'else', 'for', 'while', 'do', 'switch', 'case']
        
        # Count occurrences of control structures
        counts1 = {cs: code1.count(cs) for cs in control_structures}
        counts2 = {cs: code2.count(cs) for cs in control_structures}
        
        # Calculate similarity based on control structure distribution
        total1 = sum(counts1.values())
        total2 = sum(counts2.values())
        
        if total1 == 0 and total2 == 0:
            return 1.0  # Both have no control structures
        
        if total1 == 0 or total2 == 0:
            return 0.0  # One has control structures, the other doesn't
        
        # Normalize counts
        norm_counts1 = {cs: counts1[cs] / total1 for cs in control_structures}
        norm_counts2 = {cs: counts2[cs] / total2 for cs in control_structures}
        
        # Calculate cosine similarity
        dot_product = sum(norm_counts1[cs] * norm_counts2[cs] for cs in control_structures)
        magnitude1 = math.sqrt(sum(norm_counts1[cs]**2 for cs in control_structures))
        magnitude2 = math.sqrt(sum(norm_counts2[cs]**2 for cs in control_structures))
        
        if magnitude1 == 0 or magnitude2 == 0:
            return 0
        
        return dot_product / (magnitude1 * magnitude2)
    
    @staticmethod
    def comment_similarity(code1, code2):
        # Extract comments (before removing them)
        comments1 = re.findall(r'//.*|/\*.*?\*/', code1, flags=re.DOTALL)
        comments2 = re.findall(r'//.*|/\*.*?\*/', code2, flags=re.DOTALL)
        
        # Combine comments into strings
        comment_str1 = ' '.join(comments1)
        comment_str2 = ' '.join(comments2)
        
        # Calculate similarity based on comment content
        if not comment_str1 and not comment_str2:
            return 1.0  # Both have no comments
        
        if not comment_str1 or not comment_str2:
            return 0.0  # One has comments, the other doesn't
        
        # Calculate Jaccard similarity on comment words
        words1 = set(re.findall(r'\b\w+\b', comment_str1.lower()))
        words2 = set(re.findall(r'\b\w+\b', comment_str2.lower()))
        
        intersection = words1.intersection(words2)
        union = words1.union(words2)
        
        if not union:
            return 0
        
        return len(intersection) / len(union)
    
    @staticmethod
    def calculate_similarity(code1, code2, question=None, language='c', difficulty='medium'):
        processed_code1 = Preprocessor.preprocess(code1)
        processed_code2 = Preprocessor.preprocess(code2)

        len1 = len(processed_code1)
        len2 = len(processed_code2)

        if len1 == 0 and len2 == 0:
            lev_sim = 1.0
        elif len1 == 0 or len2 == 0:
            lev_sim = 0.0
        else:
            lev_sim = 1 - (
                SimilarityAnalyzer.levenshtein_distance(processed_code1, processed_code2)
                / max(len1, len2)
            )

        token_sim = SimilarityAnalyzer.token_similarity(processed_code1, processed_code2)
        var_sim = SimilarityAnalyzer.variable_similarity(code1, code2)
        logic_sim = SimilarityAnalyzer.logic_similarity(code1, code2)
        comment_sim = SimilarityAnalyzer.comment_similarity(code1, code2)

        # ✅ Language-aware AST
        ast_sim = SimilarityAnalyzer.ast_similarity(code1, code2, language)

        # ✅ Language-adaptive weights
        if difficulty == 'easy':
            if language == 'c':
                weights = [0.25, 0.25, 0.15, 0.10, 0.20, 0.05]
            else:
                weights = [0.30, 0.25, 0.10, 0.10, 0.15, 0.10]

        elif difficulty == 'medium':
            if language == 'c':
                weights = [0.15, 0.15, 0.35, 0.15, 0.15, 0.05]
            else:
                weights = [0.20, 0.30, 0.10, 0.15, 0.15, 0.10]

        else:  # hard
            if language == 'c':
                weights = [0.10, 0.10, 0.40, 0.15, 0.20, 0.05]
            else:
                weights = [0.15, 0.35, 0.15, 0.10, 0.15, 0.10]
        overall_similarity = (
            lev_sim * weights[0] +
            token_sim * weights[1] +
            ast_sim * weights[2] +
            var_sim * weights[3] +
            logic_sim * weights[4] +
            comment_sim * weights[5]
        )

                # --- Prevent extreme similarity domination (IMPORTANT) ---
        overall_similarity = max(
            min(overall_similarity, 0.95),
            0.05
        )
                # -----------------------------
        # Difficulty-aware threshold
        # -----------------------------
        difficulty_thresholds = {
            'easy': 0.85,
            'medium': 0.75,
            'hard': 0.65
        }

        threshold = difficulty_thresholds.get(difficulty, 0.75)

        # -----------------------------
        # Adaptive suspicion score
        # Short code naturally overlaps more
        # -----------------------------
        avg_len = (len(code1) + len(code2)) / 2

        if avg_len < 150:
            length_factor = 0.85
        elif avg_len < 400:
            length_factor = 1.0
        else:
            length_factor = 1.1

        difficulty_weight = {
            'easy': 0.90,
            'medium': 1.0,
            'hard': 1.10
        }.get(difficulty, 1.0)

        adaptive_score = overall_similarity * difficulty_weight * length_factor
        adaptive_score = min(adaptive_score, 1.0)

        flagged = adaptive_score >= threshold
        
        if adaptive_score > 0.85:
            confidence_band = "High Risk"
        elif adaptive_score > 0.65:
            confidence_band = "Medium Risk"
        else:
            confidence_band = "Low Risk"
            
        explanation = []

        if token_sim > 0.8:
            explanation.append("High token overlap")

        if ast_sim > 0.8:
            explanation.append("Very similar structure")

        if logic_sim > 0.8:
            explanation.append("Nearly identical control flow")

        if var_sim < 0.3:
            explanation.append("Variable names changed but logic preserved")

        if comment_sim > 0.8:
            explanation.append("Comments are highly similar")

        if not explanation:
            explanation.append("No major suspicious indicators")
            
        
        return {
    'overall': adaptive_score,
    'levenshtein': lev_sim,
    'token': token_sim,
    'structure': ast_sim,
    'variable': var_sim,
    'logic': logic_sim,
    'comments': comment_sim,

    'flagged': flagged,
    'threshold_used': threshold,
    'confidence_band': confidence_band,
    'explanation': ", ".join(explanation),

    'detector_features': SimilarityAnalyzer.detector_features(code1, code2)
}

    
    @staticmethod
    def detector_features(code1, code2):
            """
            Features used for AI / authorship fusion (NOT plagiarism similarity).
            """
            # Token winnowing (lexical plagiarism)
            tokens1 = Preprocessor.tokenize(code1)
            tokens2 = Preprocessor.tokenize(code2)
            token_sim = jaccard(winnow(tokens1), winnow(tokens2))

            # Semantic similarity (CodeBERT + AST stats)
            semantic_sim = embedding_similarity(code1, code2)

            # Stylometry (difference = suspicious)
            style_diff = abs(
                identifier_entropy(code1) - identifier_entropy(code2)
            )
            style_score = min(style_diff, 1.0)

            return {
                "token": token_sim,
                "semantic": semantic_sim,
                "stylometry": style_score
            }

