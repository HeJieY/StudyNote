import random

lst = [random.randint(1,1000) for _ in range(20)]
print(lst)
part = sorted(lst[::2],reverse=True)
lst[::2] = part
print(lst)