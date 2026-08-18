# Assignment-0.2 Question 6
# Write a python program to enter marks in 3 subjects and then calculate the total
# mark and average. Assign the grade according to the B.Tech evaluation system.

try:
    m1 = float(input("Enter marks for Subject 1: "))
    m2 = float(input("Enter marks for Subject 2: "))
    m3 = float(input("Enter marks for Subject 3: "))
    
    total = m1 + m2 + m3
    average = total / 3
    
    print(f"Total Marks: {total}")
    print(f"Average Marks: {average:.2f}")
    
    grade = ""
    if average >= 90:
        grade = "O"
    elif average >= 80:
        grade = "E"
    elif average >= 70:
        grade = "A"
    elif average >= 60:
        grade = "B"
    elif average >= 50:
        grade = "C"
    elif average >= 40:
        grade = "D"
    else:
        grade = "F"
        
    print(f"Grade: {grade}")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter marks for Subject 1: 85
# Enter marks for Subject 2: 90
# Enter marks for Subject 3: 80
# 
# Output:
# Total Marks: 255.0
# Average Marks: 85.00
# Grade: E
