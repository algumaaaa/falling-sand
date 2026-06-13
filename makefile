CC = gcc
CFLAGS = -Wall -Wextra -lncurses
SOURCES = *.c

all: sand run clean

sand:
	$(CC) $(SOURCES) $(CFLAGS) -o sand

run:
	./sand

clean:
	rm sand
