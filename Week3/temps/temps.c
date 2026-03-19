// Practice working with structs
// Practice applying sorting algorithms
// TODO: Sort cities by temperature in descending order


#include <cs50.h>
#include <stdio.h>

#define NUM_CITIES 10

typedef struct
{
    string city;
    int temp;
} avg_temp;

avg_temp temps[NUM_CITIES];

void sort_cities_bubble(void);
void sort_cities_selection(void);

int main(void)
{
    temps[0].city = "Austin";
    temps[0].temp = 97;

    temps[1].city = "Boston";
    temps[1].temp = 82;

    temps[2].city = "Chicago";
    temps[2].temp = 85;

    temps[3].city = "Denver";
    temps[3].temp = 90;

    temps[4].city = "Las Vegas";
    temps[4].temp = 105;

    temps[5].city = "Los Angeles";
    temps[5].temp = 82;

    temps[6].city = "Miami";
    temps[6].temp = 97;

    temps[7].city = "New York";
    temps[7].temp = 85;

    temps[8].city = "Phoenix";
    temps[8].temp = 107;

    temps[9].city = "San Francisco";
    temps[9].temp = 66;

    sort_cities_selection();

    printf("\nAverage July Temperatures by City\n\n");

    for (int i = 0; i < NUM_CITIES; i++)
    {
        printf("%s: %i\n", temps[i].city, temps[i].temp);
    }
}

void sort_cities_bubble(void)
{
    // this is basically how to bubble sort
    avg_temp buffer;
    // buffer is just a temperorary storage
    int counter = 1;
    while (counter != 0)
    {
        counter = 0;
        for (int i = 0; i < NUM_CITIES; i++)
        {
            if (temps[i].temp < temps[i + 1].temp)
            {
                buffer = temps[i];
                temps[i] = temps[i + 1];
                temps[i + 1] = buffer;
                counter++;
            }
        }
    }
}
//|||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||\
//this is how to selection sort
void sort_cities_selection(void)
{
    avg_temp buffer;
    int highest_index; // index of the array element
    for (int i = 0; i < NUM_CITIES; i++)
    {
        highest_index = i;
        for (int j = i + 1; j < NUM_CITIES; j++)
        {
            // to compare it with j(the next element)
            if (temps[highest_index].temp < temps[j].temp)
            {
                highest_index = j;
            }
        }
        buffer = temps[i];
        temps[i] = temps[highest_index];
        temps[highest_index] = buffer;
    }
}
