.PHONY: all clean

CC=gcc
CFLAGS=-std=c17 -Wall -Werror -Wextra
INCDIRS=-Iinclude -Iinclude
EXECUTABLE=lab-04_intrusive-list

INCS=$(wildcard include/*.h)
SRCS=$(wildcard src/*.c)
OBJS=$(patsubst src/%.c, obj/%.o, $(SRCS))

all: $(EXECUTABLE)

obj:
	mkdir obj

obj/%.o: src/%.c $(INCS) | obj
	$(CC) -c $(CFLAGS) $(INCDIRS) $< -o $@

$(EXECUTABLE): $(OBJS)
	$(CC) $(OBJS) -o $(EXECUTABLE)

clean:
	rm -rf obj
	rm $(EXECUTABLE)