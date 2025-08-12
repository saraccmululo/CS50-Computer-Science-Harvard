#include <cs50.h>
#include <stdio.h>

int calculate(int cents, int value);

int main(void)
{
    // Prompt the user for change owed, in cents
    int cents;
    do
    {
        cents = get_int("Change owed: ");
    }
    while (cents < 0);

    // Calculate how many quarters you should give customer
    // Subtract the value of those quarters from cents
    int quarters = calculate(cents, 25); // OR int quarters = cents / 25; //70/25=2.8
    int remainder1 = cents - (quarters * 25); // 70-2*25=20

    // Calculate how many dimes you should give customer
    // Subtract the value of those dimes from remaining cents

    int dimes = calculate(remainder1, 10); // OR int dimes = remainder1/10;
    int remainder2 = remainder1 - (dimes * 10);

    // Calculate how many nickels you should give customer
    // Subtract the value of those nickels from remaining cents
    int nickels = calculate(remainder2, 5); // int nickels = remainder2/5;
    int remainder3 = remainder2 - (nickels * 5);

    // Calculate how many pennies you should give customer
    // Subtract the value of those pennies from remaining cents
    int pennies = calculate(remainder3, 1);      // int pennies = remainder3/1;
    int remainder4 = remainder3 - (pennies * 1); // LOOK HERE IF STILL NEEDED

    // Sum the number of quarters, dimes, nickels, and pennies used
    // Print that sum
    int sum = quarters + dimes + nickels + pennies;
    printf("%i\n", sum);
}

int calculate(int cents, int value)
{
    return cents / value;
}
