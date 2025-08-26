// Modifies the volume of an audio file

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// Number of bytes in .wav header
const int HEADER_SIZE = 44;

int main(int argc, char *argv[])
{
    // Check command-line arguments
    if (argc != 4)
    {
        printf("Usage: ./volume input.wav output.wav factor\n");
        return 1;
    }

    // Open files and determine scaling factor
    FILE *input = fopen(argv[1], "r");
    if (input == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    FILE *output = fopen(argv[2], "w");
    if (output == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    float factor = atof(argv[3]);

    /// Make a copy of the WAV file’s header from the input to the output
    uint8_t header[HEADER_SIZE]; // creates a buffer(temporary storage)
    fread(header, HEADER_SIZE, 1,
          input); // reads exactly 44 bytes from the start of input into the buffer header array
                  // (that now stores the bytes temporarily).
    fwrite(header, HEADER_SIZE, 1,
           output); // writes those same 44 bytes from the buffer header into the output file.

    // Read samples from input file and write updated data to output file
    int16_t sample; // creates a buffer to temporarily holds one audio sample from input

    while (fread(&sample, sizeof(int16_t), 1, input) !=
           0) // loop over the bytes and read one by one until there is none left
    {
        sample = sample * factor; //  Update volume of sample stored in buffer

        fwrite(&sample, sizeof(int16_t), 1, output);
    }
    fclose(input);
    fclose(output);
}
