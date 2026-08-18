# Assignment-0.2 Question 8
# Write a python program to design a menu driven program as follows and then
# display any one of the color according to your choice using switch case statement. R- Red
# G- Green
# B- Blue

print("Menu:")
print("R - Red")
print("G - Green")
print("B - Blue")

choice = input("Enter your choice (R/G/B): ").upper()

if choice == 'R':
    print("You chose Red.")
elif choice == 'G':
    print("You chose Green.")
elif choice == 'B':
    print("You chose Blue.")
else:
    print("Invalid choice.")

# Sample Input Output
# Input:
# Enter your choice (R/G/B): G
# 
# Output:
# You chose Green.
