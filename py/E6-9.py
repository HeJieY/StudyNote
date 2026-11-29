import re

text = "who have an apple apple is free free is money you know"

words = re.findall(r'\b[a-zA-Z]+\b', text.lower())
result = {}
for word in words:
    result[word] = result.get(word, 0) + 1

print(result)