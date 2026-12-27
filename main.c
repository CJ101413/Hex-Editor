#include "editor.h"
#include "terminal.h"
#include "cursor.h"

struct Editor editor;
struct Cursor cursor = {0,0,0};

int main()
{
    enableRawMode();

    char * filepath = "/home/joshua/dev/Hex-Editor/test.txt";
    FILE * file = fopen(filepath, "rb");
    if(file == NULL){
        perror("Error Opening File\n");
        return 1;
    }
    fseek(file, 0, SEEK_END);
    long filesize = ftell(file);
    rewind(file);

    editor.viewport = GetTotalRows();

    unsigned char * buffer = InitializeBuffer(filesize);
    fread(buffer, sizeof(char), filesize, file);

    unsigned int * offsets = InitializeOffsets(filesize);
    FillOffsets(offsets, filesize);

    struct ByteRow * byteRows = InitializeByteRows(filesize);
    FillByteRows(byteRows, filesize);

    while (1)
    {
        RefreshScreen();
        DrawScreen(byteRows, offsets, buffer, &cursor, filesize);

        int key = editorProcessKeyPress();

        if(key == UP_ARROW || DOWN_ARROW || RIGHT_ARROW || LEFT_ARROW){
            MoveCursor(&cursor, &editor, filesize, key);
        }
    }
    

    

    fclose(file);
    free(buffer);
    free(offsets);
    free(byteRows);
    disableRawMode();
}