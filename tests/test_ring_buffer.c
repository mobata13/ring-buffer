#include "ring_buffer.h"
#include <assert.h>
#include <stdio.h>

static void test_init(void){
	//Arrange:
	RingBuff rb;
	uint8_t storage[8];

	//Act:
	bool result = rb_init(&rb, storage, 8);

	//Assert:
	assert(result == true);
	assert(rb.head == 0);
	assert(rb.tail == 0);
	assert(rb.capacity == 8);
	assert(rb.data == storage);
}

static void test_push(void){
	//Arrange:
	RingBuff rb;
	uint8_t storage[8];
	assert(rb_init(&rb, storage, 8) == true);

	//Act:
	uint8_t data = 1;
	bool result = rb_push(&rb, data);

	//Assert:
	assert(result);
	assert(rb.head == 1);
	assert(rb.tail == 0);
	assert(rb.data[0] == 1);
}

static void test_pop(void){
	//Arrange:
	RingBuff rb;
	uint8_t storage[8];
	assert(rb_init(&rb, storage, 8));
	assert(rb_push(&rb, 1));

	//Act:
	uint8_t out;
	assert(rb_pop(&rb, &out));

	//Assert:
	assert(rb.head == 1);
	assert(rb.tail == 1);
	assert(out == 1);
}

static void test_peek(void){
	//Arrange:
	RingBuff rb;
	uint8_t storage[8];
	rb_init(&rb, storage, 8);
	rb_push(&rb, 1);
	
	//Act
	uint8_t out;
	assert(rb_peek(&rb, &out));

	//assert:
	assert(out == 1);
	assert(rb.head == 1);
	assert(rb.tail == 0);
}

static void test_is_empty(void) {
	//Arrange:
	RingBuff rb;
	uint8_t storage[8];
	rb_init(&rb, storage, 8);

	//Act:
	assert(rb_is_empty(&rb));

	//Assert:
	//no state change in implementation
}

static void test_is_full(void)  {
	//Arrange:
	RingBuff rb;
	uint8_t storage[8];
	rb_init(&rb, storage, 8);
	for(int i = 0; i<7; i++) {
		rb_push(&rb, 1);
	}

	//Act:
	assert(rb_is_full(&rb));

	//Assert:
	//no state change in im   plementation
}

static void test_size(void) {
	//Arrange:
	RingBuff rb;
	uint8_t storage[5];
	rb_init(&rb, storage, 5);
	for(int i=0; i<4; i++) {
		rb_push(&rb, 1);
	}
	uint8_t out;
	for(int i=0; i<2; i++) {
		rb_pop(&rb, &out);
	}

	//Act:
	assert(rb_size(&rb)==2);

	//Assert:
	//doesn't change state
}

static void test_available(void) {
	//Arrange:
	RingBuff rb;
	uint8_t storage[5];
	rb_init(&rb, storage, 5);
	for(int i=0; i<4; i++) {
		rb_push(&rb, 1);
	}
	uint8_t out;
	for(int i=0; i<2; i++) {
		rb_pop(&rb, &out);
	}

	//Act:
	assert(rb_available(&rb)==2);

	//Assert:
	//doesn't change state 
}

static void test_reset(void) {
	//Arrange:
	RingBuff rb;
	uint8_t storage[5];
	rb_init(&rb, storage, 5);
	for(int i=0; i<4; i++) {
		rb_push(&rb, 1);
	}
	uint8_t out;
	for(int i=0; i<2; i++) {
		rb_pop(&rb, &out);
	}

	//Act:
	rb_reset(&rb);

	//Assert:
	assert(rb.head == 0);
	assert(rb.tail == 0);
}

//================MAIN=============

int main(void) {
	test_init();
	test_push();
	test_pop();
	test_peek();
	test_is_empty();
	test_is_full();
	test_size();
	test_available();
	test_reset();

	printf("All tests passed.\n");
	return 0;
}

