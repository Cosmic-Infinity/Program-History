# Assignment-0.1 Question 11
# Write an python code to convert a quantity in meter entered through keyboard
# into its equivalent kilometer & meter as per the following format. Example - 2430
# meter = 2 Km and 430 meter.

try:
    meters_input = int(input("Enter distance in meters: "))

    km = meters_input // 1000
    meters = meters_input % 1000

    print(f"{meters_input} meter = {km} Km and {meters} meter")

except ValueError:
    print("Invalid input. Please enter an integer.")

# Sample Input Output
# Input:
# Enter distance in meters: 2430
# 
# Output:
# 2430 meter = 2 Km and 430 meter
