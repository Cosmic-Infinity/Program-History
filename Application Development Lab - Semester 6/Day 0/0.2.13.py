# Assignment-0.2 Question 13
# Write a python program to check whether an input integer is perfect number or
# not.

try:
    num = int(input("Enter a number: "))
    
    if num > 0:
        sum_divisors = 0
        for i in range(1, num):
            if num % i == 0:
                sum_divisors += i
        
        if sum_divisors == num:
            print(f"{num} is a Perfect Number.")
        else:
            print(f"{num} is not a Perfect Number.")
    else:
        print("Please enter a positive integer.")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter a number: 6
# 
# Output:
# 6 is a Perfect Number.
# (Divisors of 6: 1, 2, 3. Sum: 1+2+3 = 6)
