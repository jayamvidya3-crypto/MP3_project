#include "header.h"

void show_help(void)
{
    printf("\n");
    printf("------ MP3 TAG READER ------\n");
    printf("\n");

    printf("-v : View MP3 tag information\n");
    printf("-e : Edit MP3 tag information\n");

    printf("\nEdit options:\n");
    printf("-t : Edit Title\n");
    printf("-a : Edit Artist\n");
    printf("-A : Edit Album\n");
    printf("-y : Edit Year\n");
    printf("-m : Edit Content\n");
    printf("-c : Edit Comment\n");

    printf("\n");
}