# Assignment-0.1 Question 1
# Initialize some variables in the python workspace. Now analyze and display what
# are variables are created, then delete the single variable as well as all the created
# variables.

a = 10
b = "Hello"
c = 3.14

print("Variables created:")
# Filter out internal python variables to show only user defined ones
user_vars = [var for var in dir() if not var.startswith("__")]
print(user_vars)

print(f"Value of a: {a}")
print(f"Value of b: {b}")
print(f"Value of c: {c}")

# Delete single variable
del a
print("\nAfter deleting 'a':")
user_vars = [var for var in dir() if not var.startswith("__")]
print(user_vars)

# Delete all created variables
del b
del c
# Or to clear all user variables (in a script context, we just delete the ones we made)
# In an interactive shell %reset would work, but here we manually delete.

print("\nAfter deleting all variables:")
user_vars = [var for var in dir() if not var.startswith("__") and var != 'user_vars'] # excluding the loop var itself if needed
print(user_vars)

# Sample Input Output
# Output:
# Variables created:
# ['a', 'b', 'c']
# Value of a: 10
# 
# After deleting 'a':
# ['b', 'c', 'user_vars']
# 
# After deleting all variables:
# []
