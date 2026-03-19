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

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    float sepia_Red, sepia_Green, sepia_Blue;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Calculate the sepia formula and make sure it doesnt exceed 255
            sepia_Red = (0.393 * image[i][j].rgbtRed) + (0.769 * image[i][j].rgbtGreen) +
                        (0.189 * image[i][j].rgbtBlue);
            sepia_Green = (0.349 * image[i][j].rgbtRed) + (0.686 * image[i][j].rgbtGreen) +
                          (0.168 * image[i][j].rgbtBlue);
            sepia_Blue = (0.272 * image[i][j].rgbtRed) + (0.534 * image[i][j].rgbtGreen) +
                         (0.131 * image[i][j].rgbtBlue);

            // Update pixel values
            if (sepia_Red > 255)
            {
                sepia_Red = 255;
            }
            if (sepia_Green > 255)
            {
                sepia_Green = 255;
            }
            if (sepia_Blue > 255)
            {
                sepia_Blue = 255;
            }
            image[i][j].rgbtRed = round(sepia_Red);
            image[i][j].rgbtGreen = round(sepia_Green);
            image[i][j].rgbtBlue = round(sepia_Blue);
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
