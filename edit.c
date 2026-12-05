#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mp3.h"


/* ==========================================
   EDIT MP3 TAG
   ========================================== */

void edit_mp3_tag(const char *file_name,
                  const char *selected_id,
                  const char *new_text)
{
    FILE *src;
    FILE *temp;

    unsigned char header[10];

    char frame_id[5];

    unsigned char size_bytes[4];
    unsigned char new_size_bytes[4];

    unsigned char flags[2];

    unsigned char encoding;

    unsigned int frame_size;
    unsigned int new_size;

    unsigned char *data;

    int i;
    int found = 0;

    int ch;


    /* ======================================
       OPEN ORIGINAL FILE
       ====================================== */

    src = fopen(file_name, "rb");

    if (src == NULL)
    {
        printf("ERROR: Unable to open '%s'.\n",
               file_name);

        return;
    }


    /* ======================================
       CREATE TEMP FILE
       ====================================== */

    temp = fopen("temp.mp3", "wb");

    if (temp == NULL)
    {
        printf("ERROR: Unable to create temp.mp3.\n");

        fclose(src);

        return;
    }


    /* ======================================
       READ AND COPY 10-BYTE HEADER
       ====================================== */

    if (fread(header, 1, 10, src) != 10)
    {
        printf("ERROR: Unable to read MP3 header.\n");

        fclose(src);
        fclose(temp);

        remove("temp.mp3");

        return;
    }

    /* Check ID3 */
    if (header[0] != 'I' ||
        header[1] != 'D' ||
        header[2] != '3')
    {
        printf("ERROR: No ID3 tag found.\n");

        fclose(src);
        fclose(temp);

        remove("temp.mp3");

        return;
    }

    /* Copy header */
    fwrite(header, 1, 10, temp);


    /* ======================================
       PROCESS SIX FRAMES
       ====================================== */

    for (i = 0; i < FRAME_COUNT; i++)
    {
        /* -------------------------------
           READ FRAME ID
           ------------------------------- */

        if (fread(frame_id, 1, 4, src) != 4)
        {
            printf("ERROR: Unable to read frame ID.\n");

            fclose(src);
            fclose(temp);

            remove("temp.mp3");

            return;
        }

        frame_id[4] = '\0';


        /* -------------------------------
           READ FRAME SIZE
           ------------------------------- */

        if (fread(size_bytes, 1, 4, src) != 4)
        {
            printf("ERROR: Unable to read frame size.\n");

            fclose(src);
            fclose(temp);

            remove("temp.mp3");

            return;
        }

        frame_size = get_frame_size(size_bytes);


        /* -------------------------------
           READ FLAGS
           ------------------------------- */

        if (fread(flags, 1, 2, src) != 2)
        {
            printf("ERROR: Unable to read frame flags.\n");

            fclose(src);
            fclose(temp);

            remove("temp.mp3");

            return;
        }


        /* =================================
           SELECTED FRAME
           ================================= */

        if (strcmp(frame_id, selected_id) == 0)
        {
            found = 1;

            /*
             * New frame size:
             *
             * encoding byte = 1
             * text           = strlen(new_text)
             */

            new_size = strlen(new_text) + 1;

            put_frame_size(new_size,
                           new_size_bytes);


            /* -----------------------------
               WRITE FRAME ID
               ----------------------------- */

            fwrite(frame_id, 1, 4, temp);


            /* -----------------------------
               WRITE NEW SIZE
               ----------------------------- */

            fwrite(new_size_bytes, 1, 4, temp);


            /* -----------------------------
               WRITE ORIGINAL FLAGS
               ----------------------------- */

            fwrite(flags, 1, 2, temp);


            /* -----------------------------
               WRITE ENCODING
               ----------------------------- */

            encoding = 0;

            fwrite(&encoding, 1, 1, temp);


            /* -----------------------------
               WRITE NEW TEXT
               ----------------------------- */

            fwrite(new_text,
                   1,
                   strlen(new_text),
                   temp);


            /* -----------------------------
               SKIP OLD FRAME DATA
               ----------------------------- */

            fseek(src,
                  frame_size,
                  SEEK_CUR);
        }


        /* =================================
           UNCHANGED FRAME
           ================================= */

        else
        {
            /*
             * Allocate memory for old frame.
             */

            data = malloc(frame_size);

            if (data == NULL && frame_size != 0)
            {
                printf("ERROR: Memory allocation failed.\n");

                fclose(src);
                fclose(temp);

                remove("temp.mp3");

                return;
            }


            /*
             * Read old frame data.
             */

            if (frame_size > 0)
            {
                if (fread(data,
                          1,
                          frame_size,
                          src) != frame_size)
                {
                    printf("ERROR: Unable to read frame data.\n");

                    free(data);

                    fclose(src);
                    fclose(temp);

                    remove("temp.mp3");

                    return;
                }
            }


            /*
             * Copy complete frame.
             */

            fwrite(frame_id,
                   1,
                   4,
                   temp);

            fwrite(size_bytes,
                   1,
                   4,
                   temp);

            fwrite(flags,
                   1,
                   2,
                   temp);

            if (frame_size > 0)
            {
                fwrite(data,
                       1,
                       frame_size,
                       temp);
            }


            free(data);
        }
    }


    /* ======================================
       COPY REMAINING MP3 DATA
       ====================================== */

    while ((ch = fgetc(src)) != EOF)
    {
        fputc(ch, temp);
    }


    /* ======================================
       CLOSE FILES
       ====================================== */

    fclose(src);
    fclose(temp);


    /* ======================================
       CHECK WHETHER FRAME WAS FOUND
       ====================================== */

    if (!found)
    {
        printf("ERROR: Frame %s not found.\n",
               selected_id);

        remove("temp.mp3");

        return;
    }


    /* ======================================
       REPLACE ORIGINAL FILE
       ====================================== */

    if (remove(file_name) != 0)
    {
        printf("ERROR: Unable to remove original file.\n");

        remove("temp.mp3");

        return;
    }


    if (rename("temp.mp3", file_name) != 0)
    {
        printf("ERROR: Unable to rename temp.mp3.\n");

        return;
    }


    /* ======================================
       SUCCESS
       ====================================== */

    printf("\nMetadata updated successfully.\n");

    printf("Frame  : %s\n", selected_id);
    printf("New value : %s\n", new_text);
}