CC = gcc # The compiler(GCC)
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -O2 -lm 

TARGET = shell # Final name of the executable

OBJS = main.o filefuncs.o parsefuncs.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

main.o: main.c functions.h
	$(CC) $(CFLAGS) -c main.c

filefuncs.o: filefuncs.c functions.h
	$(CC) $(CFLAGS) -c filefuncs.c

parsefuncs.o: parsefuncs.c functions.h
	$(CC) $(CFLAGS) -c parsefuncs.c

clean:
	rm -f $(OBJS) $(TARGET)