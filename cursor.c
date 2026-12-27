#include "cursor.h"


void MoveCursor(struct Cursor * cursor, struct Editor * editor, long filesize, int key)
{
    switch (key)
    {
    case UP_ARROW:
        if(cursor->index - 16 > 0){
            cursor->index -= 16;
        }
        break;
    case DOWN_ARROW:
        if(cursor->index + 16 < filesize){
            cursor->index += 16;
        }
        break;
    case RIGHT_ARROW:
        if(cursor->columnOffset != 15 && cursor->index + 1 < filesize){
            cursor->index++;
        }
        break;
    case LEFT_ARROW:
        if(cursor->columnOffset != 0){
            cursor->index--;
        }
        break;
    }

    cursor->rowOffset = floor(cursor->index / 16.0);
    cursor->columnOffset = cursor->index - (cursor->rowOffset * 16.0);
}