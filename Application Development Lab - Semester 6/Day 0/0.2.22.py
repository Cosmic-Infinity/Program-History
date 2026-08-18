# Assignment-0.2 Question 22
# Write a python program to evaluate the simple interest of the given P, T, R using
# function, where function takes the default value for R

def simple_interest(p, t, r=5.0):
    return (p * t * r) / 100

try:
    principal = float(input("Enter Principal Amount: "))
    time = float(input("Enter Time (years): "))
    
    choice = input("Do you want to enter Rate? (y/n): ").lower()
    
    if choice == 'y':
        rate = float(input("Enter Rate: "))
        si = simple_interest(principal, time, rate)
        print(f"Simple Interest (Rate {rate}%): {si:.2f}")
    else:
        si = simple_interest(principal, time)
        print(f"Simple Interest (Default Rate 5.0%): {si:.2f}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter Principal Amount: 1000
# Enter Time (years): 2
# Do you want to enter Rate? (y/n): n
# 
# Output:
# Simple Interest (Default Rate 5.0%): 100.00
