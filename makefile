CC=gcc

CFLAGS=-Wall -Werror -g

all: mandel mandelmovie

mandel: mandel.o jpegrw.o
	$(CC) $(CFLAGS) -o mandel mandel.o jpegrw.o -ljpeg -lpthread

mandelmovie: mandelmovie.o
	$(CC) $(CFLAGS) -o mandelmovie mandelmovie.o -lm

mandel.o: mandel.c jpegrw.h
	$(CC) $(CFLAGS) -c mandel.c

jpegrw.o: jpegrw.c jpegrw.h
	$(CC) $(CFLAGS) -c jpegrw.c

mandelmovie.o: mandelmovie.c
	$(CC) $(CFLAGS) -c mandelmovie.c

clean:
	rm -f *.o mandel mandelmovie mandel*.jpg mandel.mpg