# Assignment-0.1 Question 12
# A cashier has currency notes of denominations 10, 50 and 100. If the amount to
# be withdrawn is input through the keyboard in hundreds, write an python code to
# find the total number of currency notes of each denomination the cashier will
# have to give to the withdrawer. 
# Ramesh’s basic salary is input through the keyboard. His dearness allowance is 40% of basic salary, and house rent
# allowance is 20% of basic salary. Write an python code to calculate his gross
# salary.

print("--- Part 1: Currency Notes ---")
try:    
    amount = int(input("Enter amount to withdraw: "))
    
    notes_100 = amount // 100
    remaining = amount % 100
    
    notes_50 = remaining // 50
    remaining = remaining % 50
    
    notes_10 = remaining // 10
    remaining = remaining % 10
    
    print(f"100s: {notes_100}")
    print(f"50s: {notes_50}")
    print(f"10s: {notes_10}")
    
except ValueError:
    print("Invalid input.")

print("\n--- Part 2: Gross Salary ---")
try:
    basic_salary = float(input("Enter Basic Salary: "))
    da = 0.40 * basic_salary
    hra = 0.20 * basic_salary
    gross_salary = basic_salary + da + hra
    
    print(f"Basic Salary: {basic_salary}")
    print(f"Dearness Allowance (40%): {da}")
    print(f"House Rent Allowance (20%): {hra}")
    print(f"Gross Salary: {gross_salary}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter amount to withdraw: 480
# Enter Basic Salary: 10000
# 
# Output:
# --- Part 1: Currency Notes ---
# 100s: 4
# 50s: 1
# 10s: 3
# 
# --- Part 2: Gross Salary ---
# Basic Salary: 10000.0
# Dearness Allowance (40%): 4000.0
# House Rent Allowance (20%): 2000.0
# Gross Salary: 16000.0
