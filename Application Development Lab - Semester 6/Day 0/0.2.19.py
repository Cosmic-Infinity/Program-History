# Assignment-0.2 Question 19
# Write a python program to find out HCF and LCM of the given two numbers
# using function

def calculate_hcf(x, y):
    while(y):
        x, y = y, x % y
    return x

def calculate_lcm(x, y):
    hcf = calculate_hcf(x, y)
    return (x * y) // hcf

try:
    num1 = int(input("Enter first number: "))
    num2 = int(input("Enter second number: "))
    
    hcf = calculate_hcf(num1, num2)
    lcm = calculate_lcm(num1, num2)
    
    print(f"HCF of {num1} and {num2} is {hcf}")
    print(f"LCM of {num1} and {num2} is {lcm}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter first number: 12
# Enter second number: 15
# 
# Output:
# HCF of 12 and 15 is 3
# LCM of 12 and 15 is 60
