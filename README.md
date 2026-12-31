# Ring Buffer Library

A lightweight byte-oriented ring buffer library written entirely in C99. This
project was built to explore C library design, testing, and build automation.

## Features:
- FIFO byte storage
- Fixed capacity, caller owned storage
- N-1 fullness scheme
- Conditional index wrapping
- constant time push, pop, peek
- No dynamic memory allocation
- Assertion based unit tests

## Project Structure:
- Public library interface:	include/
- Library implementation:	src/
- Unit tests:			tests/
- Build automation:		Makefile
  - Build project:	make
  - Run test suite:	make test
  - Remove build files: make clean

## Current Limitations:
- Single-Byte read and write
- No internal synchronization for concurrent access
- Public struct implementation
- One reserved storage slot (for fullness detection)

## Future Development:
- Bulk read and write operations
- Opaque struct design
- Alternative wrapping and fullness strategies

