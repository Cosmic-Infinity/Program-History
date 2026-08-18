# Assignment-0.1 Question 8
# Write an python code to enter two numbers and implement all the relational
# operators on that two numbers.

try:
    num1 = float(input("Enter first number: "))
    num2 = float(input("Enter second number: "))

    print(f"{num1} > {num2} is {num1 > num2}")
    print(f"{num1} < {num2} is {num1 < num2}")
    print(f"{num1} >= {num2} is {num1 >= num2}")
    print(f"{num1} <= {num2} is {num1 <= num2}")
    print(f"{num1} == {num2} is {num1 == num2}")
    print(f"{num1} != {num2} is {num1 != num2}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter first number: 10
# Enter second number: 20
# 
# Output:
# 10.0 > 20.0 is False
# 10.0 < 20.0 is True
# 10.0 >= 20.0 is False
# 10.0 <= 20.0 is True
# 10.0 == 20.0 is False
# 10.0 != 20.0 is True
