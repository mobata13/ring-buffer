#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Byte-oriented ring buffer using the N-1 scheme.
 *
 * Ownership:
 *   - Storage is allocated and owned by the caller.
 *   - Storage must remain valid while the ring buffer is in use.
 *   - The library does not allocate or free memory.
 *
 * Invariants:
 *   - data points to valid storage.
 *   - capacity >= 2.
 *   - head < capacity.
 *   - tail < capacity.
 *   - head identifies the next write position.
 *   - tail identifies the next read position.
 *   - head == tail indicates an empty buffer.
 *   - Maximum usable capacity is capacity - 1.
 *
 * General requirements:
 *   - Except for rb_init, all functions require a valid,
 *     initialized ring buffer.
 *   - The caller must not directly modify struct members
 *     after initialization.
 *   - Concurrent access is not supported without external
 *     synchronization.
 */

typedef struct {
    uint8_t *data;
    size_t head;
    size_t tail;
    size_t capacity;
} RingBuff;


/* ==================== Initialization ==================== */

/*
 * Initializes a ring buffer over caller-owned storage.
 *
 * Parameters:
 *   - rb: pointer to the ring buffer object.
 *   - storage: pointer to writable storage.
 *   - cap: number of elements in the storage array.
 *
 * Preconditions:
 *   - Non-NULL pointers must refer to valid objects.
 *   - Storage must contain at least cap writable elements.
 *   - Storage must not overlap the RingBuff object.
 *
 * Returns:
 *   - true on success.
 *   - false if rb or storage is NULL, or cap < 2.
 *
 * Postconditions:
 *   - On success, head == tail == 0.
 *   - On success, the ring buffer is empty and ready for use.
 *   - On failure, no state is modified.
 */
bool rb_init(RingBuff *rb, uint8_t *storage, size_t cap);


/* ==================== Data operations ==================== */

/*
 * Appends one byte to the ring buffer.
 *
 * Returns:
 *   - true on success.
 *   - false if the buffer is full.
 *
 * Postconditions:
 *   - On success, size increases by one.
 *   - On failure, the buffer remains unchanged.
 */
bool rb_push(RingBuff *rb, uint8_t data);


/*
 * Removes the oldest byte and writes it to out.
 *
 * Preconditions:
 *   - out points to a valid, writable uint8_t object
 *     outside the ring buffer object and its storage.
 *
 * Returns:
 *   - true on success.
 *   - false if the buffer is empty.
 *
 * Postconditions:
 *   - On success, size decreases by one.
 *   - On failure, the buffer and out remain unchanged.
 */
bool rb_pop(RingBuff *rb, uint8_t *out);


/*
 * Copies the oldest byte to out without removing it.
 *
 * Preconditions:
 *   - out points to a valid, writable uint8_t object
 *     outside the ring buffer object and its storage.
 *
 * Returns:
 *   - true on success.
 *   - false if the buffer is empty.
 *
 * Postconditions:
 *   - The buffer remains unchanged.
 *   - On failure, out remains unchanged.
 */
bool rb_peek(const RingBuff *rb, uint8_t *out);


/* ==================== State queries ==================== */

/*
 * Returns true if the buffer contains no elements.
 */
bool rb_is_empty(const RingBuff *rb);


/*
 * Returns true if the buffer cannot accept another element.
 */
bool rb_is_full(const RingBuff *rb);


/*
 * Returns the number of elements currently stored.
 */
size_t rb_size(const RingBuff *rb);


/*
 * Returns the number of additional elements that can be
 * pushed without exceeding usable capacity.
 */
size_t rb_available(const RingBuff *rb);


/*
 * Returns the maximum number of elements the buffer can hold.
 *
 * Under the N-1 scheme, this is capacity - 1.
 */
size_t rb_capacity(const RingBuff *rb);


/* ==================== State management ==================== */

/*
 * Resets the ring buffer to an empty state.
 *
 * Postconditions:
 *   - head == tail == 0.
 *   - Storage pointer and capacity remain unchanged.
 *   - Underlying storage contents are not erased.
 */
void rb_reset(RingBuff *rb);

#endif
