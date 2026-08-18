

sec = int(input("Enter time in sec: "))
d = sec // 86400
sec = sec % 86400

hours = sec // 3600
sec %= 3600

minutes = sec // 60
seconds = sec % 60

print(f"{d} Day(s), {hours} Hour(s), {minutes} Minute(s), {seconds} Second(s)")
print("Exact Hour-Minute Format:", "Yes" if (sec == 0) else "No")