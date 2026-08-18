# Assignment-0.1 Question 7
# Write an python code to enter two numbers from the keyboard, then swap them
# without using 3rd variable.

try:
    a = int(input("Enter first number (a): "))
    b = int(input("Enter second number (b): "))

    print(f"Before swapping: a = {a}, b = {b}")
    a, b = b, a
    print(f"After swapping: a = {a}, b = {b}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter first number (a): 5
# Enter second number (b): 10
# 
# Output:
# Before swapping: a = 5, b = 10
# After swapping: a = 10, b = 5
