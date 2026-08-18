# Assignment-0.2 Question 15
# Write a python program to check whether an integer number is an Armstrong
# number or not. If sum of cubes of each digit of the number is equal to the number
# itself, then the number is called an Armstrong number. For example, 153 = ( 1 * 1
# * 1 ) + ( 5 * 5 * 5 ) + ( 3 * 3 * 3 )

try:
    num = int(input("Enter a number: "))
    
    sum_cubes = 0
    temp = num
    
    while temp > 0:
        digit = temp % 10
        sum_cubes += digit ** 3
        temp //= 10
        
    if num == sum_cubes:
        print(f"{num} is an Armstrong number.")
    else:
        print(f"{num} is not an Armstrong number.")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter a number: 153
# 
# Output:
# 153 is an Armstrong number.
