CC = gcc
CFLAGS = -Wall -Wextra

programme: main.o calcul.o
	$(CC) main.o calcul.o -o programme

main.o: main.c calcul.h
	$(CC) $(CFLAGS) -c main.c

calcul.o: calcul.c calcul.h
	$(CC) $(CFLAGS) -c calcul.c

clean:
	rm -f *.o programme