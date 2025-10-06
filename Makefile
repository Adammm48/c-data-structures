CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -g -fsanitize=address

.PHONY: all clean test

all: sort rpn algorithm

sort: sort.c sort.h
	$(CC) $(CFLAGS) -o sort sort.c

rpn: rpn.c rpn.h
	$(CC) $(CFLAGS) -o rpn rpn.c -lm

algorithm: algorithm.c algorithm.h
	$(CC) $(CFLAGS) -o algorithm algorithm.c

test: all
	valgrind --leak-check=full --error-exitcode=1 ./sort
	valgrind --leak-check=full --error-exitcode=1 ./rpn
	valgrind --leak-check=full --error-exitcode=1 ./algorithm

clean:
	rm -f sort rpn algorithm *.o
