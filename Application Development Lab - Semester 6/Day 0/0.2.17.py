# Assignment-0.2 Question 17
# Write a python program to evaluate average of 3 numbers using function

def calculate_average(n1, n2, n3):
    return (n1 + n2 + n3) / 3

try:
    a = float(input("Enter first number: "))
    b = float(input("Enter second number: "))
    c = float(input("Enter third number: "))
    
    avg = calculate_average(a, b, c)
    print(f"Average: {avg:.2f}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter first number: 10
# Enter second number: 20
# Enter third number: 30
# 
# Output:
# Average: 20.00
