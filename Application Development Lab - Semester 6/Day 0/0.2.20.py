# Assignment-0.2 Question 20
# Write a python program to evaluate sum of the following series using recursive
# function 1+2+3+................... +N

def sum_recursive(n):
    if n <= 0:
        return 0
    else:
        return n + sum_recursive(n - 1)

try:
    num = int(input("Enter a number N: "))
    if num < 0:
        print("Please enter a positive integer.")
    else:
        total = sum_recursive(num)
        print(f"Sum of series up to {num} is {total}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter a number N: 10
# 
# Output:
# Sum of series up to 10 is 55
