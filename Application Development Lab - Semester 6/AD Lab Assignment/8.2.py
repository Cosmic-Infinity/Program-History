
n=int(input("Enter number: "))
c1, c2, c3 = 0, 0, 0
for i in range(1, n+1):
    if i % 3 == 0 and i % 5 == 0:
        print("FizzBuzz")
        c3 += 1
    elif i % 3 == 0:
        print("Fizz")
        c1 += 1
    elif i % 5 == 0:
        print("Buzz")
        c2 += 1
    else:
        print(i)

print(f"Fizz count: {c1}, Buzz count: {c2}, FizzBuzz count: {c3}")