# Assignment-0.2 Question 23
# Write a python program to convert decimal into binary using recursive function

def decimal_to_binary(n):
    if n == 0:
        return 0
    else:
        return (n % 2) + 10 * decimal_to_binary(n // 2)

try:
    num = int(input("Enter a decimal number: "))
    
    if num < 0:
        print("Please enter a positive integer.")
    elif num == 0:
        print("Binary: 0")
    else:
        binary = decimal_to_binary(num)
        print(f"Binary: {binary}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter a decimal number: 10
# 
# Output:
# Binary: 1010
