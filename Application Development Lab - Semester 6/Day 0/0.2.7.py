# Assignment-0.2 Question 7
# Write a python program to design a menu driven program as follows and then
# evaluate any one of the operation according to your choice using switch case
# statement. Area of circle, 2. Area of rectangle, 3. Area of Triangle

import math

print("Menu:")
print("1. Area of Circle")
print("2. Area of Rectangle")
print("3. Area of Triangle")

try:
    choice = int(input("Enter your choice (1-3): "))
    
    match choice:
        case 1:
            r = float(input("Enter radius: "))
            area = math.pi * r * r
            print(f"Area of Circle: {area:.2f}")
        case 2:
            l = float(input("Enter length: "))
            w = float(input("Enter width: "))
            area = l * w
            print(f"Area of Rectangle: {area:.2f}")
        case 3:
            b = float(input("Enter base: "))
            h = float(input("Enter height: "))
            area = 0.5 * b * h
            print(f"Area of Triangle: {area:.2f}")
        case _:
            print("Invalid choice.")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter your choice (1-3): 2
# Enter length: 10
# Enter width: 5
# 
# Output:
# Area of Rectangle: 50.00
