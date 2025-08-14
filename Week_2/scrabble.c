#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int sumWords(string word);

// Create an array outside main function to be available globally to store the value of each letter
// of the alphabet:
const int POINTS[] = {1, 3, 3, 2,  1, 4, 2, 4, 1, 8, 5, 1, 3,
                      1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

int main(void)
{
    // Ask players to type a word:
    string word1 = get_string("Player 1: "); // Red
    string word2 = get_string("Player 2: "); // Wheelbarrel

    // Call the function sumWords to calculate each word sum

    int sum1 = sumWords(word1);
    int sum2 = sumWords(word2);

    // calculate the winner
    if (sum1 > sum2)
    {
        printf("Player 1 wins!\n");
    }
    else if (sum1 < sum2)
    {
        printf("Player 2 wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }
}

int sumWords(string word)
{
    int sum = 0;
    for (int i = 0, n = strlen(word); i < n; i++)
    {
        if (isupper(word[i]))
        {
            sum =
                sum + POINTS[word[i] -
                             'A']; // If you want to find the position of a letter in the alphabet,
                                   // you subtract 'A' because it gives you a zero-based index.
        }
        else if (islower(word[i]))
        {
            sum = sum + POINTS[word[i] - 'a'];
        }
        else if (!isalpha(word[i]))
        {
            continue;
        }
    }
    return sum;
}
