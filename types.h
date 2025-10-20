#ifndef TYPES_H
#define TYPES_H
#define PAD "         "   // 9 spaces for centering

#define MAX_FRAME_SIZE 10000   // Maximum buffer size for reading ID3 frame text

typedef enum
{
    VIEW_SUCCESS,  // Viewing MP3 tags succeeded
    VIEW_FAILURE,  // Viewing MP3 tags failed
    EDIT_SUCCESS,  // Editing MP3 tags succeeded
    EDIT_FAILURE   // Editing MP3 tags failed
}Status;

typedef enum
{
    OPERATION_VIEW,       // User wants to view MP3 tags
    OPERATION_EDIT,       // User wants to edit MP3 tags
    OPERATION_UNSUPPORTED     // Invalid or unsupported operation
} OperationType;

extern char *ID3_FRAME_TAGS[];  // Array of valid ID3 tag frame IDs (e.g., "TIT2", "TPE1")
extern char *COMMAND_FLAGS[];   // Array of corresponding command-line flags (e.g., "-t", "-a")

Status Mp3EditTag(char *argv[]);                  // Function to view MP3 tags
Status Mp3DisplayTag(char *argv[]);                  // Function to edit a specific MP3 tag
OperationType check_operation_type(char *argv[]);  // Determine user operation type

#endif
