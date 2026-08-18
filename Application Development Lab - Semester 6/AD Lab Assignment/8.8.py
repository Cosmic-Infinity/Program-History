import numpy as np

n = int(input("Enter n: "))
mat = np.zeros((n,n), dtype=int)

for i in range(n):
    for j in range(n):
        if i == j:
            mat[i,j] = 1
        elif i < j:
            mat[i,j] = 2
        else:
            mat[i,j] = 3

print(mat)
print("Row Sums:", mat.sum(axis=1))