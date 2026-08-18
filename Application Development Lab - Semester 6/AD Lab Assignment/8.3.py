def sum_prod(n):
    d_sum, p_sum = 0, 1
    copy = n
    while n > 0:
        digit = n % 10
        d_sum += digit
        p_sum *= digit
        n //= 10
    print(f"Sum = {d_sum}")
    print(f"Product = {p_sum}")
    print(f"{copy} is Harshad : {'Yes' if (copy % d_sum == 0) else 'No'}")

n = int(input("Enter a number: "))
sum_prod(n)