#include "helpers.h"
#include <math.h>

// start row[0] to last row will be image[height-1]
// How to access a pixel=first pixel of the first row will be image[0][0], second image[0][1], etc
// How to modify a pixel=Each pixel is a struct (obj)typedef struct{BYTE  rgbtBlue;BYTE
// rgbtGreen;BYTE  rgbtRed} __attribute__((__packed__))RGBTRIPLE;
//     image[2][3].rgbtRed=0;image[2][3].rgbtGreen=0;image[2][3].rgbtBlue=0; turns the pixel in
//     image[2][3] black por example.

// Convert image to grayscale
void grayscale(int height, int width,
               RGBTRIPLE image[height][width]) // height rows and width columns
{
    // Loop over all pixels
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Access pixel values
            int red = image[i][j].rgbtRed;
            int green = image[i][j].rgbtGreen;
            int blue = image[i][j].rgbtBlue;

            // Take average of red, green, and blue
            int average = round((red + green + blue) / 3.0);
            // Update pixel values
            image[i][j].rgbtRed = average;
            image[i][j].rgbtGreen = average;
            image[i][j].rgbtBlue = average;
        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int red = image[i][j].rgbtRed;
            int green = image[i][j].rgbtGreen;
            int blue = image[i][j].rgbtBlue;

            // Compute sepia values
            int sepiaRed = round(.393 * red + .769 * green + .189 * blue);
            int sepiaGreen = round(.349 * red + .686 * green + .168 * blue);
            int sepiaBlue = round(.272 * red + .534 * green + .131 * blue);

            // Limit value to no larger than 255
            if (sepiaRed > 255)
            {
                sepiaRed = 255;
            }
            if (sepiaGreen > 255)
            {
                sepiaGreen = 255;
            }
            if (sepiaBlue > 255)
            {
                sepiaBlue = 255;
            }

            // Update pixel with sepia values
            image[i][j].rgbtRed = sepiaRed;
            image[i][j].rgbtGreen = sepiaGreen;
            image[i][j].rgbtBlue = sepiaBlue;
        }
    }
    return;
}
