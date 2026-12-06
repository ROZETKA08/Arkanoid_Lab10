CC      = gcc
CFLAGS  = -Wall -Wextra -Isrc
HEADERS = $(wildcard src/*.h)
OBJS    = src/main.o src/menu.o src/bricks.o src/ball.o
LDLIBS = -lm

arkanoid: $(OBJS)
	$(CC) -o arkanoid $(OBJS) $(LDLIBS)

src/%.o: src/%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

run: arkanoid
	./arkanoid

clean:
	rm -f src/*.o arkanoid

.PHONY: run clean