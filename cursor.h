#include "terminal.h"

struct Cursor{
    size_t index;
    size_t rowOffset;
    size_t columnOffset;
};


void MoveUp(struct Cursor * cursor);

void MoveDown(struct Cursor * cursor, long filesize);

void MoveRight(struct Cursor * cursor, long filesize);

void MoveLeft(struct Cursor * cursor);
