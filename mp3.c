#include <stdio.h>

#include "mp3.h"

void display_help(void)
{
    printf("\n");
    printf("========== MP3 TAG READER ==========\n");

    printf("\nHELP:\n");
    printf("./a.out -h\n");
    printf("./a.out -help\n");

    printf("\nVIEW:\n");
    printf("./a.out -v <mp3_file>\n");

    printf("\nEDIT:\n");
    printf("./a.out -e <mp3_file> -t <title>\n");
    printf("./a.out -e <mp3_file> -A <artist>\n");
    printf("./a.out -e <mp3_file> -a <album>\n");
    printf("./a.out -e <mp3_file> -y <year>\n");
    printf("./a.out -e <mp3_file> -c <genre>\n");
    printf("./a.out -e <mp3_file> -C <comment>\n");

    printf("\nOPTIONS:\n");
    printf("-t : Title\n");
    printf("-A : Artist\n");
    printf("-a : Album\n");
    printf("-y : Year\n");
    printf("-c : Genre / Content\n");
    printf("-C : Comment\n");

    printf("\n====================================\n");
}