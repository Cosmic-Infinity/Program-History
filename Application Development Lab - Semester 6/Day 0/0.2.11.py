# Assignment-0.2 Question 11
# Write a python program to generate the Fibonacci series up to n terms.

try:
    n_terms = int(input("Enter number of terms: "))
    
    n1, n2 = 0, 1
    count = 0
    
    if n_terms <= 0:
        print("Please enter a positive integer")
    elif n_terms == 1:
        print(f"Fibonacci sequence upto {n_terms}:")
        print(n1)
    else:
        print("Fibonacci sequence:")
        while count < n_terms:
            print(n1, end=" ")
            nth = n1 + n2
            n1 = n2
            n2 = nth
            count += 1
        print()

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter number of terms: 7
# 
# Output:
# Fibonacci sequence:
# 0 1 1 2 3 5 8
