from cs50 import get_string

while True:
    text = get_string("Text: ")
    if text != "" and text != " ":
        break

# define function that counts the number of letters in the text


def count_letters(text):
    letter_sum = 0
    for i in range(len(text)):
        if text[i].isalpha():
            letter_sum += 1
    return letter_sum

# define function that counts the number of words in the text


def count_words(text):
    word_sum = 0
    for i in range(len(text)):
        if text[i] == ' ':
            word_sum += 1
    return word_sum + 1

# define function that counts the number of sentences in the text


def count_sentences(text):
    sentences_sum = 0
    for i in range(len(text)):
        if text[i] == '.' or text[i] == '!' or text[i] == '?':
            sentences_sum += 1
    return sentences_sum


# Call functions to count the number of letters, words, and sentences in the text
total_letters = count_letters(text)
total_words = count_words(text)
total_sentences = count_sentences(text)


# Compute the Coleman-Liau index
L = float(total_letters / total_words) * 100
S = float(total_sentences / total_words) * 100
index = round(0.0588 * L - 0.296 * S - 15.8)

# Print the grade level
if index < 1:
    print("Before Grade 1")
elif index >= 16:
    print("Grade 16+")
else:
    print(f"Grade", index)
