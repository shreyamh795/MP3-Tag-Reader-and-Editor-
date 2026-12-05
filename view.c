#include <stdio.h>
#include <string.h>

#include "mp3.h"


/* ==========================================
   GET FRAME SIZE
   ========================================== */

unsigned int get_frame_size(unsigned char size_bytes[4])
{
    unsigned int size;

    size = ((unsigned int)size_bytes[0] << 24) |
           ((unsigned int)size_bytes[1] << 16) |
           ((unsigned int)size_bytes[2] << 8)  |
           ((unsigned int)size_bytes[3]);

    return size;
}


/* ==========================================
   PUT FRAME SIZE
   ========================================== */

void put_frame_size(unsigned int size,
                    unsigned char size_bytes[4])
{
    size_bytes[0] = (size >> 24) & 0xFF;
    size_bytes[1] = (size >> 16) & 0xFF;
    size_bytes[2] = (size >> 8) & 0xFF;
    size_bytes[3] = size & 0xFF;
}


/* ==========================================
   CHECK MP3 FILE
   ========================================== */

int is_mp3_file(const char *file_name)
{
    const char *extension;

    extension = strrchr(file_name, '.');

    if (extension == NULL)
    {
        return 0;
    }

    if (strcmp(extension, ".mp3") == 0 ||
        strcmp(extension, ".MP3") == 0)
    {
        return 1;
    }

    return 0;
}


/* ==========================================
   GET READABLE FRAME NAME
   ========================================== */

const char *get_frame_name(const char *frame_id)
{
    if (strcmp(frame_id, "TIT2") == 0)
    {
        return "Title";
    }

    if (strcmp(frame_id, "TPE1") == 0)
    {
        return "Artist";
    }

    if (strcmp(frame_id, "TALB") == 0)
    {
        return "Album";
    }

    if (strcmp(frame_id, "TYER") == 0)
    {
        return "Year";
    }

    if (strcmp(frame_id, "TCON") == 0)
    {
        return "Genre";
    }

    if (strcmp(frame_id, "COMM") == 0)
    {
        return "Comment";
    }

    return "Unknown";
}


/* ==========================================
   VIEW MP3 TAGS
   ========================================== */

void view_mp3_tags(const char *file_name)
{
    FILE *fp;

    char frame_id[5];
    unsigned char size_bytes[4];

    unsigned int frame_size;

    unsigned char flags[2];
    unsigned char encoding;

    char text[MAX_TEXT];

    unsigned int text_size;
    unsigned int remaining;

    int i;

    /* ======================================
       OPEN FILE
       ====================================== */

    fp = fopen(file_name, "rb");

    if (fp == NULL)
    {
        printf("ERROR: Unable to open file '%s'.\n",
               file_name);

        return;
    }

    /* ======================================
       CHECK ID3 HEADER
       ====================================== */

    {
        char header[3];

        if (fread(header, 1, 3, fp) != 3)
        {
            printf("ERROR: Unable to read MP3 header.\n");

            fclose(fp);
            return;
        }

        if (header[0] != 'I' ||
            header[1] != 'D' ||
            header[2] != '3')
        {
            printf("ERROR: No ID3 tag found.\n");

            fclose(fp);
            return;
        }
    }

    /* ======================================
       MOVE TO BYTE 10
       ====================================== */

    fseek(fp, 10, SEEK_SET);

    printf("\n========== MP3 TAG INFORMATION ==========\n");

    /* ======================================
       READ SIX FRAMES
       ====================================== */

    for (i = 0; i < FRAME_COUNT; i++)
    {
        /* Read frame ID */
        if (fread(frame_id, 1, 4, fp) != 4)
        {
            break;
        }

        frame_id[4] = '\0';

        /* Read frame size */
        if (fread(size_bytes, 1, 4, fp) != 4)
        {
            break;
        }

        frame_size = get_frame_size(size_bytes);

        /*
         * Read flags
         */
        if (fread(flags, 1, 2, fp) != 2)
        {
            break;
        }

        /*
         * Read encoding byte
         */
        if (frame_size > 0)
        {
            if (fread(&encoding, 1, 1, fp) != 1)
            {
                break;
            }

            remaining = frame_size - 1;

            /*
             * Read maximum 99 characters.
             */
            if (remaining > 99)
            {
                text_size = 99;
            }
            else
            {
                text_size = remaining;
            }

            if (text_size > 0)
            {
                fread(text, 1, text_size, fp);
            }

            text[text_size] = '\0';

            /*
             * Remove possible newline/null
             * characters from displayed text.
             */
            text[99] = '\0';

            printf("%-10s : %s\n",
                   get_frame_name(frame_id),
                   text);

            /*
             * Skip remaining frame data.
             */
            if (remaining > text_size)
            {
                fseek(fp,
                      remaining - text_size,
                      SEEK_CUR);
            }
        }
        else
        {
            printf("%-10s : \n",
                   get_frame_name(frame_id));
        }
    }

    printf("=========================================\n");

    fclose(fp);
}