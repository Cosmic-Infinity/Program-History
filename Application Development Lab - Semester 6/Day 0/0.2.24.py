# Assignment-0.2 Question 24
# Write a python program to find the factorial of a number using recursive function

def factorial_recursive(n):
    if n == 0 or n == 1:
        return 1
    else:
        return n * factorial_recursive(n - 1)

try:
    num = int(input("Enter a number: "))
    
    if num < 0:
        print("Factorial does not exist for negatives")
    else:
        fact = factorial_recursive(num)
        print(f"Factorial of {num} is {fact}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter a number: 5
# 
# Output:
# Factorial of 5 is 120
