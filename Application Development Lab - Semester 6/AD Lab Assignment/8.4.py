def dig_root(n):
    if n < 10:
        return n
    digit_sum = sum(int(d) for d in str(n))
    return dig_root(digit_sum)

num = int(input("Enter a number: "))
print(f"Digital Root = {dig_root(num)}")