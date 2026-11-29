import random

lst = [random.randint(1,1000) for _ in range(50)]
print(lst)
for i in range(48,-1,-2):
    del lst[i]
print(lst)