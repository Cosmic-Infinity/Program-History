# Assignment-0.2 Question 18
# Write a python program to find out the factorial of a number using function

def factorial(n):
    if n < 0:
        return None
    if n == 0 or n == 1:
        return 1
    result = 1
    for i in range(2, n + 1):
        result *= i
    return result

try:
    num = int(input("Enter a number: "))
    fact = factorial(num)
    
    if fact is None:
        print("Factorial does not exist for negatives")
    else:
        print(f"Factorial of {num} is {fact}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter a number: 5
# 
# Output:
# Factorial of 5 is 120
