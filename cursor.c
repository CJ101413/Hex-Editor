#include "cursor.h"

void MoveUp(struct Cursor * cursor)
{
    if(cursor->index >= 16){
        cursor->index -= 16;
    }
}

void MoveDown(struct Cursor * cursor, long filesize)
{
    if(cursor->index + 16 < filesize){
        cursor->index += 16;
    }
}

void MoveRight(struct Cursor * cursor, long filesize)
{
    if(cursor->columnOffset != 15 && cursor->index + 1 < filesize){
        cursor->index++;
    }
}

void MoveLeft(struct Cursor * cursor)
{
    if(cursor->columnOffset != 0){
        cursor->index--;
    }
}