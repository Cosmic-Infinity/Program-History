# Assignment-0.1 Question 9
# Write an python code to convert given paisa into its equivalent rupee and paisa as
# per the following format. 550 paisa = 5 Rupee and 50 paisa.

try:
    paisa_input = int(input("Enter amount in paisa: "))

    rupees = paisa_input // 100
    paisa = paisa_input % 100

    print(f"{paisa_input} paisa = {rupees} Rupee and {paisa} paisa")

except ValueError:
    print("Invalid input")

# Sample Input Output
# Input:
# Enter amount in paisa: 550
# 
# Output:
# 550 paisa = 5 Rupee and 50 paisa
