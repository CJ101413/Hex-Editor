#include "terminal.h"

struct Editor; 

struct Cursor{
    size_t index;
    size_t rowOffset;
    size_t columnOffset;
};

void MoveCursor(struct Cursor * cursor, struct Editor * editor, long filesize, int key);