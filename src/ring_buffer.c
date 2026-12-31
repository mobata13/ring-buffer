#include "ring_buffer.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <assert.h>

static size_t next(size_t idx, const size_t cap) {
	idx++;

	if (idx == cap) {
		idx = 0;
	}
	
	return idx;
}

bool rb_init(RingBuff *rb, uint8_t *storage, size_t cap){
	//check for null pointers and cap>=2
	if (!rb || !storage || cap < 2) {
		return false;
	}
	
	rb->head = 0;
	rb->tail = 0;
	rb->capacity = cap;
	rb->data = storage;
	
	return true;
}

bool rb_push(RingBuff *rb, uint8_t data){
	//check null, check capacity 
	assert(rb != NULL);
	assert(rb->data != NULL);
	assert(rb->capacity >= 2);

	//cache head and next head locally
	size_t head = rb->head;
	size_t next_head = next(head, rb->capacity);

	//N-1 fullness check
	if (next_head == rb->tail) {
		return false;
	}
	
	//update
	rb->data[head] = data;
	rb->head = next_head;

	return true;
}

bool rb_pop(RingBuff *rb, uint8_t *out){
	//check null, check capacity
	assert(rb != NULL);
	assert(out != NULL);
	assert(rb->data != NULL);
	assert(rb->capacity >= 2);

	//cache tail and next tail locally
	size_t tail = rb->tail;
	size_t next_tail = next(tail, rb->capacity);

	//check not empty
	if (tail == rb->head) {
		return false;
	}

	// update
	*out = rb->data[tail];
	rb->tail = next_tail;

	return true;
}


bool rb_peek(const RingBuff *rb, uint8_t *out){
	//check null, check capacity
	assert(rb != NULL);
	assert(out != NULL);
	assert(rb->data != NULL);
	assert(rb->capacity >= 2);

	//check not empty
	if (rb->tail == rb->head) {
		return false;
	}

	// update
	*out = rb->data[rb->tail];

	return true;
}

bool rb_is_empty(const RingBuff *rb) {
	assert(rb != NULL);
	
	return (rb->head == rb->tail);
}

bool rb_is_full(const RingBuff *rb) {
	assert(rb != NULL);

	return next(rb->head, rb->capacity) == rb->tail;
}

size_t rb_size(const RingBuff *rb) {
	assert(rb != NULL);

	if(rb->head < rb->tail) {
		return(rb->capacity - rb->tail + rb->head);
	}

	return (rb->head - rb->tail);
}

size_t rb_available(const RingBuff *rb) {
	assert(rb != NULL);

	return rb->capacity - 1 - rb_size(rb);
}

void rb_reset(RingBuff *rb) {
	assert(rb != NULL);

	rb->head = 0;
	rb->tail = 0;
}
