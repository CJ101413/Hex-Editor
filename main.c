#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define CTRL_KEY(k) (k & 0x1F)
#define UP_ARROW 1
#define DOWN_ARROW 2
#define LEFT_ARROW 3
#define RIGHT_ARROW 4

struct Editor{
    size_t offset;
    int viewport;
    int rowoffset;
};

struct HighlightState{
    unsigned char * mask;
    long length;
    int index;
    int rowIndex;
};

struct termios original;
struct HighlightState hs;
struct Editor ed;
struct winsize ws;

void die(char * s)
{
    perror(s);
    exit(1);
}

int CalcHRowIndex(struct HighlightState * hs)
{
    return ceil(hs->index / 16);
}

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

    //hs->rowIndex = CalcHRowIndex(hs);
}

void MoveUp(size_t * offset)
{
    *offset += 16;
}

void MoveDown(size_t * offset)
{
    *offset -= 16;
}

char editorReadKey()
{
    int nread;
    char c;
    while((nread = read(STDIN_FILENO, &c, 1)) != 1)
    {
        if(nread == -1){
            die("Read Error");
        }
    }

    return c;
}

int editorProcessKeyPress(struct HighlightState * hs, unsigned char * buffer, size_t * offset)
{
    char c = editorReadKey();
    char seq[2];

    switch (c)
    {
        case CTRL_KEY('q'):
            exit(0);
            break;
        case CTRL_KEY('s'):
            return CTRL_KEY('s');
        case 0x1B:
            if(read(STDIN_FILENO, &seq[0], 1) != 1 || read(STDIN_FILENO, &seq[1], 1) != 1){
                die("ESC read error");
            }
            else if(seq[0] == '[' && seq[1] == 'A'){
                return UP_ARROW;
            }
            else if(seq[0] == '[' && seq[1] == 'B'){
                return DOWN_ARROW;
            }
            else if(seq[0] == '[' && seq[1] == 'C'){
                return RIGHT_ARROW;
            }
            else if(seq[0] == '[' && seq[1] == 'D'){
                return LEFT_ARROW;
            }
            break;
        default:
            UpdateHIndex(hs);

            buffer[hs->index] = c;
            break;
    }

    return -1;
}


void disableRawMode(void)
{
    tcsetattr(STDIN_FILENO, TCSANOW, &original);
}

void enableRawMode(void)
{
    tcgetattr(STDIN_FILENO, &original);
    atexit(disableRawMode);

    struct termios raw = original;

    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= (CS8);
    raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);

    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 1;

    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

void RefreshScreen()
{
    printf("\033[2J\033[3J\033[H");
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
    for (size_t i = 0; i < ed->viewport; i++)
    {
        PrintOffset(ed->offset);
        int bytesRead = PrintHex(buffer, hs->mask, &ed->offset, &total_bytes);
        PrintASCII(buffer, ed->offset, bytesRead);

        if(i < (ed->viewport - 1))
            printf("\r\n");
        else
            fflush(stdout);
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
    ed.rowoffset = 0;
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


        RefreshScreen();
        DrawScreen(buffer, &ed, &hs, filesize);

        ed.offset = 0;
        
        int key = editorProcessKeyPress(&hs, buffer, &ed.offset);

        switch (key)
        {
        case CTRL_KEY('s'):
        fwrite(buffer, filesize, sizeof(char), ofile);
            break;
        case UP_ARROW:
            if(hs.rowIndex != 0 && hs.rowIndex == ed.rowoffset){
                MoveDown(&ed.offset);
                ed.rowoffset--;
                ed.viewport--;
            }
            HighlightByte(&hs, UP_ARROW);
            break;
        case DOWN_ARROW:
            if(hs.rowIndex == ed.viewport){
                MoveUp(&ed.offset);
                ed.rowoffset++;
                ed.viewport++;
            }
            HighlightByte(&hs, DOWN_ARROW);
            break;
        case RIGHT_ARROW:
            HighlightByte(&hs, RIGHT_ARROW);
            break;
        case LEFT_ARROW:
            HighlightByte(&hs, LEFT_ARROW);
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