<<<<<<< HEAD
CC = gcc
CFLAGS = -Wall -Wextra -O2 -Iinclude

all: analytical_db.exe

analytical_db.exe: src/main.c src/storage/bitset.c
	$(CC) $(CFLAGS) $^ -o $@

clean:
=======
CC = gcc
CFLAGS = -Wall -Wextra -O2 -Iinclude

all: analytical_db.exe

analytical_db.exe: src/main.c src/storage/bitset.c
	$(CC) $(CFLAGS) $^ -o $@

clean:
>>>>>>> a33ae3c3d8c297818dc8689a5c635f50222edec1
	rm -f analytical_db.exe