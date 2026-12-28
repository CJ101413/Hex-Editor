#include "editor.h"
#include "cursor.h"
#include "terminal.h"

void MoveCursor(struct Cursor * cursor, struct Editor * editor, long filesize, int key);

void DrawScreen(struct ByteRow * byteRows, struct Editor * editor, unsigned int * offsets, unsigned char * buffer, struct Cursor * cursor, long filesize);

void RefreshScreen();