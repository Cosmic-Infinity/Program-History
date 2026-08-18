# Assignment-0.1 Question 5
# Write an python code to enter a 3 numbers from the keyboard, then find out sum
# of all the 3 numbers. Write an python code to enter the radius of a circle, then
# calculate the area and circumference of the circle.

import math

print("--- Part 1: Sum of 3 numbers ---")
try:
    n1 = float(input("Enter first number: "))
    n2 = float(input("Enter second number: "))
    n3 = float(input("Enter third number: "))
    print(f"Sum : {n1 + n2 + n3}")
except ValueError:
    print("Invalid input")

print("\n--- Part 2: Circle Area and Circumference ---")
try:
    radius = float(input("Enter radius: "))
    area = math.pi * (radius ** 2)
    circumference = 2 * math.pi * radius
    print(f"Radius: {radius}")
    print(f"Area: {area:.2f}")
    print(f"Circumference: {circumference:.2f}")
except ValueError:
    print("Invalid input")

# Sample Input Output
# Input:
# Enter first number: 10
# Enter second number: 20
# Enter third number: 30
# Enter the radius of the circle: 5
# 
# Output:
# --- Part 1: Sum of 3 numbers ---
# Sum of 10.0, 20.0, and 30.0 is: 60.0
# 
# --- Part 2: Circle Area and Circumference ---
# Radius: 5.0
# Area: 78.54
# Circumference: 31.42
