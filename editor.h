#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <sys/ioctl.h>

#include "cursor.h"

struct Editor{
    size_t viewport;
    size_t viewportOffset;
};

struct ByteRow{
    size_t byteCount;
    size_t byteStart;
};


int GetTotalRows();

unsigned char * InitializeBuffer(long filesize);

unsigned int * InitializeOffsets(long filesize);

struct ByteRow * InitializeByteRows(long filesize);

void FillOffsets(unsigned int * offsets, long filesize);

void FillByteRows(struct ByteRow * byteRows, long filesize);

void DrawScreen(struct ByteRow * byteRows, unsigned int * offsets, unsigned char * buffer, struct Cursor * cursor, long filesize);