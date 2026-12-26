#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>

#include "editor.h"
#include "terminal.h"


struct HighlightState{
    unsigned char * mask;
    long length;
    int index;
    int rowIndex;
};


struct HighlightState hs;
struct Editor ed;
struct winsize ws;



void UpdateHIndex(struct HighlightState * hs)
{
    for (int i = 0; i < hs->length; i++)
    {
        if(hs->mask[i] == '1'){
            hs->index = i;
            break;
        }
    }
}

void UpdateCursorScreenRow(struct  Editor * ed, struct HighlightState * hs)
{
    ed->viewport_offset = ((hs->index - ed->columnoffset) / 16) - (ed->rowoffset / 16);
}

void HighlightByte(struct HighlightState * hs, int arrowKey)
{
    //int hIndex;

   UpdateHIndex(hs);

    if(arrowKey == RIGHT_ARROW)
    {
        if(hs->index + 1 < hs->length){
            hs->mask[hs->index + 1] = '1';
            hs->mask[hs->index] = '0';    
        }
    }
    if(arrowKey == LEFT_ARROW)
    {
        if(hs->index - 1 >= 0){
            hs->mask[hs->index - 1] = '1';
            hs->mask[hs->index] = '0'; 
        }
    }
    if(arrowKey == DOWN_ARROW)
    {
        if(hs->index + 16 < hs->length){
            hs->mask[hs->index + 16] = '1';
            hs->mask[hs->index] = '0'; 
            hs->rowIndex++;
        }
    }
    if(arrowKey == UP_ARROW)
    {
        if(hs->index - 16 >= 0){
            hs->mask[hs->index - 16] = '1';
            hs->mask[hs->index] = '0'; 
            hs->rowIndex--;
        }
    }
}



void PrintOffset(size_t offset)
{
    printf("%08zX ; ", offset);
}

int PrintHex(unsigned char * buffer, unsigned char * isHighlighted, size_t * offset, long * total_bytes)
{
    int j = 0;
    while(*total_bytes > 0 && j < 16)
    {
        if(isHighlighted[*offset] == '1')
        {
            printf("\033[30;43m%02X\033[0m ", buffer[*offset]);
        }
        else
        {
            printf("%02X ", buffer[*offset]);
        }
        
        *offset += 1;
        *total_bytes -= 1;
        j++;
    }

    for (int i = 0; i < 16 - j; i++)
    {
        printf("   ");
    }

    printf(" ; ");

    return j;
}

void PrintASCII(unsigned char * buffer, size_t start, int bytesRead)
{
    for (size_t k = start - bytesRead; k < start; k++)
    {
        if(buffer[k] >= 32 && buffer[k] <= 126)
            printf("%c", buffer[k]);
        else
            printf(".");
    }
    
}

void DrawScreen(unsigned char * buffer, struct Editor * ed, struct HighlightState * hs, long total_bytes)
{
    for (int i = 0; i < ed->viewport && i != ed->lineCount; i++)
    {
        PrintOffset(ed->offset);
        int bytesRead = PrintHex(buffer, hs->mask, &ed->offset, &total_bytes);
        PrintASCII(buffer, ed->offset, bytesRead);

        if(i + 1 == ed->viewport)
            fflush(stdout);
        else
            printf("\r\n");
    }
}

int main()
{
    enableRawMode();

    char * filepath = "/home/joshua/dev/Hex-Editor/test.txt";
    FILE * file = fopen(filepath, "rb");

    ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);

    if(file == NULL){
        perror("Error Opening File\n");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long filesize = ftell(file);
    rewind(file);

    unsigned char * buffer = malloc(filesize);
    if(buffer == NULL)
    {
        perror("Memory Allocation Failure!\n");
        return 1;
    }

    hs.mask = malloc(filesize);
    if(hs.mask == NULL)
    {
        perror("Memory Allocation Failure!\n");
        return 1;
    }

    memset(hs.mask, '0', filesize);
    hs.mask[0] = '1';

    fread(buffer, sizeof(char), filesize, file);

    ed.offset = 0;
    ed.lineCount = ceil(filesize / 16.0);
    ed.rowoffset = 0;
    ed.columnoffset = 0;
    ed.viewport = ws.ws_row;
    hs.length = filesize;
    hs.rowIndex = 0;
    
    while(1)
    {
        FILE * ofile = fopen(filepath, "rb+");
        if(file == NULL){
            perror("Error Opening File\n");
            return 1;
        }

        ed.offset = ed.rowoffset;

        RefreshScreen();
        DrawScreen(buffer, &ed, &hs, filesize);

        ed.offset = 0;
        
        printf("Line Count: %d\n", ed.lineCount);
        int key = editorProcessKeyPress(&hs, buffer);

        switch (key)
        {
        case CTRL_KEY('s'):
        fwrite(buffer, filesize, sizeof(char), ofile);
            break;
        case UP_ARROW:
            HighlightByte(&hs, UP_ARROW);
            UpdateCursorScreenRow(&ed, &hs);
            if(ed.viewport_offset == 0 && ed.rowoffset != 0)
            {
                ed.rowoffset -= 16;
            }
            break;
        case DOWN_ARROW:
            HighlightByte(&hs, DOWN_ARROW);
            UpdateCursorScreenRow(&ed, &hs);
            if(ed.viewport_offset == (ed.viewport - 1))
            {
                ed.rowoffset += 16;
            }
            break;
        case RIGHT_ARROW:
            if(ed.columnoffset != 15)
            {
                HighlightByte(&hs, RIGHT_ARROW);
                ed.columnoffset++;
            }
            break;
        case LEFT_ARROW:
            if(ed.columnoffset != 0)
            {
                HighlightByte(&hs, LEFT_ARROW);
                ed.columnoffset--;
            }
            break;
        default:
            break;
        }

        fclose(ofile);
    }

    free(buffer);
    buffer = NULL;
    fclose(file);
}