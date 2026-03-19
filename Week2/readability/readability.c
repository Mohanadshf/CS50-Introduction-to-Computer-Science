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
    // Prompt the user for some text
    string text = get_string("Text: ");

    int grade;
    /*  float index; */

    // Count the number of letters, words, and sentences in the text
    int letters = count_letters(text);
    int words = count_words(text);
    int sentences = count_sentences(text);

    float avr_letters = (letters / (float) words) * 100;
    float avr_sentences = (sentences / (float) words) * 100;

    // Compute the Coleman-Liau index
    grade = round(0.0588 * avr_letters - 0.296 * avr_sentences - 15.8);

    // Print the grade level
    if (grade < 16 && grade > 0)
    {
        printf("Grade %i\n", grade);
    }
    else if (grade >= 16)
    {
        printf("Grade 16+\n");
    }
    else if (grade < 1)
    {

        printf("Before Grade 1\n");
    }
}

int count_letters(string text)
{
    // Return the number of letters in text
    int length, counter = 0;
    length = strlen(text);
    for (int i = 0; i < length; i++)
    {
        if (isalpha(text[i]) != 0)
            counter++;
    }

    return counter;
}

int count_words(string text)
{
    // Return the number of words in text
    int length, counter = 1;
    length = strlen(text);
    for (int i = 0; i < length; i++)
    {
        if (text[i] == ' ')
            counter++;
    }
    return counter;
}

int count_sentences(string text)
{
    // Return the number of sentences in text
    int length, counter = 0;
    length = strlen(text);
    for (int i = 0; i < length; i++)
    {
        if (text[i] == '.' || text[i] == '?' || text[i] == '!')
            counter++;
    }
    return counter;
}
