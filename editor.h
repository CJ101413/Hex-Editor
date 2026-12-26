#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Editor{
    
    size_t viewport;
    size_t viewport_offset;
    size_t columnoffset;
    size_t rowoffset;
    size_t lineCount;
    size_t offset;
};

struct ByteRow{
    size_t byteCount;
    size_t byteStart;
};

unsigned char * InitializeBuffer(long filesize);

unsigned int * InitializeOffsets(long filesize);

struct ByteRow * InitializeByteRows(long filesize);

void FillOffsets(unsigned int * offsets, long filesize);

void FillByteRows(struct ByteRow * byteRows, long filesize);