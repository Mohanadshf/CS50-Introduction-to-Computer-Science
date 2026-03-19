#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int height, row, column;

    //Asking the user to input a Height
    do
    {
    height = get_int("Height: \n");
    }

     // The user can only input a Height between 1 and 8
    while
    ((height < 1) || (height > 8));

    // for loop to create the height of the row
    for ( row = 0; row < height; row++)
    {
        // for loop create the width of the piramid
        for ( column = 0; column < height; column++)
        {
            // if row plus column is greater than or equal than height -1 space print the hashes
            if (row + column >= height - 1)
                printf("#");

            // adding spaces
            else
            printf(" ");
        }
        printf("  ");
        for(column = 0; column<= row; column++ ){
            printf("#");
        }
        printf("\n");
    }
}
