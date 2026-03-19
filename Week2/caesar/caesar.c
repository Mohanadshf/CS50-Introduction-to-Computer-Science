#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h> // for atoi
#include <string.h>

bool only_digits(string text);
char rotate(char p, int key);

int main(int argc, string argv[])
{
    int key, length;
    // Make sure program was run with just one command-line argument
    if (argc != 2 || !only_digits(argv[1]))
    {
        printf("Usage: ./caesar key \n");
        return 1;
    }
    // Convert argv[1] from a `string` to an `int`
    key = atoi(argv[1]);

    // Prompt user for text
    string text = get_string("Plain text: ");

    // For each character in the plaintext:
    length = strlen(text);
    char ciphertext[length + 1];
    for (int i = 0; i < length; i++)
    {
        ciphertext[i] = rotate(text[i], key);
    }

    // Rotate the character if it's a letter
    ciphertext[length] = '\0';
    printf("ciphertext: %s\n", ciphertext);
    return 0;
}

bool only_digits(string text)
{
    // Make sure every character in argv[1] is a digit
    //?????????????????? i dont even know what is that
    int length = strlen(text);
    for (int i = 0; i < length; i++)
    {
        if (!isdigit(text[i]))
        {
            return false;
        }
    }
    return true;
}

char rotate(char p, int key)
{
    // char p is the inputed char
    char ci, c, pi;
    // pi is the index of char p (inputed char) changed from ascii to
    // alphabetical numbering system
    //  c is the outputed char and ci is the same as the line above
    if (isupper(p))
    {
        pi = p - 65;
        ci = (pi + key) % 26;
        c = ci + 65;
    }
    else if (islower(p))
    {
        pi = p - 97;
        ci = (pi + key) % 26;
        c = ci + 97;
    }

    else
    {
        return p; // if the char is not a letter
    }
    return c;
}
