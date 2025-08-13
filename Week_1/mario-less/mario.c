#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>
// Check if a lowercase string characters are in alphabetical order. If yes, print "Yes". If no,
// print "No". asciichart.com

int main(int argc, string argv[])
{
    // Get user input through command line arguments
    if (argc != 2)
    {
        printf("Please provide a word.\n");
        return 1;
    }

    string text = argv[1];
    int len = strlen(text);

    for (int i = 1; i < len; i++)
    {
        if (!isalpha(text[i]))
        {
            printf("This is not a letter.\n");
            return 2;
        }
    }

    // Iterate through each element in the string
    for (int i = 1; i < len; i++)
    {
        if (text[i] < text[i - 1]) // check if it's alphabetical if the previous letter is bigger
                                   // than the current letter, it's not alphabetical.
        {
            printf("No\n"); // Print out no
            return 0;
        }
        else
        {
            printf("Yes\n"); // Print out yes
        }
    }
}
