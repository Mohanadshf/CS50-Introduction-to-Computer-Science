// to be honest i dont understand the explination thus i didnt write too many comments
// so if you want explination see this walkthrough
// https://youtu.be/ooL0r_8N9ms
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        return 1;
    }
    FILE *raw_file = fopen(argv[1], "r");
    uint8_t buffer[512];
    bool found_jpeg = false;
    int counter = 0;
    char filename[8];
    // 000.jpg/0 thats eight digits
    FILE *img = NULL;
    while (fread(buffer, 1, 512, raw_file))
    {
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff && buffer[3] == 0xe0)
        {
            found_jpeg = true;
        }
        if (found_jpeg == true)
        {
            if (counter != 0)
            {
                fclose(img);
            }

            sprintf(filename, "%03i.jpg", counter);
            img = fopen(filename, "w");
            fwrite(buffer, 1, 512, img);
            found_jpeg = false;
            counter++;
        }

        else if (counter != 0)
        {
            fwrite(buffer, 1, 512, img);
        }
    }

    fclose(img);
    fclose(raw_file);
}
