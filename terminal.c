#include "terminal.h"


struct termios original;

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

void disableRawMode(void)
{
    tcsetattr(STDIN_FILENO, TCSANOW, &original);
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

int editorProcessKeyPress(struct HighlightState * hs, unsigned char * buffer)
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
            // UpdateHIndex(hs);

            // buffer[hs->index] = c;
            break;
    }

    return -1;
}

void RefreshScreen()
{
    printf("\033[2J\033[3J\033[H");
}

void die(char * s)
{
    perror(s);
    exit(1);
}