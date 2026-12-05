//Documentation
/*
Name                        : Shreya Mahantesh Harkangi
Student ID                  : 26018_230
Batch ID                    : 26018D
Description                 : The following functions are implemented in the MP3 Tag Reader and Editor Project to view and edit the metadata of an MP3 file.

display_help()              : To display the usage instructions and available options of the MP3 Tag Reader.
                              

view_mp3_tags()             : To read and display the metadata of an MP3 file such as title, artist, album, year, genre and comment.
                             

edit_mp3_tag()              : To edit the selected metadata frame of an MP3 file while preserving the remaining MP3 data.
                              

is_mp3_file()               : To check whether the given file has an MP3 file extension.

get_frame_size()            : To convert the four bytes of the frame size into an unsigned integer value.
                             

put_frame_size()            : To convert the frame size integer into four bytes for storing it in the MP3 file.
                              

Supported Metadata Frames:
TIT2                        : Title
TPE1                        : Artist
TALB                        : Album
TYER                        : Year
TCON                        : Genre / Content
COMM                        : Comment

Command Line Options:
-h / -help                  : To display the help and usage information.

-v                          : To view the metadata of the given MP3 file.

-e <file> -t <title>       : To edit the title of the MP3 file.

-e <file> -A <artist>      : To edit the artist of the MP3 file.

-e <file> -a <album>       : To edit the album of the MP3 file.

-e <file> -y <year>        : To edit the year of the MP3 file.

-e <file> -c <genre>       : To edit the genre/content of the MP3 file.

-e <file> -C <comment>     : To edit the comment of the MP3 file.


Sample Input:
============

$ ./a.out -v sample.mp3

========== MP3 TAG INFORMATION ==========

Title      : Example Song
Artist     : Example Artist
Album      : Example Album
Year       : 2026
Genre      : Rock
Comment    : Example comment

=========================================


Sample Input for Edit:
======================

$ ./a.out -e sample.mp3 -t My New Song

Metadata updated successfully.
Frame      : TIT2
New value  : My New Song


Sample Input for Help:
======================

$ ./a.out -h

========== MP3 TAG READER ==========

HELP:
./a.out -h
./a.out -help

VIEW:
./a.out -v <mp3_file>

EDIT:
./a.out -e <mp3_file> -t <title>
./a.out -e <mp3_file> -A <artist>
./a.out -e <mp3_file> -a <album>
./a.out -e <mp3_file> -y <year>
./a.out -e <mp3_file> -c <genre>
./a.out -e <mp3_file> -C <comment>

====================================
*/
#include <stdio.h>
#include <string.h>

#include "mp3.h"

int main(int argc, char *argv[])
{
    int i;
    char new_text[500] = "";
    const char *frame_id = NULL;

    /* ==========================================
       NO ARGUMENT
       ========================================== */

    if (argc < 2)
    {
        printf("ERROR: No arguments passed.\n\n");

        display_help();

        return 1;
    }

    /* ==========================================
       HELP
       ========================================== */

    if (strcmp(argv[1], "-h") == 0 ||
        strcmp(argv[1], "-help") == 0)
    {
        display_help();

        return 0;
    }

    /* ==========================================
       VIEW
       ./a.out -v song.mp3
       ========================================== */

    if (strcmp(argv[1], "-v") == 0)
    {
        if (argc != 3)
        {
            printf("ERROR: Invalid arguments for view.\n\n");

            printf("Usage:\n");
            printf("./a.out -v <mp3_file>\n");

            return 1;
        }

        if (!is_mp3_file(argv[2]))
        {
            printf("ERROR: File must be an MP3 file.\n");
            return 1;
        }

        view_mp3_tags(argv[2]);

        return 0;
    }

    /* ==========================================
       EDIT
       ./a.out -e song.mp3 -t New Title
       ========================================== */

    if (strcmp(argv[1], "-e") == 0)
    {
        /*
         * Minimum:
         *
         * ./a.out -e song.mp3 -t Title
         *
         * argc = 5
         */

        if (argc < 5)
        {
            printf("ERROR: Invalid arguments for edit.\n\n");

            printf("Usage:\n");
            printf("./a.out -e <mp3_file> -t <title>\n");
            printf("./a.out -e <mp3_file> -A <artist>\n");
            printf("./a.out -e <mp3_file> -a <album>\n");
            printf("./a.out -e <mp3_file> -y <year>\n");
            printf("./a.out -e <mp3_file> -c <genre>\n");
            printf("./a.out -e <mp3_file> -C <comment>\n");

            return 1;
        }

        /* Check MP3 file */
        if (!is_mp3_file(argv[2]))
        {
            printf("ERROR: File must be an MP3 file.\n");
            return 1;
        }

        /* ======================================
           OPTION MAPPING
           ====================================== */

        if (strcmp(argv[3], "-t") == 0)
        {
            /* Title */
            frame_id = "TIT2";
        }
        else if (strcmp(argv[3], "-A") == 0)
        {
            /* Artist */
            frame_id = "TPE1";
        }
        else if (strcmp(argv[3], "-a") == 0)
        {
            /* Album */
            frame_id = "TALB";
        }
        else if (strcmp(argv[3], "-y") == 0)
        {
            /* Year */
            frame_id = "TYER";
        }
        else if (strcmp(argv[3], "-c") == 0)
        {
            /* Genre */
            frame_id = "TCON";
        }
        else if (strcmp(argv[3], "-C") == 0)
        {
            /* Comment */
            frame_id = "COMM";
        }
        else
        {
            printf("ERROR: Invalid edit option '%s'.\n\n", argv[3]);

            printf("Valid options:\n");
            printf("-t  Title\n");
            printf("-A  Artist\n");
            printf("-a  Album\n");
            printf("-y  Year\n");
            printf("-c  Genre\n");
            printf("-C  Comment\n");

            return 1;
        }

        /* ======================================
           COMBINE NEW TEXT
           ====================================== */

        new_text[0] = '\0';

        for (i = 4; i < argc; i++)
        {
            if (i > 4)
            {
                strcat(new_text, " ");
            }

            strcat(new_text, argv[i]);
        }

        /* ======================================
           CALL EDIT FUNCTION
           ====================================== */

        edit_mp3_tag(argv[2], frame_id, new_text);

        return 0;
    }

    /* ==========================================
       INVALID OPTION
       ========================================== */

    printf("ERROR: Invalid option '%s'.\n\n", argv[1]);

    display_help();

    return 1;
}