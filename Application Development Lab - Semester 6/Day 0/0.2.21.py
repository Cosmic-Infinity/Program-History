# Assignment-0.2 Question 21
# Write a python program to display the reverse of the given no. using recursive
# function

def reverse_recursive(n, rev=0):
    if n == 0:
        return rev
    else:
        return reverse_recursive(n // 10, rev * 10 + n % 10)

try:
    num = int(input("Enter a number: "))
    
    # Handling negative numbers
    sign = -1 if num < 0 else 1
    num = abs(num)
    
    reversed_num = reverse_recursive(num)
    reversed_num *= sign
    
    print(f"Reversed Number: {reversed_num}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter a number: 1234
# 
# Output:
# Reversed Number: 4321
