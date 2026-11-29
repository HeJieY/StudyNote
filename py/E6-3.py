import random
pool = [*range(48,58)] + [*range(65,91)] + [*range(97,123)]
i =6
ran = ""
while i > 0:
    ran += chr(random.choice(pool))
    i = i-1
print(ran)