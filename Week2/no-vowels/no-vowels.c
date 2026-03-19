// Write a function to replace vowels with numbers
// Get practice with strings
// Get practice with command line
// Get practice with switch

#include <cs50.h>
#include <stdio.h>
#include <string.h>

string replace(string input_string);
int main(int argc, string argv[])
{
    if (argc != 2)
    { // input must be one word ... ./no-vowels is the first and the word is
      // second
        printf("Usage: ./no-vowels word");
        return 1;
    }

    printf("%s\n", replace(argv[1]));
}
string replace(string input_string)
{

    int length = strlen(input_string);
    for (int i = 0; i < length; i++)
    {
        switch (input_string[i])
        {
            case 'a':
                input_string[i] = 54; // ascii code for a
                break;

            case 'e':
                input_string[i] = 51; // ascii code for e
                break;

            case 'o':
                input_string[i] = 48; // ascii code for o
                break;

            case 'i':
                input_string[i] = 49; // ascii code for i
                break;
        }
    }
    return input_string;
}
