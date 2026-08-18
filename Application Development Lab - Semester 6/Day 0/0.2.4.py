# Assignment-0.2 Question 4
# Write a python program to enter two numbers and find out the biggest one.

try:
    num1 = float(input("Enter first number: "))
    num2 = float(input("Enter second number: "))
    
    if num1 > num2:
        print(f"{num1} is the biggest.")
    elif num2 > num1:
        print(f"{num2} is the biggest.")
    else:
        print("Both numbers are equal.")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter first number: 10
# Enter second number: 20
# 
# Output:
# 20.0 is the biggest.
