# Assignment-0.2 Question 2
# Write a python program to check whether the given number is positive or not
# using if...else statement.

try:
    num = float(input("Enter a number: "))
    
    if num >= 0:
        print("The number is positive (or zero).")
    else:
        print("The number is negative.")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter a number: -5
# 
# Output:
# The number is negative.
