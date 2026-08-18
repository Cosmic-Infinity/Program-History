# Assignment-0.2 Question 12
# Write a python program to check whether a number n is prime number or not

try:
    num = int(input("Enter a number: "))
    
    if num > 1:
        for i in range(2, int(num**0.5) + 1):
            if (num % i) == 0:
                print(f"{num} is not a prime number")
                break
        else:
            print(f"{num} is a prime number")
    else:
        print(f"{num} is not a prime number")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter a number: 29
# 
# Output:
# 29 is a prime number
