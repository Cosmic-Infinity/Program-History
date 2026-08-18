# Assignment-0.2 Question 26
# Write a python program to develop a function that receives 5 numbers and
# display the sum, average and standard deviation of these numbers.

import math

def calculate_stats(numbers):
    total_sum = sum(numbers)
    average = total_sum / len(numbers)
    
    variance = sum([((x - average) ** 2) for x in numbers]) / len(numbers)
    std_dev = math.sqrt(variance)
    
    return total_sum, average, std_dev

try:
    print("Enter 5 numbers:")
    nums = []
    for i in range(5):
        n = float(input(f"Number {i+1}: "))
        nums.append(n)
        
    s, a, sd = calculate_stats(nums)
    
    print(f"Sum: {s}")
    print(f"Average: {a}")
    print(f"Standard Deviation: {sd:.2f}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter 5 numbers:
# Number 1: 10
# Number 2: 12
# Number 3: 23
# Number 4: 23
# Number 5: 16
# 
# Output:
# Sum: 84.0
# Average: 16.8
# Standard Deviation: 5.42
