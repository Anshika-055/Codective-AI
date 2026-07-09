import hashlib

def kgrams(tokens, k=5):
    return [" ".join(tokens[i:i+k]) for i in range(len(tokens)-k+1)]

def hash_kgram(kgram):
    return int(hashlib.md5(kgram.encode()).hexdigest(), 16)

def winnow(tokens, k=5, window=4):
    grams = kgrams(tokens, k)
    hashes = [hash_kgram(g) for g in grams]
    fingerprints = set()

    for i in range(len(hashes) - window + 1):
        fingerprints.add(min(hashes[i:i+window]))

    return fingerprints

def jaccard(fp1, fp2):
    if not fp1 or not fp2:
        return 0.0
    return len(fp1 & fp2) / len(fp1 | fp2)
