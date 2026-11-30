CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -O2 -Iinclude

test: tests/test_kv.c src/kv.c include/tinykv.h
	$(CC) $(CFLAGS) -o test_kv tests/test_kv.c src/kv.c
	./test_kv

clean:
	rm -f test_kv

.PHONY: test clean
