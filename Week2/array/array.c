#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int length;
    // get array length
    do
    {
        length = get_int("Array length: ");
    }
    while (length < 1);
    // declare our array
    int twice[length];
    // set first value
    twice[0] = 1;
    printf("%i\n", twice[0]);
    for (int i = 1; i < length; i++)
    {
        // make the current element twice the previous
        twice[i] = 2 * twice[i - 1];
        // print out array
        printf("%i\n", twice[i]);
    }
}
