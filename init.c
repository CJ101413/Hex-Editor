#include "init.h"

unsigned char * InitializeBuffer(long filesize)
{
    unsigned char * buffer = malloc(filesize);
    if(buffer == NULL)
    {
        perror("Buffer Memory Allocation Failure!\n");
        exit(EXIT_FAILURE);
    }

    return buffer;
}

unsigned int * InitializeOffsets(long filesize)
{
   unsigned int * offsets = malloc(sizeof(unsigned int) * ceil(filesize / 16.0));
    if(offsets == NULL)
    {
        perror("Offset Memory Allocation Failure!\n");
        exit(EXIT_FAILURE);
    }

    return offsets;
}

struct ByteRow * InitializeByteRows(long filesize)
{
   struct ByteRow * byteRows = malloc(sizeof(struct ByteRow) * ceil(filesize / 16.0));
    if(byteRows == NULL)
    {
        perror("ByteRows Memory Allocation Failure!\n");
        exit(EXIT_FAILURE);
    }

    return byteRows;
}

unsigned int * FillOffsets(long filesize)
{
    unsigned int * offsets = InitializeOffsets(filesize);

    size_t lineCount = ceil(filesize / 16.0);
    int offset = 0;

    for (size_t i = 0; i < lineCount; i++)
    {
        offsets[i] = offset;
        offset += 16;
    }

    return offsets;
}

struct ByteRow * FillByteRows(long filesize)
{
    struct ByteRow * byteRows = InitializeByteRows(filesize);
    size_t lineCount = ceil(filesize / 16.0);
    long totalBytes = filesize;
    int byteStart = 0;

    for (size_t i = 0; i < lineCount; i++)
    {
        struct ByteRow byteRow;

        if(totalBytes - 16 > 0)
        {
            byteRow.byteCount = 16;
            byteRow.byteStart = byteStart;
            //printf("Added 16 bytes\r\n");

            totalBytes -= 16;
            byteStart += 16;
        }
        else
        {
            //printf("Added remaining bytes: %li\r\n", totalBytes);
            byteRow.byteCount = totalBytes;
            byteRow.byteStart = byteStart;
        }

        byteRows[i] = byteRow;
        printf("%zu\r\n", byteRow.byteCount);
        printf("%zu\r\n", byteRows[i].byteCount);
        fflush(stdout);
    }

    return byteRows; // Spent 30 minutes debugging to realise I never returned a value.
}