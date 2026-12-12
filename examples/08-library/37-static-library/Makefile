CC = gcc
CFLAGS = -std=c17 -Wall -Wextra

all: liblist.a

liblist.a: list.o
	ar rcs liblist.a list.o

use_list: use_list.o liblist.a
	$(CC) $(CFLAGS) use_list.o liblist.a -o use_list

list.o: list.c list.h
	$(CC) $(CFLAGS) -c list.c

use_list.o: use_list.c list.h
	$(CC) $(CFLAGS) -c use_list.c

.PHONY: all clean

clean:
	rm -f list.o use_list.o liblist.a use_list test_list
