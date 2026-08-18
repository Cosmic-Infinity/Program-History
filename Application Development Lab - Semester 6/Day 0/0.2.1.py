# Assignment-0.2 Question 1
# Write a python program to analyze the given number is positive using simple if
# statement.

try:
    num = float(input("Enter a number: "))
    
    if num > 0:
        print("The number is positive.")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter a number: 5
# 
# Output:
# The number is positive.
