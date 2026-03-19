#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int points1(string word1);
int points2(string word2);

int main(void)
{
    // Prompt the user for two words

    char word1[100];
    printf("Player 1: ");
    fgets(word1, 100, stdin); // read user input

    // convert the string to lowercase
    for (int i = 0; word1[i]; i++)
    {
        word1[i] = tolower(word1[i]);
    }
    char word2[100];
    printf("Player 2: ");
    fgets(word2, 100, stdin); // read user input

    // convert the string to lowercase
    for (int i = 0; word2[i]; i++)
    {
        word2[i] = tolower(word2[i]);
    }
   
    // Compute the score of each word

    // Print the winner
    if (points1(word1) > points2(word2))
    {
        printf("player 1 Wins!\n");
    }
    if (points2(word2) > points1(word1))
    {
        printf("player 2 Wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }
}

int points1(string word1)
{
    int points1 = 0;
    int word1_length = strlen(word1);
    for (int i = 0; i < word1_length; i++)
    {
        if (word1[i] == 'a' || word1[i] == 'e' || word1[i] == 'i' ||
            word1[i] == 'l' || word1[i] == 'n' || word1[i] == 'o' ||
            word1[i] == 'r' || word1[i] == 's' || word1[i] == 't' ||
            word1[i] == 'u')
        {
            points1 += 1;
        }
        if (word1[i] == 'd' || word1[i] == 'g')
        {
            points1 += 2;
        }
        if (word1[i] == 'b' || word1[i] == 'c' || word1[i] == 'm' ||
            word1[i] == 'p')
        {
            points1 += 3;
        }
        if (word1[i] == 'f' || word1[i] == 'h' || word1[i] == 'v' ||
            word1[i] == 'w' || word1[i] == 'y')
        {
            points1 += 4;
        }
        if (word1[i] == 'k')
        {
            points1 += 5;
        }
        if (word1[i] == 'j' || word1[i] == 'x')
        {
            points1 += 8;
        }
        if (word1[i] == 'q' || word1[i] == 'z')
        {
            points1 += 10;
        }
    }
    return points1;
}

int points2(string word2)
{
    int points2 = 0;
    int word2_length = strlen(word2);
    for (int i = 0; i < word2_length; i++)
    {
        if (word2[i] == 'a' || word2[i] == 'e' || word2[i] == 'i' ||
            word2[i] == 'l' || word2[i] == 'n' || word2[i] == 'o' ||
            word2[i] == 'r' || word2[i] == 's' || word2[i] == 't' ||
            word2[i] == 'u')
        {
            points2 += 1;
        }
        if (word2[i] == 'd' || word2[i] == 'g')
        {
            points2 += 2;
        }
        if (word2[i] == 'b' || word2[i] == 'c' || word2[i] == 'm' ||
            word2[i] == 'p')
        {
            points2 += 3;
        }
        if (word2[i] == 'f' || word2[i] == 'h' || word2[i] == 'v' ||
            word2[i] == 'w' || word2[i] == 'y')
        {
            points2 += 4;
        }
        if (word2[i] == 'k')
        {
            points2 += 5;
        }
        if (word2[i] == 'j' || word2[i] == 'x')
        {
            points2 += 8;
        }
        if (word2[i] == 'q' || word2[i] == 'z')
        {
            points2 += 10;
        }
    }
    return points2;
}
