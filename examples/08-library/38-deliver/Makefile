CC = gcc
CFLAGS = -std=c17 -Wall -Wextra

all: liblist.a

liblist.a: list.o
	ar rcs liblist.a list.o

example: example.o liblist.a
	$(CC) $(CFLAGS) example.o liblist.a -o example

test_list: test_list.o liblist.a
	$(CC) $(CFLAGS) test_list.o liblist.a -o test_list

test: test_list
	./test_list

list.o: list.c list.h
	$(CC) $(CFLAGS) -c list.c

example.o: example.c list.h
	$(CC) $(CFLAGS) -c example.c

test_list.o: test_list.c list.h
	$(CC) $(CFLAGS) -c test_list.c

.PHONY: all test clean

clean:
	rm -f list.o example.o test_list.o liblist.a example test_list
