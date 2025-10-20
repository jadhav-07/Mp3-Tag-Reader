/*
NAME    :  Jitesh Narayan Jadhav
DATE    :  15/10/2025
BATCH   :  25012B (25013_010)
PROJECT NAME:  Mp3_Tag_Reader
*/

#include <stdio.h>
#include <string.h>
#include "types.h"

// Friendly display names for the frames (must match FRAME_TAGS order in main.c)
const char *FRAME_NAMES[] = {
    "Title",     // TIT2
    "Album",     // TALB
    "Artist",    // TPE1
    "Year",      // TYER
    "Composer",  // TCOM
    "Genre"      // TCON
};

// Function to read and display ID3 tag details of an MP3 file
Status Mp3DisplayTag(char *argv[])
{
    // Open the MP3 file in binary read mode
    FILE *src = fopen(argv[2], "r");
    if (!src)
    {
        perror("Cannot open mp3 file");
        return VIEW_FAILURE;
    }

    // Read first 3 bytes to check ID3 identifier
    char id3[4];
    fread(id3, 1, 3, src);
    id3[3] = '\0';

    // Verify the file contains ID3 tag
    if (strcmp(id3, "ID3") != 0)
    {
        printf("This is not a valid mp3 with ID3 tag\n");
        fclose(src);
        return VIEW_FAILURE;
    }
    rewind(src);

    // Read the 10-byte ID3 header (contains version, flags, size info)
    unsigned char header[10];
    fread(header, 1, 10, src);

    // Prepare storage for tag values, initialize with "Not Available"
    char tag_values[6][MAX_FRAME_SIZE];
    for (int i = 0; i < 6; i++)
    {
        strcpy(tag_values[i], "NULL");
    }

    // Buffers for reading frame details
    char buffer[5];              // 4-character Frame ID
    unsigned char size_bytes[4]; // Frame size
    unsigned char flags[2];      // Frame flags
    unsigned char encoding;      // Text encoding

    // Loop until all frames are processed
    while (1)
    {
        // Read 4-byte frame ID
        if (fread(buffer, 1, 4, src) != 4)
            break;
        buffer[4] = '\0';

        // Stop if padding (0x00)
        if (buffer[0] == 0)
            break;

        // Read frame size (big-endian)
        fread(size_bytes, 1, 4, src);
        int frame_len = (size_bytes[0] << 24) |
                        (size_bytes[1] << 16) |
                        (size_bytes[2] << 8) |
                         size_bytes[3];

        // Read flags (2 bytes)
        fread(flags, 1, 2, src);

        // Read encoding (1 byte)
        fread(&encoding, 1, 1, src);
        frame_len -= 1;

        // Read frame text
        char text[MAX_FRAME_SIZE];
        fread(text, 1, frame_len, src);
        text[frame_len] = '\0';

        // Check if this frame matches one of our known tags
        for (int i = 0; i < 6; i++)
        {
            if (strcmp(buffer, ID3_FRAME_TAGS[i]) == 0)
            {
                strncpy(tag_values[i], text, MAX_FRAME_SIZE - 1);
                tag_values[i][MAX_FRAME_SIZE - 1] = '\0'; // safety
                break;
            }
        }
    }

    // Print output in box format
printf(" MP3 TAG DETAILS  \n");

for (int i = 0; i < 6; i++)
{
    printf(" %-10s :  %-44s \n", FRAME_NAMES[i], tag_values[i]);
}

    fclose(src);
    return VIEW_SUCCESS;
}
