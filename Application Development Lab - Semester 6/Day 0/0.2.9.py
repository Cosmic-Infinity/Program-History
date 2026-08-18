# Assignment-0.2 Question 9
# Write a python program to generate the number series as follows using while
# loop- 1 4 9............n

try:
    n = int(input("Enter the limit n (value, not count): "))
    i = 1
    while True:
        square = i * i
        if square > n:
            break
        print(square, end=" ")
        i += 1
    print()

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter the limit n (value, not count): 20
# 
# Output:
# 1 4 9 16
