CC := gcc
CFLAGS := -std=c17 -Wall -Wextra

all: use_list

liblist.a: list.o
	ar rcs $@ $^

list.o: list.c list.h
	$(CC) $(CFLAGS) -c list.c -o $@

use_list: use_list.c liblist.a
	$(CC) $(CFLAGS) use_list.c -o $@ -L. -llist

clean:
	rm -f list.o liblist.a use_list

.PHONY: all clean
