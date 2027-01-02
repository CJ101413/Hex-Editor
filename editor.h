#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <math.h>
#include <sys/ioctl.h>

#include "terminal.h"

struct Editor{
    bool isDirty;
    size_t screenRow;
    size_t viewport;
    size_t viewportOffset;
};

struct ByteRow{
    size_t byteCount;
    size_t byteStart;
};


int GetTotalRows();

void UpdateScreenRow(struct Editor * editor, int key);

void UpdateViewPortOffset(struct Editor * editor, long filesize, int key);