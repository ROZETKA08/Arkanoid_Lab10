CC      = gcc
CFLAGS  = -Wall -Wextra -Isrc
LDLIBS  = -lm
HEADERS = $(wildcard src/*.h)
OBJS    = src/main.o src/menu.o src/bricks.o src/ball.o src/input.o src/game.o src/levels.o src/render.o

arkanoid: $(OBJS)
	$(CC) -o arkanoid $(OBJS) $(LDLIBS)

src/%.o: src/%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

run: arkanoid
	./arkanoid

clean:
	rm -f src/*.o arkanoid test_run

.PHONY: run clean test