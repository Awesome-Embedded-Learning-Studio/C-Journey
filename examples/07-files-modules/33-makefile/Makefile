stats: main.o stats.o
	gcc main.o stats.o -o stats

main.o: main.c stats.h
	gcc -std=c17 -Wall -Wextra -c main.c

stats.o: stats.c stats.h
	gcc -std=c17 -Wall -Wextra -c stats.c

clean:
	rm -f *.o stats

.PHONY: clean
