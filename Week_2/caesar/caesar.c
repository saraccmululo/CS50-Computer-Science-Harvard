#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool only_digits(string s);
string rotate(string s, int k);

int main(int argc, string argv[])
{
    // Get the key through command line arguments:
    if (argc != 2)
    {
        printf("Please provide one command-line argument\n");
        return 1;
    }
    // Check if key is digit"
    bool isdigit = only_digits(argv[1]);

    if (!isdigit)
    {
        printf("Usage: ./caeser key\n");
        return 1;
    }

    // Convert k(key) from string to integer
    int k = atoi(argv[1]);

    // Get plaintext input from user:
    string plaintext = get_string("plaintext:  ");

    // Encipher plain text using key
    string ciphertext = rotate(plaintext, k);
    if (ciphertext == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    // Print ciphertext
    printf("ciphertext: %s", ciphertext);
    free(ciphertext);

    printf("\n");
    return 0;
}

bool only_digits(string s)
{
    for (int i = 0, n = strlen(s); i < n; i++)
    {
        if (!isdigit(s[i]))
        {
            return false;
        }
    }
    return true;
}

string rotate(string s, int k)
{ // For each character in the plaintext:
    int n = strlen(s);
    string new_text = malloc((n + 1) * sizeof(char)); // allocates memory after n is known
    if (new_text == NULL)
    {
        return NULL; // allocation failed
    }

    for (int i = 0; i < n; i++)
    {
        if (isalpha(s[i])) // if it's a letter rotate the character
        {
            char temp_char;
            if (isupper(s[i])) // preserve case
            {
                temp_char = (s[i] - 'A' + k) % 26; // convert ASCII to alphabetical index and shift
                                                   // alphabetical index using formula.
                new_text[i] = temp_char + 'A';     // Convert result back to ASCII.
            }
            else
            {
                temp_char = (s[i] - 'a' + k) % 26;
                new_text[i] = temp_char + 'a';
            }
        }
        else
        {
            new_text[i] = s[i];
        }
    }
    new_text[n] = '\0';

    return new_text;
}
