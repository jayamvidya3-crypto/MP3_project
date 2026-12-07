#include "header.h"

//function to edit mp3 tag
int edit_file(char *option, char *new_value, char *filename)
{
    char input_file[100];

    FILE *fp = fopen("edited_song.mp3", "rb");

    if (fp != NULL)
    {
        strcpy(input_file, "edited_song.mp3");
        fclose(fp);
    }
    else
    {
        strcpy(input_file, filename);
    }

    if (strcmp(option, "-t") == 0)
    {
        edit_data("TIT2", input_file, new_value);   //Edit the title tag
    }

    else if (strcmp(option, "-a") == 0)
    {
        edit_data("TPE1", input_file, new_value);   //Edit artist tag
    }

    else if (strcmp(option, "-A") == 0)
    {
        edit_data("TALB", input_file, new_value);   //edit the album tag
    }

    else if (strcmp(option, "-y") == 0)
    {
        edit_data("TYER", input_file, new_value);   //Edit the year tag
    }

    else if (strcmp(option, "-m") == 0)
    {
        edit_data("TCON", input_file, new_value);   //edit the content type tag
    }

    else if (strcmp(option, "-c") == 0)
    {
        edit_data("COMM", input_file, new_value);   //edit the comment tag
    }

    else
    {
        printf("Invalid edit option\n");
        return FAILURE;
    }

    return SUCCESS;
}

//function to replace tag data
void edit_data(char edit_buffer[], char filename[], char tag_data[])
{
    FILE *source;
    FILE *dest;

    source = fopen(filename, "rb");

    if (source == NULL)
    {
        printf("Unable to open input file\n");
        return;
    }

    dest = fopen("copy.mp3", "wb"); //create temporary output file

    if (dest == NULL)
    {
        printf("Unable to create output file\n");
        fclose(source);
        return;
    }

    char header[10];    //create buffer for MP3 header

    fread(header, 1, 10, source);
    fwrite(header, 1, 10, dest);

    //read six MP3 tag frames
    for (int i = 0; i < 6; i++)
    {
        char frame_id[5];

        fread(frame_id, 1, 4, source);
        frame_id[4] = '\0';


        unsigned char size_buf[4];

        fread(size_buf, 1, 4, source);


        int old_size =
            ((unsigned int)size_buf[0] << 24) |
            ((unsigned int)size_buf[1] << 16) |
            ((unsigned int)size_buf[2] << 8) |
            ((unsigned int)size_buf[3]);


        char flags[2];

        fread(flags, 1, 2, source);


        if (strcmp(frame_id, edit_buffer) == 0)
        {
            fwrite(frame_id, 1, 4, dest);

            int new_size = strlen(tag_data) + 1;

            unsigned char new_size_buf[4];

            new_size_buf[0] = (new_size >> 24) & 0xFF;
            new_size_buf[1] = (new_size >> 16) & 0xFF;
            new_size_buf[2] = (new_size >> 8) & 0xFF;
            new_size_buf[3] = new_size & 0xFF;

            fwrite(new_size_buf, 1, 4, dest);

            fwrite(flags, 1, 2, dest);

            unsigned char encoding = 0x00;

            fwrite(&encoding, 1, 1, dest);

            fwrite(tag_data, 1, strlen(tag_data), dest);

            fseek(source, old_size, SEEK_CUR);
        }
        else
        {
            fwrite(frame_id, 1, 4, dest);
            fwrite(size_buf, 1, 4, dest);
            fwrite(flags, 1, 2, dest);

            char ch;

            for (int j = 0; j < old_size; j++)
            {
                fread(&ch, 1, 1, source);
                fwrite(&ch, 1, 1, dest);
            }
        }
    }


    char ch;

    while (fread(&ch, 1, 1, source) == 1)
    {
        fwrite(&ch, 1, 1, dest);
    }


    fclose(source);
    fclose(dest);


    remove("edited_song.mp3");

    rename("copy.mp3", "edited_song.mp3");

    printf("Edited successfully\n");
}