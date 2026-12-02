CC      = gcc
CFLAGS  = -Wall -Wextra -Isrc
HEADERS = $(wildcard src/*.h)
OBJS    = src/main.o src/menu.o

arkanoid: $(OBJS)
	$(CC) -o arkanoid $(OBJS)

src/%.o: src/%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

run: arkanoid
	./arkanoid

clean:
	rm -f src/*.o arkanoid

.PHONY: run clean