#include "header.h"

int view_file(char *filename)
{
    FILE *fp;

    fp = fopen(filename, "rb"); //open the MP3 file in read binary mode

    if (fp == NULL)
    {
        printf("ERROR : Unable to open file\n");
        return FAILURE;
    }

    printf("\n");

    display_tags(fp);

    fclose(fp);

    return SUCCESS;
}

void display_tags(FILE *fp) //function to read and display MP3 tags
{
    char header[10];    //store the 10 bytes ID3 header
    int i;

    if (fread(header, 1, 10, fp) != 10) //read 10 bytes from the mp3 file
    {
        printf("ERROR : Invalid MP3 file\n");
        return;
    }

    if (strncmp(header, "ID3", 3) != 0) //check whether IOD3 tag is present
    {
        printf("ERROR : ID3 tag not found\n");
        return;
    }

    //loop through 6 MP3 frames
    for (i = 1; i <= 6; i++)
    {
        char frame[5];
        unsigned char size_bytes[4];
        unsigned char flags[2];
        int size;
        char *value;
        int j;

        if (fread(frame, 1, 4, fp) != 4)
            break;

        frame[4] = '\0';

        if (fread(size_bytes, 1, 4, fp) != 4)
            break;

        fread(flags, 1, 2, fp);

        /*
           ID3 frame size is stored in Big Endian.
           Convert the 4 bytes into the actual integer size.
        */
        size = ((unsigned int)size_bytes[0] << 24) |
               ((unsigned int)size_bytes[1] << 16) |
               ((unsigned int)size_bytes[2] << 8) |
               size_bytes[3];

        if (size <= 0 || size > 1000000)
            break;

        value = malloc(size + 1);

        if (value == NULL)
            break;

        if (fread(value, 1, size, fp) != (size_t)size)
        {
            free(value);
            break;
        }

        value[size] = '\0';

        /*
           First byte is encoding information.
        */
        printf("%d. %s -----> ", i, frame);

        for (j = 1; j < size; j++)
        {
            if (value[j] == '\0')
                break;

            printf("%c", value[j]);
        }

        printf("\n");

        free(value);
    }
}