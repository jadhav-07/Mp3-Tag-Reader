/*
NAME    :  Jitesh Narayan Jadhav
DATE    :  15/10/2025
BATCH   :  25012B (25013_010)
PROJECT NAME:  Mp3_Tag_Reader
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "types.h"

/*
 * Function: edit
 * ----------------------------
 *   Edit a specific ID3 tag in an MP3 file.
 *
 *   argv: command-line arguments
 *          argv[2] = tag flag (-t/-a/-A/-y/-m/-c)
 *          argv[3] = replacement text
 *          argv[4] = MP3 filename
 *
 *   returns: e_success if tag is updated, e_failure otherwise
 */
Status Mp3EditTag(char *argv[])
{
    char *mp3_file;                          // Pointer to hold MP3 filename
    char *replacement_text = argv[3];        // New text to replace the old tag

    /* ======== Identify tag to edit ======== */
    int tag_pos = -1;
    for (int i = 0; i < 6; i++)
    {
        if (strcmp(argv[2], COMMAND_FLAGS[i]) == 0) // Match command flag
        {
            tag_pos = i;                         // Save index of the tag
            break;
        }
    }

    if (tag_pos == -1)
    {
        printf("Error: Invalid tag option '%s'. Use -t, -a, -A, -y, -m, or -c.\n", argv[2]);
        return EDIT_FAILURE;
    }

    /* ======== Validate MP3 filename ======== */
    if (strlen(argv[4]) < 4 || strcmp(argv[4] + strlen(argv[4]) - 4, ".mp3") != 0)
    {
        printf("Error: File '%s' must have a .mp3 extension.\n", argv[4]);
        return EDIT_FAILURE;
    }
    mp3_file = argv[4];

    /* ======== Open source MP3 ========*/
    FILE *src = fopen(mp3_file, "rb");
    if (!src)
    {
        perror("Error: Could not open source MP3 file");
        return EDIT_FAILURE;
    }

    /* ======== Verify ID3 tag ======== */
    char id3_header[4];
    fread(id3_header, 1, 3, src);        // Read first 3 bytes
    id3_header[3] = '\0';

    if (strcmp(id3_header, "ID3") != 0)
    {
        printf("Error: File '%s' does not contain an ID3 tag.\n", mp3_file);
        fclose(src);
        return EDIT_FAILURE;
    }
    rewind(src);

    /* ======== Create temporary file ======== */
    FILE *temp = fopen("temp.mp3", "wb");
    if (!temp)
    {
        perror("Error: Could not create temporary file");
        fclose(src);
        return EDIT_FAILURE;
    }

    /*======== Copy ID3 header unchanged ======== */
    unsigned char id3_bytes[10];
    fread(id3_bytes, 1, 10, src);
    fwrite(id3_bytes, 1, 10, temp);

    /* ======== Frame buffers ======== */
    char frame_id[5];                  // Frame ID (e.g., "TIT2")
    unsigned char size_bytes[4];       // Frame size field
    unsigned char frame_flags[2];      // Frame flags
    unsigned char text_encoding;       // Text encoding byte

    int found_tags = 0;                // Counter for processed frames
    int modified = 0;                  // Flag to indicate if edit occurred

    /* ======== Loop through frames ======== */
    while (found_tags < 6)
    {
        /* Read frame ID */
        if (fread(frame_id, 1, 4, src) != 4)
            break;                             // End of frames
        frame_id[4] = '\0';

        if (frame_id[0] == 0)                 // Padding reached
            break;

        /* Check if frame matches any known tag */
        int current_tag = -1;
        for (int i = 0; i < 6; i++)
        {
            if (strcmp(frame_id, ID3_FRAME_TAGS[i]) == 0)
            {
                current_tag = i;                   // Save matching index
                found_tags++;
                break;
            }
        }

        /* Write frame ID to temp file */
        fwrite(frame_id, 1, 4, temp);

        /* Read and write frame size */
        fread(size_bytes, 1, 4, src);
        fwrite(size_bytes, 1, 4, temp);

        /* Convert big-endian size to integer */
        int frame_len = (size_bytes[0] << 24) |
                        (size_bytes[1] << 16) |
                        (size_bytes[2] << 8)  |
                         size_bytes[3];

        /* Read and write frame flags */
        fread(frame_flags, 1, 2, src);
        fwrite(frame_flags, 1, 2, temp);

        /* Read and write encoding byte */
        fread(&text_encoding, 1, 1, src);
        fwrite(&text_encoding, 1, 1, temp);

        frame_len -= 1;  // Exclude encoding byte

        /* ======== Edit target frame ======== */
        if (current_tag == tag_pos)
        {
            modified = 1;

            if (strcmp(frame_id, "COMM") == 0)            // Special handling for comment 
            {
                /* Read and write language (3 bytes) */
                unsigned char lang[3];
                fread(lang, 1, 3, src);
                fwrite(lang, 1, 3, temp);

                frame_len -= 3;

                /* Copy short description until null terminator */
                char ch;
                do {
                    fread(&ch, 1, 1, src);
                    fwrite(&ch, 1, 1, temp);
                    frame_len--;
                } while (ch != '\0' && frame_len > 0);

                /* Replace actual comment text */
                int text_len = strlen(replacement_text);

                if (text_len > frame_len)
                    text_len = frame_len;

                fwrite(replacement_text, 1, text_len, temp);

                /* Fill remaining space with zeros */
                for (int i = text_len; i < frame_len; i++)
                    fputc(0, temp);

                /* Skip old comment text */
                fseek(src, frame_len, SEEK_CUR);
            }
            else
            {
                /* Normal text frames (TIT2, TALB, TYER, etc.) */
                int text_len = strlen(replacement_text);

                /* Prevent overflow */
                if (text_len > frame_len)
                    text_len = frame_len;

                /* Write replacement text */
                fwrite(replacement_text, 1, text_len, temp);

                /* Fill remaining space with zeros */
                for (int i = text_len; i < frame_len; i++)
                    fputc(0, temp);

                /* Skip old text in source file */
                fseek(src, frame_len, SEEK_CUR);
            }
        }
        else
        {
            /* Copy frame content as-is */
            char *frame_content = malloc(frame_len);
            if (!frame_content)
            {
                printf("Error: Memory allocation failed.\n");
                fclose(src);
                fclose(temp);
                return EDIT_FAILURE;
            }

            fread(frame_content, 1, frame_len, src);
            fwrite(frame_content, 1, frame_len, temp);
            free(frame_content);
        }
    }

    /* ======== Copy remaining audio data ======== */
    char buffer[12000];
    int nread;
    while ((nread = fread(buffer, 1, sizeof(buffer), src)) > 0)
        fwrite(buffer, 1, nread, temp);

    /* ======== Close files ======== */
    fclose(src);
    fclose(temp);

    /* ======== Replace original file  ======== */
    if (remove(mp3_file) != 0)
        perror("Warning: Could not remove original MP3 file");
    if (rename("temp.mp3", mp3_file) != 0)
        perror("Warning: Could not rename temporary file");

    /* ======== Display result ======== */
    if (modified)
        printf("Success: Tag '%s' has been updated in '%s'.\n\n\n",
               ID3_FRAME_TAGS[tag_pos], mp3_file);
    else
        printf("Notice: Tag '%s' not found in '%s'. No changes made.\n\n\n",
               ID3_FRAME_TAGS[tag_pos], mp3_file);

    printf("_____________________Your tag edit completed _____________________\n\n\n");

    return EDIT_SUCCESS;
}
