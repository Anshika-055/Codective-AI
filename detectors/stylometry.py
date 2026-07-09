import math
from collections import Counter
import re

def entropy(names):
    freq = Counter(names)
    total = sum(freq.values())
    return -sum((c/total)*math.log2(c/total) for c in freq.values())

def identifier_entropy(code):
    names = re.findall(r'\b[a-zA-Z_][a-zA-Z0-9_]*\b', code)
    return entropy(names)
