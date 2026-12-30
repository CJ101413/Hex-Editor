#include "renderer.h"

void MoveCursor(struct Cursor * cursor, struct Editor * editor, long filesize, int key)
{
    switch (key)
    {
    case UP_ARROW:
        MoveUp(cursor);
        UpdateScreenRow(editor, key);
        UpdateViewPortOffset(editor, filesize, key);
        break;
    case DOWN_ARROW:
        MoveDown(cursor, filesize);
        UpdateScreenRow(editor, key);
        UpdateViewPortOffset(editor, filesize, key);
        break;
    case RIGHT_ARROW:
        MoveRight(cursor, filesize);
        break;
    case LEFT_ARROW:
        MoveLeft(cursor);
        break;
    }

    cursor->rowOffset = floor(cursor->index / 16.0);
    cursor->columnOffset = cursor->index - (cursor->rowOffset * 16.0);
}

void DrawScreen(struct ByteRow * byteRows, struct Editor * editor, unsigned int * offsets, unsigned char * buffer, struct Cursor * cursor, long filesize)
{
    size_t i = 0;

    while(i < editor->viewport && i < ceil(filesize / 16.0))
    {
       printf("%08X ; ", offsets[i + editor->viewportOffset]);

       for (size_t j = 0; j < byteRows[i + editor->viewportOffset].byteCount; j++)
       {
            if((byteRows[i + editor->viewportOffset].byteStart + j) == cursor->index)
                printf("\033[30;43m%02X\033[0m ", buffer[byteRows[i + editor->viewportOffset].byteStart + j]);    
            else
                printf("%02X ", buffer[byteRows[i + editor->viewportOffset].byteStart + j]);
       }

       if(byteRows[i + editor->viewportOffset].byteCount < 16) //Partial Row
       {
            size_t remainingSpace = 16 - byteRows[i + editor->viewportOffset].byteCount;

            for (size_t i = 0; i < remainingSpace; i++)
            {
                printf("   ");
            }
       }

       printf("; ");

       for (size_t j = 0; j < byteRows[i + editor->viewportOffset].byteCount; j++)
       {
            printf("%c", buffer[byteRows[i + editor->viewportOffset].byteStart + j]);
       }

       if(i == (editor->viewport - 1)){
            fflush(stdout);
       }
       else{
            printf("\r\n");
       }
       
       i++;
    }
}

void RefreshScreen()
{
    printf("\033[2J\033[3J\033[H");
}