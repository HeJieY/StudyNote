prices = [568,239,368,425,121,219,834,1263,26]
s = input("Usage:[num1 num2]")
l1 = s.split(" ")
dst = []
for i in prices:
    if int(l1[0]) <= i <= int(l1[1]):
        dst.append(i)
if len(dst) == 0:
    print("没有合适目标")
else:
    dst.sort(reverse=True)
    print(f"从大到小:{dst}")
    dst.sort(reverse=False)
    print(f"从小到大:{dst}")


