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

void UpdateScreenRow(struct Editor * editor, int key)
{
    switch (key)
    {
    case UP_ARROW:
        if(editor->screenRow != 0)
            editor->screenRow--;
        break;
    case DOWN_ARROW:
        if(editor->screenRow != editor->viewport)
            editor->screenRow++;
        break;
    default:
        break;
    }
}

void UpdateViewPortOffset(struct Editor * editor, long filesize, int key)
{
       switch (key)
    {
    case UP_ARROW:
        if(editor->screenRow == 0 && editor->viewportOffset != 0)
            editor->viewportOffset--;
        break;
    case DOWN_ARROW:
        if(editor->screenRow == editor->viewport && editor->viewportOffset != (ceil(filesize / 16.0) - editor->viewport + 1) && editor->viewport < ceil(filesize / 16.0))
            editor->viewportOffset++;
        break;
    default:
        break;
    }
}