#include <errno.h>
#include <string.h>

#include "editor.h"
#include "terminal.h"
#include "cursor.h"
#include "init.h"
#include "renderer.h"

struct Editor editor = {false,0,0,0};
struct Cursor cursor = {0,0,0};

void CheckFile(FILE * file)
{
    if(file == NULL)
    {   
        fprintf(stderr, "Error %d: %s\r\n", errno, strerror(errno));
        exit(EXIT_FAILURE);
    }
}

void PrintStatus(char * msg, int viewport)
{
    printf("\x1b[%d;%dH", viewport, 0);
    printf("\x1b[%d;1H\x1b[107;30m %s! \x1b[K\x1b[0m", viewport, msg);
    fflush(stdout);
}

void CheckStatus(int viewport, struct Editor * editor)
{
    if(editor->isDirty == true)
    {
        PrintStatus("Progress Unsaved!", viewport);
    }
    else
    {
        PrintStatus("Progress Saved.", viewport);
    }
}

int main(int argc, char * argv[])
{
    if(argc != 2){
        fprintf(stderr, "Invalid arguments!\n");
        exit(EXIT_FAILURE);
    }

    char * filepath = argv[1];
    FILE * file = fopen(filepath, "rb+");

    CheckFile(file);

    fseek(file, 0, SEEK_END);
    long filesize = ftell(file);
    rewind(file);

    enableRawMode();
    editor.viewport = GetTotalRows() - 1; //for status bar

    unsigned char * buffer = InitializeBuffer(filesize);
    fread(buffer, sizeof(char), filesize, file);
    rewind(file);

    unsigned int * offsets = FillOffsets(filesize);
    struct ByteRow * byteRows = FillByteRows(filesize);

    while (1)
    {
        RefreshScreen();
        DrawScreen(byteRows, &editor, offsets, buffer, &cursor, filesize);
        CheckStatus(editor.viewport + 1, &editor);

        int key = editorProcessKeyPress();

        if(key == UP_ARROW || key == DOWN_ARROW || key == RIGHT_ARROW || key == LEFT_ARROW){
            MoveCursor(&cursor, &editor, filesize, key);
        }
        else if(key == CTRL_KEY('S')){
            fwrite(buffer, filesize, sizeof(char), file);
            rewind(file);
            editor.isDirty = false;
        }
        else if(key == -1 || key == NULL){
            continue;
        }
        else{
            buffer[cursor.index] = key;
            editor.isDirty = true;
        }
}

    fclose(file);
    free(buffer);
    free(offsets);
    free(byteRows);
    disableRawMode();
}