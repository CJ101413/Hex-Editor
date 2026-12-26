#include <stdio.h>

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