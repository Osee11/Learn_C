writter : ecrire.o main.o
	gcc ecrire.o main.o -o writter

ecrire.o : ecrire.c ecrire.h
	gcc -c ecrire.c -o ecrire.o

main.o : ecrire.c
	gcc -c main.c -o main.o

clean : 
	rm -f writter *.o

.PHONY: clean