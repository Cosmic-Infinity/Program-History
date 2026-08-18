st = input("Enter string: ")
res = ""
for i in range(len(st)):
    if i > 1:
        prime = True
        for j in range(2, int(i**0.5)+1):
            if i % j == 0:
                prime = False
                break
        if prime:
            res += st[i]
print("Resultant String:", res[::-1])
