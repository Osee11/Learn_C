CC = gcc
flag = -Wall -Wextra -g
val = valgrind
thread = -lpthread

main: main.c 
	$(val) $(CC) $(flag) main.c -o main $(thread)

exec:
	./main

clean:
	rm -f main

.PHONY: clean