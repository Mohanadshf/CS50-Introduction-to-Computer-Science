#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    // Loop over all pixels
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Take average of red, green, and blue
            int average_rgb =
                round((image[i][j].rgbtBlue + image[i][j].rgbtRed + image[i][j].rgbtGreen) / 3.0);
            // Update pixel values
            image[i][j].rgbtRed = image[i][j].rgbtBlue = image[i][j].rgbtGreen = average_rgb;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE buffer;
    // to reflect an image you have to find its middle and loop just horizontaly
    // then replace the first with the last and so on and so forth
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            buffer = image[i][j];
            image[i][j] = image[i][width - j - 1];
            image[i][width - j - 1] = buffer;
        }
    }
    return;
}

// Blur image
// take the average of the nine neighboring pixels
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // make a replica to work with
    RGBTRIPLE image_replica[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float sum_red = 0, sum_green = 0, sum_blue = 0, total_pixels = 0;
            // updated i or j is the number in the top left corner of a nine square pixel
            for (int updated_i = i - 1; updated_i < i + 2; updated_i++)
            {
                for (int updated_j = j - 1; updated_j < j + 2; updated_j++)
                {

                    if (updated_i >= 0 && updated_j >= 0 && updated_i < height && updated_j < width)
                    {
                        sum_red += image[updated_i][updated_j].rgbtRed;
                        sum_green += image[updated_i][updated_j].rgbtGreen;
                        sum_blue += image[updated_i][updated_j].rgbtBlue;
                        total_pixels++;
                    }
                }
            }
            image_replica[i][j].rgbtRed = round(sum_red / total_pixels);
            image_replica[i][j].rgbtGreen = round(sum_green / total_pixels);
            image_replica[i][j].rgbtBlue = round(sum_blue / total_pixels);
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = image_replica[i][j];
        }
    }

    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE image_copy[height][width];
    // we assaigned two arrays to work with . (some formula to calculate edges)
    int gx_array[] = {-1, 0, 1, -2, 0, 2, -1, 0, 1};
    int gy_array[] = {-1, -2, -1, 0, 0, 0, 1, 2, 1};

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int gx_red = 0, gx_green = 0, gx_blue = 0, gy_red = 0, gy_green = 0, gy_blue = 0;
            int counter = 0;
            for (int updated_i = i - 1; updated_i < i + 2; updated_i++)
            {
                for (int updated_j = j - 1; updated_j < j + 2; updated_j++)
                {
                    if (!(updated_i < 0 || updated_j < 0 || updated_i >= height ||
                          updated_j >= width))
                    {
                        gx_red += gx_array[counter] * image[updated_i][updated_j].rgbtRed;
                        gx_green += gx_array[counter] * image[updated_i][updated_j].rgbtGreen;
                        gx_blue += gx_array[counter] * image[updated_i][updated_j].rgbtBlue;
                        gy_red += gy_array[counter] * image[updated_i][updated_j].rgbtRed;
                        gy_green += gy_array[counter] * image[updated_i][updated_j].rgbtGreen;
                        gy_blue += gy_array[counter] * image[updated_i][updated_j].rgbtBlue;
                    }
                    counter++;
                }
            }
            // square of the x axis plus square of y axis and then all under the root to find the
            // direction of both of them
            int final_red = round(sqrt(pow(gx_red, 2) + pow(gy_red, 2)));
            int final_green = round(sqrt(pow(gx_green, 2) + pow(gy_green, 2)));
            int final_blue = round(sqrt(pow(gx_blue, 2) + pow(gy_blue, 2)));

            // ternary operator
            image_copy[i][j].rgbtRed = (final_red > 255) ? 255 : final_red;
            image_copy[i][j].rgbtGreen = (final_green > 255) ? 255 : final_green;
            image_copy[i][j].rgbtBlue = (final_blue > 255) ? 255 : final_blue;
        }
    }
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = image_copy[i][j];
        }
    }
    return;
}
