CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Wpedantic -g
CPPFLAGS = -Iinclude

.PHONY: all test clean

all: test_ring_buffer

test_ring_buffer: ring_buffer.o test_ring_buffer.o
	$(CC) $^ -o $@

ring_buffer.o: src/ring_buffer.c include/ring_buffer.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

test_ring_buffer.o: tests/test_ring_buffer.c include/ring_buffer.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

test: test_ring_buffer
	./test_ring_buffer

clean:
	rm -f ring_buffer.o test_ring_buffer.o test_ring_buffer
