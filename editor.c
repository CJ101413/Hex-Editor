#include "editor.h"

struct winsize ws;

int GetTotalRows()
{
    int result = ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);
    if(result < 0){
        perror("Error Getting Total Rows!\n");
        exit(EXIT_FAILURE);
    }

    return ws.ws_row;
}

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

void FillOffsets(unsigned int * offsets, long filesize)
{
    size_t lineCount = ceil(filesize / 16.0);
    int offset = 0;

    for (size_t i = 0; i < lineCount; i++)
    {
        offsets[i] = offset;
        offset += 16;
    }
}

void FillByteRows(struct ByteRow * byteRows, long filesize)
{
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
    }
}

void DrawScreen(struct ByteRow * byteRows, unsigned int * offsets, unsigned char * buffer, struct Cursor * cursor, long filesize)
{
    for (size_t i = 0; i < ceil(filesize / 16.0); i++)
    {
       printf("%08X ; ", offsets[i]);

       for (size_t j = 0; j < byteRows[i].byteCount; j++)
       {
            if((byteRows[i].byteStart + j) == cursor->index)
                printf("\033[30;43m%02X\033[0m ", buffer[byteRows[i].byteStart + j]);    
            else
                printf("%02X ", buffer[byteRows[i].byteStart + j]);
       }

       if(byteRows[i].byteCount < 16) //Partial Row
       {
            size_t remainingSpace = 16 - byteRows[i].byteCount;

            for (size_t i = 0; i < remainingSpace; i++)
            {
                printf("   ");
            }
            
       }

       printf("; ");

       for (size_t j = 0; j < byteRows[i].byteCount; j++)
       {
            printf("%c", buffer[byteRows[i].byteStart + j]);
       }

       printf("\r\n");
    }
}