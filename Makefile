CC = gcc
CFLAGS = -Wall -Werror

all: reverse

reverse: reverse.c
	$(CC) $(CFLAGS) -o reverse reverse.c

clean:
	rm -f reverse input.txt output.txt