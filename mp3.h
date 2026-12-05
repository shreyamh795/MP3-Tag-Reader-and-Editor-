#ifndef MP3_H
#define MP3_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Maximum text that we display */
#define MAX_TEXT 100

/* Number of supported ID3 frames */
#define FRAME_COUNT 6

/* View */
void view_mp3_tags(const char *file_name);

/* Edit */
void edit_mp3_tag(const char *file_name,
                  const char *selected_id,
                  const char *new_text);

/* Help */
void display_help(void);

/* Check MP3 extension */
int is_mp3_file(const char *file_name);

/* Convert 4-byte big-endian size to integer */
unsigned int get_frame_size(unsigned char size_bytes[4]);

/* Convert integer size to 4-byte big-endian */
void put_frame_size(unsigned int size, unsigned char size_bytes[4]);

#endif