CC      = gcc
CFLAGS  = -Wall -Wextra -Isrc // включение предупреждений и поиск заголовков файлов в папке src
LDLIBS  = -lm // подключение математического модуля
HEADERS = $(wildcard src/*.h) // самостояиельный поиск файлов по маске - новые заголовки без правок
OBJS    = src/main.o src/menu.o src/bricks.o src/ball.o src/input.o src/game.o src/levels.o src/render.o

arkanoid: $(OBJS)
	$(CC) -o arkanoid $(OBJS) $(LDLIBS)

src/%.o: src/%.c $(HEADERS) // преобразование файлов .c в .o
	$(CC) $(CFLAGS) -c $< -o $@

run: arkanoid
	./arkanoid

clean:
	rm -f src/*.o arkanoid

.PHONY: run clean //говорим, что run и clean не являются файлами, а командами