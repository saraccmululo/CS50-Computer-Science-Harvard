#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int count_letters(string text);
int count_words(string text);
int count_sentences(string text);

int main(void)
{
    string text = "";
    do
    {
        text = get_string("Text: "); // One fish. Two fish. Red fish. Blue fish.
    }
    while (strcmp(text, "") == 0);

    // Count the number of letters, words, and sentences in the text

    int total_letters = count_letters(text);
    int total_words = count_words(text);
    int total_sentences = count_sentences(text);

    // Compute the Coleman-Liau index
    float L = (float) total_letters / total_words * 100;
    float S = (float) total_sentences / total_words * 100;
    int index = round(0.0588 * L - 0.296 * S - 15.8);

    // Print the grade level
    if (index < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (index >= 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", index);
    }
}

int count_letters(string text) // returns the number of letters.
{
    int letter_sum = 0;
    for (int i = 0, n = strlen(text); i < n; i++)
    {
        if (isalpha(text[i]))
        {
            letter_sum++;
        }
    }
    return letter_sum;
}

int count_words(string text) // returns the number of words.
{
    int word_sum = 0;
    for (int i = 0, n = strlen(text); i < n; i++)
    {
        if (text[i] == ' ')
        {
            word_sum++;
        }
    }
    return word_sum + 1;
}

int count_sentences(string text) // returns the number of sentences.
{
    int sentences_sum = 0;
    for (int i = 0, n = strlen(text); i < n; i++)
    {
        if (text[i] == '.' || text[i] == '!' || text[i] == '?')
        {
            sentences_sum++;
        }
    }
    return sentences_sum;
}
