# Assignment-0.2 Question 3
# Write a python program to analyze whether the given year is a leap year or not?

try:
    year = int(input("Enter a year: "))

    if (year % 4 == 0 and year % 100 != 0) or (year % 400 == 0):
        print(f"{year} is a Leap Year.")
    else:
        print(f"{year} is not a Leap Year.")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter a year: 2024
# 
# Output:
# 2024 is a Leap Year.
