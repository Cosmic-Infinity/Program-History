# Assignment-0.2 Question 10
# Write a python program to find out the factorial of the given no. using for loop.

try:
    num = int(input("Enter a number: "))
    
    if num < 0:
        print("Factorial does not exist for negative numbers.")
    elif num == 0:
        print("Factorial of 0 is 1")
    else:
        factorial = 1
        for i in range(1, num + 1):
            factorial = factorial * i
        print(f"Factorial of {num} is {factorial}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter a number: 5
# 
# Output:
# Factorial of 5 is 120
