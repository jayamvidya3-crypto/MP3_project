#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct
{
    char filename[100];
    FILE *fp;
} Data;

typedef enum
{
    FAILURE,
    SUCCESS
} Status;

typedef enum
{
    VIEW,
    EDIT,
    HELP,
    INVALID
} Operation;

Operation check_operation(char *option);

int view_file(char *filename);  //function to view MP3 file information
void display_tags(FILE *fp);    //function to display MP3 tags

/* EDIT FUNCTIONS */
int edit_file(char *option, char *new_value, char *filename);   //function to edit selected tag
void edit_data(char edit_buffer[], char filename[], char tag_data[]);   //function to replace tag data

void change_tag(char *tag, char *new_value, char *filename);    //function to change tag information

void show_help(void);   //function to display help information

#endif