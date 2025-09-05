from cs50 import get_float

while True:
    dollars = get_float("Change: ")
    if dollars > 0:
        break


def calculate(change, coin_value):
    result = change // coin_value  # operator // chops off the decimal part
    return int(result)


# Convert dollars to cents
# dollars needs to be converted to cents (because coin values are in cents).
cents = round(dollars * 100)

# Calculate how many quarters you should give customer
# Subtract the value of those quarters from cents
quarters = calculate(cents, 25)
remainder1 = cents - (quarters * 25)

# Calculate how many dimes you should give customer
# Subtract the value of those dimes from remaining cents
dimes = calculate(remainder1, 10)
remainder2 = remainder1 - (dimes * 10)

# Calculate how many nickels you should give customer
# Subtract the value of those nickels from remaining cents
nickels = calculate(remainder2, 5)
remainder3 = remainder2 - (nickels * 5)

# Calculate how many pennies you should give customer
# Subtract the value of those pennies from remaining cents
pennies = calculate(remainder3, 1)
remainder4 = remainder3 - (pennies * 1)

# Sum the number of quarters, dimes, nickels, and pennies used
# Print that sum
sum = quarters + dimes + nickels + pennies
print(sum)
