nums = input("Enter numbers: ").split()
nums = [int(x) for x in nums]
uniq = []
for x in nums:
    if x not in uniq:
        uniq.append(x)
uniq_sort = sorted(uniq, reverse=True)
print(f"Unique List: {uniq}")
print(f"Second Largest: {uniq_sort[1]}")