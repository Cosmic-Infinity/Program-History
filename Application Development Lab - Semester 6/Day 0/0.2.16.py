# Assignment-0.2 Question 16
# Write a python program to print the following pattern for n rows. Ex. for n=5
# rows
# 1
# 2 1
# 1 2 3
# 4 3 2 1
# 1 2 3 4 5

try:
    n = int(input("Enter number of rows: "))
    
    for i in range(1, n + 1):
        if i % 2 != 0:
            for j in range(1, i + 1):
                print(j, end=" ")
        else:
            for j in range(i, 0, -1):
                print(j, end=" ")
        print()

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter number of rows: 5
# 
# Output:
# 1 
# 2 1 
# 1 2 3 
# 4 3 2 1 
# 1 2 3 4 5
