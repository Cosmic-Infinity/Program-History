# Assignment-0.1 Question 6
# Write an python code to calculate the compound interest of the given P, T, R.

def calculate_compound_interest(p, t, r):
    # Formula: A = P(1 + R/100)^T
    # CI = A - P
    amount = p * (pow((1 + r / 100), t))
    ci = amount - p
    return ci, amount

try:
    principal = float(input("Enter Principal Amount (P): "))
    time = float(input("Enter Time in years (T): "))
    rate = float(input("Enter Rate of Interest (R): "))

    interest, total_amount = calculate_compound_interest(principal, time, rate)

    print(f"Compound Interest: {interest:.2f}")
    print(f"Total Amount: {total_amount:.2f}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter Principal Amount (P): 1000
# Enter Time in years (T): 2
# Enter Rate of Interest (R): 5
# 
# Output:
# Compound Interest: 102.50
# Total Amount: 1102.50
