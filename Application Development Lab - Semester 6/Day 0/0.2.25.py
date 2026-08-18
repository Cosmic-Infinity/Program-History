# Assignment-0.2 Question 25
# Write a python program to find the Find Sum of Series 1^2+2^2+3^2+.....+n^2 using
# recursive function

def sum_squares_recursive(n):
    if n == 1:
        return 1
    else:
        return (n * n) + sum_squares_recursive(n - 1)

try:
    num = int(input("Enter a number n: "))
    
    if num <= 0:
        print("Please enter a positive integer.")
    else:
        total = sum_squares_recursive(num)
        print(f"Sum of squares up to {num}^2 is {total}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter a number n: 3
# 
# Output:
# Sum of squares up to 3^2 is 14
# (1 + 4 + 9 = 14)
