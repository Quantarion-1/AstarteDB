CC = gcc
CFLAGS = -Wall -Wextra -O2 -Iinclude

all: analytical_db.exe

analytical_db.exe: src/main.c src/storage/bitset.c
	$(CC) $(CFLAGS) $^ -o $@

clean:
	rm -f analytical_db.exe