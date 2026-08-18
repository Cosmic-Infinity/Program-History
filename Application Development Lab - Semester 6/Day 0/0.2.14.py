# Assignment-0.2 Question 14
# Write a python program to reverse the number

try:
    num = int(input("Enter a number: "))
    
    reversed_num = 0
    temp = abs(num) # handle negative
    
    while temp > 0:
        digit = temp % 10
        reversed_num = reversed_num * 10 + digit
        temp //= 10
        
    if num < 0:
        reversed_num = -reversed_num
        
    print(f"Reversed Number: {reversed_num}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter a number: 12345
# 
# Output:
# Reversed Number: 54321
