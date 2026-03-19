#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

bool key_valid(string key);

int main(int argc, string argv[])
{
    int index, length;

    // so that command line argument is only one word
    if (argc != 2)
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }
    // to check the valid function
    if (!key_valid(argv[1]))
    {
        printf("Key must contain 26 uniqe letters\n");
        return 1;
    }

    string key = argv[1];
    string text = get_string("Plain text :");

    length = strlen(text);
    char ciphertext[length + 1];

    for (int i = 0; i < length; i++)
    {
        if (islower(text[i]))
        {
            index = text[i] - 97;
            ciphertext[i] = key[index];
            // so that it subtracts the letter ascii code and equals it with the
            // char at the same position in key
            if (isupper(ciphertext[i]))
            {
                // and here if the result is in upper case because the key was
                // in upper case we make it lower case
                ciphertext[i] += 32;
            }
        }
        else if (isupper(text[i]))
        {
            // same shit
            index = text[i] - 65;
            ciphertext[i] = key[index];
            if (islower(ciphertext[i]))
            {
                ciphertext[i] -= 32;
            }
        }
        else
        {
            ciphertext[i] = text[i];
        }
    }
    ciphertext[length] = '\0';
    //????????????????
    printf("ciphertext: %s\n", ciphertext);
}

bool key_valid(string key)
{
    // must to be 26 digits && every letter must be mentioned once
    int length = strlen(key);
    if (length != 26)
    {
        return false;
    }
    for (int i = 0; i < length; i++)
    {
        key[i] = toupper(key[i]);
    }
    for (int i = 0; i < length; i++)
    {
        if (!isalpha(key[i]))
        {
            return false;
        }
        for (int j = i + 1; j < length; j++)
        {
            // compares every letter to all the letters on the left
            if (key[i] == key[j])
            {
                return false;
            }
        }
    }

    return true;
}
