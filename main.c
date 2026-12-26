#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ioctl.h>

#include "editor.h"
#include "terminal.h"


struct winsize ws;

int main()
{
    enableRawMode();

    char * filepath = "/home/joshua/dev/Hex-Editor/test.txt";
    FILE * file = fopen(filepath, "rb");
    if(file == NULL){
        perror("Error Opening File\n");
        return 1;
    }
    fseek(file, 0, SEEK_END);
    long filesize = ftell(file);
    rewind(file);

    ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);

    unsigned char * buffer = InitializeBuffer(filesize);
    fread(buffer, sizeof(char), filesize, file);


    unsigned int * offsets = InitializeOffsets(filesize);
    FillOffsets(offsets, filesize);

    struct ByteRow * byteRows = InitializeByteRows(filesize);
    FillByteRows(byteRows, filesize);

    for (size_t i = 0; i < ceil(filesize / 16.0); i++)
    {
       printf("%08X ; ", offsets[i]);

       for (size_t j = 0; j < byteRows[i].byteCount; j++)
       {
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
    

    fclose(file);
    free(buffer);
    free(offsets);
    disableRawMode();
}