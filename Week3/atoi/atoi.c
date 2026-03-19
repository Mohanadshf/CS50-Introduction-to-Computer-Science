// atoi function implementation under the hood
// recursive functions practice
#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int convert(string input);

int main(void)
{
    string input = get_string("Enter a positive integer: ");

    for (int i = 0, n = strlen(input); i < n; i++)
    {
        if (!isdigit(input[i]))
        {
            printf("Invalid Input!\n");
            return 1;
        }
    }

    // Convert string to int
    printf("%i\n", convert(input));
}

int convert(string input)
{
    // TODO
    int length = strlen(input);
    if (length == 1)
    {
        // base case or it will run until infinity
        return (input[0] - 48);
        // 48 is the ascii value of 0
    }
    else
    {

        int last_number = input[length - 1] - 48;
        input[length - 1] = '\0';
        // moves the cursor and deletes one digit

        return last_number + (convert(input) * 10);
    }
}
