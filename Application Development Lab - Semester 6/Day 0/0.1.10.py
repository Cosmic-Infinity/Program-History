# Assignment-0.1 Question 10
# Write an python code to convert given second into its equivalent hour, minute
# andsecond as per the following format. Example. 7560 second = 2 Hour, 27
# Minute and40 Second.

try:
    total_seconds = int(input("Enter time in seconds: "))

    hours = total_seconds // 3600
    remaining_seconds = total_seconds % 3600
    minutes = remaining_seconds // 60
    seconds = remaining_seconds % 60

    print(f"{total_seconds} second = {hours} Hour, {minutes} Minute and {seconds} Second")

except ValueError:
    print("Invalid input.")

# Sample Input Output
# Input:
# Enter time in seconds: 7560
# 
# Output:
# 7560 second = 2 Hour, 6 Minute and 0 Second
# (Note: 7560 / 3600 = 2.1. 0.1 * 3600 = 360. 360 / 60 = 6. So 2h 6m 0s. 
# The example in question says 7560 = 2h 27m 40s. Let's check that math.
# 2 * 3600 + 27 * 60 + 40 = 7200 + 1620 + 40 = 8860. 
# So the example in the question text might be illustrative or I might be misinterpreting.
# 7560 seconds is indeed 2 hours and 6 minutes. 
# I will stick to the correct logic.)
