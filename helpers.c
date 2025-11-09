#include <math.h>
#include "helpers.h"
#include <stdlib.h>

typedef struct{
    int rgbtBlue;
    int rgbtGreen;
    int rgbtRed;
}
intrgb;

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    int average;
    for (int h = 0; h < height; h++)
    {
        for (int w = 0; w < width; w++)
        {
            average = round((image[h][w].rgbtBlue + image[h][w].rgbtGreen + image[h][w].rgbtRed) / 3.0);
            image[h][w].rgbtBlue = average;
            image[h][w].rgbtGreen = average;
            image[h][w].rgbtRed = average;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE temp;
    for (int h = 0; h < height; h++)
    {
        for(int w = 0; w < width / 2; w++)
        {
            temp = image[h][w];
            image[h][w] = image[h][width - w - 1];
            image[h][width - w - 1] = temp;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{

    RGBTRIPLE temp[height][width];
    for (int h = 0; h < height; h++)
    {
        for (int w = 0; w < width; w++)
        {
            if (w == 0)
            {
                if (h == 0)
                {
                    temp[h][w].rgbtBlue = round((image[h][w].rgbtBlue + image[h + 1][w].rgbtBlue +
                        image[h][w + 1].rgbtBlue + image[h + 1][w + 1].rgbtBlue) / 4.0);
                    temp[h][w].rgbtGreen = round((image[h][w].rgbtGreen + image[h + 1][w].rgbtGreen +
                        image[h][w + 1].rgbtGreen + image[h + 1][w + 1].rgbtGreen) / 4.0);
                    temp[h][w].rgbtRed = round((image[h][w].rgbtRed + image[h + 1][w].rgbtRed +
                        image[h][w + 1].rgbtRed + image[h + 1][w + 1].rgbtRed) / 4.0);
                }
                else if (h + 1 == height)
                {
                    temp[h][w].rgbtBlue = round((image[h][w].rgbtBlue + image[h - 1][w].rgbtBlue +
                        image[h][w + 1].rgbtBlue + image[h - 1][w + 1].rgbtBlue) / 4.0);
                    temp[h][w].rgbtGreen = round((image[h][w].rgbtGreen + image[h - 1][w].rgbtGreen +
                        image[h][w + 1].rgbtGreen + image[h - 1][w + 1].rgbtGreen) / 4.0);
                    temp[h][w].rgbtRed = round((image[h][w].rgbtRed + image[h - 1][w].rgbtRed +
                        image[h][w + 1].rgbtRed + image[h - 1][w + 1].rgbtRed) / 4.0);
                }
                else
                {
                    temp[h][w].rgbtBlue = round((image[h][w].rgbtBlue + image[h - 1][w].rgbtBlue + image[h + 1][w].rgbtBlue + image[h - 1][w + 1].rgbtBlue +
                        image[h][w + 1].rgbtBlue + image[h + 1][w + 1].rgbtBlue) / 6.0);
                    temp[h][w].rgbtGreen = round((image[h][w].rgbtGreen + image[h - 1][w].rgbtGreen + image[h + 1][w].rgbtGreen + image[h - 1][w + 1].rgbtGreen +
                        image[h][w + 1].rgbtGreen + image[h + 1][w + 1].rgbtGreen) / 6.0);
                    temp[h][w].rgbtRed = round((image[h][w].rgbtRed + image[h - 1][w].rgbtRed + image[h + 1][w].rgbtRed + image[h - 1][w + 1].rgbtRed +
                        image[h][w + 1].rgbtRed + image[h + 1][w + 1].rgbtRed) / 6.0);
                }
            }

            else if (w + 1 == width)
            {
                if (h - 1 == -1)
                {
                    temp[h][w].rgbtBlue = round((image[h][w].rgbtBlue + image[h + 1][w].rgbtBlue +
                        image[h][w - 1].rgbtBlue + image[h + 1][w - 1].rgbtBlue) / 4.0);
                    temp[h][w].rgbtGreen = round((image[h][w].rgbtGreen + image[h + 1][w].rgbtGreen +
                        image[h][w - 1].rgbtGreen + image[h + 1][w - 1].rgbtGreen) / 4.0);
                    temp[h][w].rgbtRed = round((image[h][w].rgbtRed + image[h + 1][w].rgbtRed +
                        image[h][w - 1].rgbtRed + image[h + 1][w - 1].rgbtRed) / 4.0);
                }
                else if (h + 1 == height)
                {
                    temp[h][w].rgbtBlue = round((image[h][w].rgbtBlue + image[h - 1][w].rgbtBlue +
                        image[h][w - 1].rgbtBlue + image[h - 1][w - 1].rgbtBlue) / 4.0);
                    temp[h][w].rgbtGreen = round((image[h][w].rgbtGreen + image[h - 1][w].rgbtGreen +
                        image[h][w - 1].rgbtGreen + image[h - 1][w - 1].rgbtGreen) / 4.0);
                    temp[h][w].rgbtRed = round((image[h][w].rgbtRed + image[h - 1][w].rgbtRed +
                        image[h][w - 1].rgbtRed + image[h - 1][w - 1].rgbtRed) / 4.0);
                }
                else
                {
                    temp[h][w].rgbtBlue = round((image[h][w].rgbtBlue + image[h - 1][w].rgbtBlue + image[h + 1][w].rgbtBlue + image[h - 1][w - 1].rgbtBlue +
                        image[h][w - 1].rgbtBlue + image[h + 1][w - 1].rgbtBlue) / 6.0);
                    temp[h][w].rgbtGreen = round((image[h][w].rgbtGreen + image[h - 1][w].rgbtGreen + image[h + 1][w].rgbtGreen + image[h - 1][w - 1].rgbtGreen +
                        image[h][w - 1].rgbtGreen + image[h + 1][w - 1].rgbtGreen) / 6.0);
                    temp[h][w].rgbtRed = round((image[h][w].rgbtRed + image[h - 1][w].rgbtRed + image[h + 1][w].rgbtRed + image[h - 1][w - 1].rgbtRed +
                        image[h][w - 1].rgbtRed + image[h + 1][w - 1].rgbtRed) / 6.0);
                }
            }
            else if (h - 1 == -1)
            {
                temp[h][w].rgbtBlue = round((image[h][w].rgbtBlue + image[h][w - 1].rgbtBlue + image[h][w + 1].rgbtBlue +
                    image[h + 1][w].rgbtBlue + image[h + 1][w - 1].rgbtBlue + image[h + 1][w + 1].rgbtBlue) / 6.0);
                temp[h][w].rgbtGreen = round((image[h][w].rgbtGreen + image[h][w - 1].rgbtGreen + image[h][w + 1].rgbtGreen +
                    image[h + 1][w].rgbtGreen + image[h + 1][w - 1].rgbtGreen + image[h + 1][w + 1].rgbtGreen) / 6.0);
                temp[h][w].rgbtRed = round((image[h][w].rgbtRed + image[h][w - 1].rgbtRed + image[h][w + 1].rgbtRed +
                    image[h + 1][w].rgbtRed + image[h + 1][w - 1].rgbtRed + image[h + 1][w + 1].rgbtRed) / 6.0);
            }
            else if (h + 1 == height)
            {
                temp[h][w].rgbtBlue = round((image[h][w].rgbtBlue + image[h][w - 1].rgbtBlue + image[h][w + 1].rgbtBlue +
                    image[h - 1][w].rgbtBlue + image[h - 1][w - 1].rgbtBlue + image[h - 1][w + 1].rgbtBlue) / 6.0);
                temp[h][w].rgbtGreen = round((image[h][w].rgbtGreen + image[h][w - 1].rgbtGreen + image[h][w + 1].rgbtGreen +
                    image[h - 1][w].rgbtGreen + image[h - 1][w - 1].rgbtGreen + image[h - 1][w + 1].rgbtGreen) / 6.0);
                temp[h][w].rgbtRed = round((image[h][w].rgbtRed + image[h][w - 1].rgbtRed + image[h][w + 1].rgbtRed +
                    image[h - 1][w].rgbtRed + image[h - 1][w - 1].rgbtRed + image[h - 1][w + 1].rgbtRed) / 6.0);
            }
            else
            {
                temp[h][w].rgbtBlue = round((image[h][w].rgbtBlue + image[h][w + 1].rgbtBlue + image[h][w - 1].rgbtBlue + image[h - 1][w].rgbtBlue + image[h - 1][w + 1].rgbtBlue +
                    image[h - 1][w - 1].rgbtBlue + image[h + 1][w].rgbtBlue + image[h + 1][w + 1].rgbtBlue + image[h + 1][w - 1].rgbtBlue) / 9.0);
                temp[h][w].rgbtGreen = round((image[h][w].rgbtGreen + image[h][w + 1].rgbtGreen + image[h][w - 1].rgbtGreen + image[h - 1][w].rgbtGreen + image[h - 1][w + 1].rgbtGreen +
                    image[h - 1][w - 1].rgbtGreen + image[h + 1][w].rgbtGreen + image[h + 1][w + 1].rgbtGreen + image[h + 1][w - 1].rgbtGreen) / 9.0);
                temp[h][w].rgbtRed = round((image[h][w].rgbtRed + image[h][w + 1].rgbtRed + image[h][w - 1].rgbtRed + image[h - 1][w].rgbtRed + image[h - 1][w + 1].rgbtRed +
                    image[h - 1][w - 1].rgbtRed + image[h + 1][w].rgbtRed + image[h + 1][w + 1].rgbtRed + image[h + 1][w - 1].rgbtRed) / 9.0);
            }
        }
    }
    for (int h = 0; h < height; h++)
    {
        for (int w = 0; w < width; w++)
        {
            image[h][w] = temp[h][w];
        }
    }
    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    intrgb *tempx_data = malloc(height * width * sizeof(intrgb));
    intrgb (*tempx)[width] = (intrgb (*)[width])tempx_data;
    intrgb *tempy_data = malloc(height * width * sizeof(intrgb));
    intrgb (*tempy)[width] = (intrgb (*)[width])tempy_data;
    int *blue_data = malloc(height * width * sizeof(int));
    int (*blue)[width] = (int (*)[width])blue_data;
    int *green_data = malloc(height * width * sizeof(int));
    int (*green)[width] = (int (*)[width])green_data;
    int *red_data = malloc(height * width * sizeof(int));
    int (*red)[width] = (int (*)[width])red_data;

    if (!tempx || !tempy || !blue || !green || !red) {
        free(tempx_data); free(tempy_data); free(blue_data); free(green_data); free(red_data);
        return; // Handle allocation failure
    }

    for (int h = 0; h < height; h++)
    {
        for (int w = 0; w < width; w++)
        {
            if (w - 1 == -1)
            {
                if (h - 1 == -1)
                {
                    tempx[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h][w + 1].rgbtBlue * 2) + (image[h + 1][w].rgbtBlue * 0) +
                    (image[h + 1][w + 1].rgbtBlue * 1);
                    tempx[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h][w + 1].rgbtGreen * 2) + (image[h + 1][w].rgbtGreen * 0) +
                    (image[h + 1][w + 1].rgbtGreen * 1);
                    tempx[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h][w + 1].rgbtRed * 2) + (image[h + 1][w].rgbtRed * 0) +
                    (image[h + 1][w + 1].rgbtRed * 1);

                    tempy[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h][w + 1].rgbtBlue * 0) + (image[h + 1][w].rgbtBlue * 2) +
                    (image[h + 1][w + 1].rgbtBlue * 1);
                    tempy[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h][w + 1].rgbtGreen * 0) + (image[h + 1][w].rgbtGreen * 2) +
                    (image[h + 1][w + 1].rgbtGreen * 1);
                    tempy[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h][w + 1].rgbtRed * 0) + (image[h + 1][w].rgbtRed * 2) +
                    (image[h + 1][w + 1].rgbtRed * 1);
                }
                else if (h + 1 == height)
                {
                    tempx[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h][w + 1].rgbtBlue * 2) + (image[h - 1][w].rgbtBlue * 0) +
                    (image[h - 1][w + 1].rgbtBlue * 1);
                    tempx[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h][w + 1].rgbtGreen * 2) + (image[h - 1][w].rgbtGreen * 0) +
                    (image[h - 1][w + 1].rgbtGreen * 1);
                    tempx[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h][w + 1].rgbtRed * 2) + (image[h - 1][w].rgbtRed * 0) +
                    (image[h - 1][w + 1].rgbtRed * 1);

                    tempy[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h][w + 1].rgbtBlue * 0) + (image[h - 1][w].rgbtBlue * -2) +
                    (image[h - 1][w + 1].rgbtBlue * -1);
                    tempy[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h][w + 1].rgbtGreen * 0) + (image[h - 1][w].rgbtGreen * -2) +
                    (image[h - 1][w + 1].rgbtGreen * -1);
                    tempy[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h][w + 1].rgbtRed * 0) + (image[h - 1][w].rgbtRed * -2) +
                    (image[h - 1][w + 1].rgbtRed * -1);
                }
                else
                {
                    tempx[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h][w + 1].rgbtBlue * 2) + (image[h - 1][w].rgbtBlue * 0) +
                    (image[h - 1][w + 1].rgbtBlue * 1) + (image[h + 1][w].rgbtBlue * 0) + (image[h + 1][w + 1].rgbtBlue * 1);
                    tempx[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h][w + 1].rgbtGreen * 2) + (image[h - 1][w].rgbtGreen * 0) +
                    (image[h - 1][w + 1].rgbtGreen * 1) + (image[h + 1][w].rgbtGreen * 0) + (image[h + 1][w + 1].rgbtGreen * 1);
                    tempx[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h][w + 1].rgbtRed * 2) + (image[h - 1][w].rgbtRed * 0) +
                    (image[h - 1][w + 1].rgbtRed * 1) + (image[h + 1][w].rgbtRed * 0) + (image[h + 1][w + 1].rgbtRed * 1);

                    tempy[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h][w + 1].rgbtBlue * 0) + (image[h - 1][w].rgbtBlue * -2) +
                    (image[h - 1][w + 1].rgbtBlue * -1) + (image[h + 1][w].rgbtBlue * 2) + (image[h + 1][w + 1].rgbtBlue * 1);
                    tempy[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h][w + 1].rgbtGreen * 0) + (image[h - 1][w].rgbtGreen * -2) +
                    (image[h - 1][w + 1].rgbtGreen * -1) + (image[h + 1][w].rgbtGreen * 2) + (image[h + 1][w + 1].rgbtGreen * 1);
                    tempy[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h][w + 1].rgbtRed * 0) + (image[h - 1][w].rgbtRed * -2) +
                    (image[h - 1][w + 1].rgbtRed * -1) + (image[h + 1][w].rgbtRed * 2) + (image[h + 1][w + 1].rgbtRed * 1);
                }
            }

            else if (w + 1 == width)
            {
                if (h - 1 == -1)
                {
                    tempx[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h][w - 1].rgbtBlue * -2) + (image[h + 1][w].rgbtBlue * 0) +
                    (image[h + 1][w - 1].rgbtBlue * -1);
                    tempx[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h][w - 1].rgbtGreen * -2) + (image[h + 1][w].rgbtGreen * 0) +
                    (image[h + 1][w - 1].rgbtGreen * -1);
                    tempx[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h][w - 1].rgbtRed * -2) + (image[h + 1][w].rgbtRed * 0) +
                    (image[h + 1][w - 1].rgbtRed * -1);

                    tempy[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h][w - 1].rgbtBlue * 0) + (image[h + 1][w].rgbtBlue * 2) +
                    (image[h + 1][w - 1].rgbtBlue * 1);
                    tempy[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h][w - 1].rgbtGreen * 0) + (image[h + 1][w].rgbtGreen * 2) +
                    (image[h + 1][w - 1].rgbtGreen * 1);
                    tempy[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h][w - 1].rgbtRed * 0) + (image[h + 1][w].rgbtRed * 2) +
                    (image[h + 1][w - 1].rgbtRed * 1);
                }
                else if (h + 1 == height)
                {
                    tempx[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h][w - 1].rgbtBlue * -2) + (image[h - 1][w].rgbtBlue * 0) +
                    (image[h - 1][w - 1].rgbtBlue * -1);
                    tempx[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h][w - 1].rgbtGreen * -2) + (image[h - 1][w].rgbtGreen * 0) +
                    (image[h - 1][w - 1].rgbtGreen * -1);
                    tempx[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h][w - 1].rgbtRed * -2) + (image[h - 1][w].rgbtRed * 0) +
                    (image[h - 1][w - 1].rgbtRed * -1);

                    tempy[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h][w - 1].rgbtBlue * 0) + (image[h - 1][w].rgbtBlue * -2) +
                    (image[h - 1][w - 1].rgbtBlue * -1);
                    tempy[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h][w - 1].rgbtGreen * 0) + (image[h - 1][w].rgbtGreen * -2) +
                    (image[h - 1][w - 1].rgbtGreen * -1);
                    tempy[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h][w - 1].rgbtRed * 0) + (image[h - 1][w].rgbtRed * -2) +
                    (image[h - 1][w - 1].rgbtRed * -1);
                }
                else
                {
                    tempx[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h][w - 1].rgbtBlue * -2) + (image[h - 1][w].rgbtBlue * 0) +
                    (image[h - 1][w - 1].rgbtBlue * -1) + (image[h + 1][w].rgbtBlue * 0) + (image[h + 1][w - 1].rgbtBlue * -1);
                    tempx[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h][w - 1].rgbtGreen * -2) + (image[h - 1][w].rgbtGreen * 0) +
                    (image[h - 1][w - 1].rgbtGreen * -1) + (image[h + 1][w].rgbtGreen * 0) + (image[h + 1][w - 1].rgbtGreen * -1);
                    tempx[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h][w - 1].rgbtRed * -2) + (image[h - 1][w].rgbtRed * 0) +
                    (image[h - 1][w - 1].rgbtRed * -1) + (image[h + 1][w].rgbtRed * 0) + (image[h + 1][w - 1].rgbtRed * -1);

                    tempy[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h][w - 1].rgbtBlue * 0) + (image[h - 1][w].rgbtBlue * -2) +
                    (image[h - 1][w - 1].rgbtBlue * -1) + (image[h + 1][w].rgbtBlue * 2) + (image[h + 1][w - 1].rgbtBlue * 1);
                    tempy[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h][w - 1].rgbtGreen * 0) + (image[h - 1][w].rgbtGreen * -2) +
                    (image[h - 1][w - 1].rgbtGreen * -1) + (image[h + 1][w].rgbtGreen * 2) + (image[h + 1][w - 1].rgbtGreen * 1);
                    tempy[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h][w - 1].rgbtRed * 0) + (image[h - 1][w].rgbtRed * -2) +
                    (image[h - 1][w - 1].rgbtRed * -1) + (image[h + 1][w].rgbtRed * 2) + (image[h + 1][w - 1].rgbtRed * 1);
                }
            }
            else if (h - 1 == -1)
            {
                tempx[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h][w - 1].rgbtBlue * -2) + (image[h][w + 1].rgbtBlue * 2) +
                (image[h + 1][w - 1].rgbtBlue * -1) + (image[h + 1][w].rgbtBlue * 0) +  (image[h + 1][w + 1].rgbtBlue * 1);
                tempx[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h][w - 1].rgbtGreen * -2) + (image[h][w + 1].rgbtGreen * 2) +
                (image[h + 1][w - 1].rgbtGreen * -1) + (image[h + 1][w].rgbtGreen * 0) +  (image[h + 1][w + 1].rgbtGreen * 1);
                tempx[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h][w - 1].rgbtRed * -2) + (image[h][w + 1].rgbtRed * 2) +
                (image[h + 1][w - 1].rgbtRed * -1) + (image[h + 1][w].rgbtRed * 0) +  (image[h + 1][w + 1].rgbtRed * 1);

                tempy[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h][w - 1].rgbtBlue * 0) + (image[h][w + 1].rgbtBlue * 0) +
                (image[h + 1][w - 1].rgbtBlue * 1) + (image[h + 1][w].rgbtBlue * 2) +  (image[h + 1][w + 1].rgbtBlue * 1);
                tempy[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h][w - 1].rgbtGreen * 0) + (image[h][w + 1].rgbtGreen * 0) +
                (image[h + 1][w - 1].rgbtGreen * 1) + (image[h + 1][w].rgbtGreen * 2) + (image[h + 1][w + 1].rgbtGreen * 1);
                tempy[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h][w - 1].rgbtRed * 0) + (image[h][w + 1].rgbtRed * 0) +
                (image[h + 1][w - 1].rgbtRed * 1) + (image[h + 1][w].rgbtRed * 2) +  (image[h + 1][w + 1].rgbtRed * 1);
            }
            else if (h + 1 == height)
            {
                tempx[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h][w - 1].rgbtBlue * -2) + (image[h][w + 1].rgbtBlue * 2) +
                (image[h - 1][w - 1].rgbtBlue * -1) + (image[h - 1][w].rgbtBlue * 0) +  (image[h - 1][w + 1].rgbtBlue * 1);
                tempx[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h][w - 1].rgbtGreen * -2) + (image[h][w + 1].rgbtGreen * 2) +
                (image[h - 1][w - 1].rgbtGreen * -1) + (image[h - 1][w].rgbtGreen * 0) +  (image[h - 1][w + 1].rgbtGreen * 1);
                tempx[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h][w - 1].rgbtRed * -2) + (image[h][w + 1].rgbtRed * 2) +
                (image[h - 1][w - 1].rgbtRed * -1) + (image[h - 1][w].rgbtRed * 0) +  (image[h - 1][w + 1].rgbtRed * 1);

                tempy[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h][w - 1].rgbtBlue * 0) + (image[h][w + 1].rgbtBlue * 0) +
                (image[h - 1][w - 1].rgbtBlue * -1) + (image[h - 1][w].rgbtBlue * -2) +  (image[h - 1][w + 1].rgbtBlue * -1);
                tempy[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h][w - 1].rgbtGreen * 0) + (image[h][w + 1].rgbtGreen * 0) +
                (image[h - 1][w - 1].rgbtGreen * -1) + (image[h - 1][w].rgbtGreen * -2) + (image[h - 1][w + 1].rgbtGreen * -1);
                tempy[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h][w - 1].rgbtRed * 0) + (image[h][w + 1].rgbtRed * 0) +
                (image[h - 1][w - 1].rgbtRed * -1) + (image[h - 1][w].rgbtRed * -2) +  (image[h - 1][w + 1].rgbtRed * -1);
            }
            else
            {
                tempx[h][w].rgbtBlue = (image[h][w].rgbtBlue * 0) + (image[h - 1][w].rgbtBlue * 0) + (image[h + 1][w].rgbtBlue * 0) +
                (image[h][w - 1].rgbtBlue * -2) + (image[h - 1][w - 1].rgbtBlue * -1) + (image[h + 1][w - 1].rgbtBlue * -1) +
                (image[h][w + 1].rgbtBlue * 2) + (image[h - 1][w + 1].rgbtBlue * 1) + (image[h + 1][w + 1].rgbtBlue * 1);
                tempx[h][w].rgbtGreen = (image[h][w].rgbtGreen * 0) + (image[h - 1][w].rgbtGreen * 0) + (image[h + 1][w].rgbtGreen * 0) +
                (image[h][w - 1].rgbtGreen * -2) + (image[h - 1][w - 1].rgbtGreen * -1) + (image[h + 1][w - 1].rgbtGreen * -1) +
                (image[h][w + 1].rgbtGreen * 2) + (image[h - 1][w + 1].rgbtGreen * 1) + (image[h + 1][w + 1].rgbtGreen * 1);
                tempx[h][w].rgbtRed = (image[h][w].rgbtRed * 0) + (image[h - 1][w].rgbtRed * 0) + (image[h + 1][w].rgbtRed * 0) +
                (image[h][w - 1].rgbtRed * -2) + (image[h - 1][w - 1].rgbtRed * -1) + (image[h + 1][w - 1].rgbtRed * -1) +
                (image[h][w + 1].rgbtRed * 2) + (image[h - 1][w + 1].rgbtRed * 1) + (image[h + 1][w + 1].rgbtRed * 1);

                tempy[h][w].rgbtBlue = (image[h][w - 1].rgbtBlue * 0) + (image[h][w].rgbtBlue * 0) + (image[h][w + 1].rgbtBlue * 0) +
                (image[h - 1][w - 1].rgbtBlue * -1) + (image[h - 1][w].rgbtBlue * -2) + (image[h - 1][w + 1].rgbtBlue * -1) +
                (image[h + 1][w - 1].rgbtBlue * 1) + (image[h + 1][w].rgbtBlue * 2) + (image[h + 1][w + 1].rgbtBlue * 1);
                tempy[h][w].rgbtGreen = (image[h][w - 1].rgbtGreen * 0) + (image[h][w].rgbtGreen * 0) + (image[h][w + 1].rgbtGreen * 0) +
                (image[h - 1][w - 1].rgbtGreen * -1) + (image[h - 1][w].rgbtGreen * -2) + (image[h - 1][w + 1].rgbtGreen * -1) +
                (image[h + 1][w - 1].rgbtGreen * 1) + (image[h + 1][w].rgbtGreen * 2) + (image[h + 1][w + 1].rgbtGreen * 1);
                tempy[h][w].rgbtRed = (image[h][w - 1].rgbtRed * 0) + (image[h][w].rgbtRed * 0) + (image[h][w + 1].rgbtRed * 0) +
                (image[h - 1][w - 1].rgbtRed * -1) + (image[h - 1][w].rgbtRed * -2) + (image[h - 1][w + 1].rgbtRed * -1) +
                (image[h + 1][w - 1].rgbtRed * 1) + (image[h + 1][w].rgbtRed * 2) + (image[h + 1][w + 1].rgbtRed * 1);
            }

            blue[h][w] = round(sqrt(tempx[h][w].rgbtBlue*tempx[h][w].rgbtBlue + tempy[h][w].rgbtBlue*tempy[h][w].rgbtBlue));
            green[h][w] = round(sqrt(tempx[h][w].rgbtGreen*tempx[h][w].rgbtGreen + tempy[h][w].rgbtGreen*tempy[h][w].rgbtGreen));
            red[h][w] = round(sqrt(tempx[h][w].rgbtRed*tempx[h][w].rgbtRed + tempy[h][w].rgbtRed*tempy[h][w].rgbtRed));


            if (blue[h][w] > 255)
            {
                blue[h][w] = 255;
            }
            if (green[h][w] > 255)
            {
                green[h][w] = 255;
            }
            if (red[h][w] > 255)
            {
                red[h][w] = 255;
            }
        }
    }

    for (int h = 0 ; h < height; h++)
    {
        for (int w = 0; w < width; w++)
        {
            image[h][w].rgbtBlue = blue[h][w];
            image[h][w].rgbtGreen = green[h][w];
            image[h][w].rgbtRed = red[h][w];
        }
    }
    free(tempx);
    free(tempy);
    free(blue);
    free(green);
    free(red);
    return;
}
