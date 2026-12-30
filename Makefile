main: main.c
	gcc main.c terminal.c editor.c cursor.c init.c renderer.c -Wall -Wextra -g -fsanitize=address -o main -lm

