/*
NAME    :  Jitesh Narayan Jadhav
DATE    :  15/10/2025
BATCH   :  25012B (25013_010)
PROJECT NAME:  Mp3_Tag_Reader
*/

#include <stdio.h>
#include <string.h>
#include "types.h"

// Define the global arrays (they are declared as extern in types.h)

// Frame IDs used in MP3 ID3 tags
// Example: TIT2 = Title, TALB = Album, TPE1 = Artist, etc.

char *ID3_FRAME_TAGS[] = {"TIT2", "TALB", "TPE1", "TYER", "TCOM", "TCON"};

// Command-line flags to edit corresponding frames
// Example: -t for title, -A for album, etc.
char *COMMAND_FLAGS[]  = {"-t", "-A", "-a", "-y", "-m", "-c"};

// Function to print usage for view mode
void view_usage(char *prog_name)
{
    printf("Usage (view): %s -v <filename.mp3>\n", prog_name);
}

// Function to print usage for edit mode
void edit_usage(char *prog_name)
{
    printf("Usage (edit): %s -e -t/-a/-A/-m/-y/-c <new_text> <filename.mp3>\n", prog_name);
}

// main function: entry point

int main(int argc, char *argv[]) 
{
    // If user selected the "view" option (-v)
    if (check_operation_type(argv) == OPERATION_VIEW) 
    {

        // Ensure correct number of arguments for view operation
        if (argc != 3) 
        {
            printf("Invalid arguments.\n");
            view_usage(argv[0]);   // show only view usage
            return VIEW_FAILURE; 
        }

        // Call the view() function to display MP3 tag information
        if (Mp3DisplayTag(argv) == VIEW_FAILURE) 
        {
            printf("Unable to display mp3 information.\n");
            return VIEW_FAILURE; 
        }
    }
    // If user selected the "edit" option (-e)
    else if (check_operation_type(argv) == OPERATION_EDIT) 
    {
        printf("\n______________________ EDIT MODE ____________________________\n\n\n");

        // Ensure correct number of arguments for edit operation
        if (argc != 5) 
        {
            printf("Invalid arguments.\n");
            edit_usage(argv[0]);                                 // show only edit usage
            return EDIT_FAILURE; 
        }

        // Call the edit() function to modify MP3 metadata
        if (Mp3EditTag(argv) == EDIT_FAILURE) 
        {
            printf("\n");
            printf("Editing failed. Please check the file.\n\n");
            return EDIT_FAILURE; 
        }
    }
    // If neither -v nor -e is given
    else if (check_operation_type(argv) == OPERATION_UNSUPPORTED  ) 
    {
        printf("\nnInvalid operation\n");
        printf("Invalid option. Use -v (view), -e (edit)\n\n");
         printf( "To view please pass like: ./a.out -v <mp3_filename>\n"
            "To edit please pass like: ./a.out -t/-a/-A/-m/-y/-c <changing text> <mp3_filename>\n");
        return 0; 
    }

    return 0; 
}

// Function to check which operation the user requested (-v or -e)

OperationType check_operation_type(char *argv[]) 
{
    if (strcmp(argv[1], "-v") == 0)
        return OPERATION_VIEW;                             // View mode
    else if (strcmp(argv[1], "-e") == 0)
        return OPERATION_EDIT;                           // Edit mode
    else
        return OPERATION_UNSUPPORTED  ;                    // Invalid option
}
