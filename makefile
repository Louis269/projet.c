CC = gcc -std=c99
CFLAGS = -Wall -Wextra -Werror -std=c99

build:
	$(CC) $(CFLAGS) test.c -o test