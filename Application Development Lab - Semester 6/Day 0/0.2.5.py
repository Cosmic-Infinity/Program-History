# Assignment-0.2 Question 5
# Write a python program to enter a 3-digits number and check whether it is
# palindrome no. or not?

try:
    num = int(input("Enter a 3-digit number: "))
    
    if 100 <= num <= 999:
        original_num = num
        digit1 = num // 100
        num = num % 100
        digit2 = num // 10
        digit3 = num % 10
        
        reversed_num = (digit3 * 100) + (digit2 * 10) + digit1
        
        if original_num == reversed_num:
            print(f"{original_num} is a Palindrome.")
        else:
            print(f"{original_num} is not a Palindrome.")
    else:
        print("Please enter a valid 3-digit number.")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter a 3-digit number: 121
# 
# Output:
# 121 is a Palindrome.
