# Ring Buffer Library

A lightweight byte-oriented ring buffer library written entirely in C99

## V1 Design

- Caller allocated storage
- Public struct
- uint8_t elements
- N-1 fullness scheme
- Single-byte push, pop, peek
- No dynamic memory allocation
- No concurrency support

