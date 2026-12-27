main: main.c
	gcc main.c terminal.c editor.c cursor.c -Wall -Wextra -o main -lm
