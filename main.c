#include <errno.h>
#include <string.h>

#include "editor.h"
#include "terminal.h"
#include "cursor.h"
#include "init.h"
#include "renderer.h"

struct Editor editor = {0,0,0};
struct Cursor cursor = {0,0,0};

void CheckFile(FILE * file)
{
    if(file == NULL)
    {   
        fprintf(stderr, "Error %d: %s\r\n", errno, strerror(errno));
        exit(EXIT_FAILURE);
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
    editor.viewport = GetTotalRows();

    unsigned char * buffer = InitializeBuffer(filesize);
    fread(buffer, sizeof(char), filesize, file);
    rewind(file);

    unsigned int * offsets = FillOffsets(filesize);
    struct ByteRow * byteRows = FillByteRows(filesize);

    while (1)
    {
        RefreshScreen();
        DrawScreen(byteRows, &editor, offsets, buffer, &cursor, filesize);

        int key = editorProcessKeyPress();

        if(key == UP_ARROW || key == DOWN_ARROW || key == RIGHT_ARROW || key == LEFT_ARROW){
            MoveCursor(&cursor, &editor, filesize, key);
        }
        else if(key == CTRL_KEY('S')){
            fwrite(buffer, filesize, sizeof(char), file);
            rewind(file);
        }
        else if(key == -1 || key == NULL){
            continue;
        }
        else{
            buffer[cursor.index] = key;
        }
    }

    fclose(file);
    free(buffer);
    free(offsets);
    free(byteRows);
    disableRawMode();
}