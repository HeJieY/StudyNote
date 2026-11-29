def double_index(lst,index):
    length = len(lst)
    if index + 1 > length:
        return lst
    else:
        i = 0
        index_val = lst[index]
        while i < length:

            if lst[i] != index_val:
               lst[i] = lst[i] * 2
               i+=1
            else:
                i+=1
        return lst

lst = [1,3,5,6,6,10,20]
double_index(lst,1)
print(lst)

