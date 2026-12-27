#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <math.h>

#define CTRL_KEY(k) (k & 0x1F)
#define UP_ARROW 1
#define DOWN_ARROW 2
#define LEFT_ARROW 3
#define RIGHT_ARROW 4

void enableRawMode(void);

void disableRawMode(void);

char editorReadKey();

int editorProcessKeyPress();

void RefreshScreen();

void die(char * s);