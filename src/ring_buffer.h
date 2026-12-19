#ifndef RING_BUFFER_H
#define RING_BUFFER_H

/* Maximum number of values a ring buffer can hold. The storage is a
 * fixed-size array, so no dynamic memory is needed. That matters on a
 * microcontroller, where memory is small and malloc is often avoided. */
#define RING_BUFFER_MAX_CAPACITY 8

/* Ring buffer for the most recent sensor readings.
 *
 * Think of a fixed number of chairs in a circle. Each new reading sits
 * on the next chair. When every chair is taken, the new reading takes
 * the chair of the oldest reading. The buffer therefore always keeps
 * only the last few values and never grows. */
typedef struct {
    float values[RING_BUFFER_MAX_CAPACITY];
    int capacity; /* how many values this buffer keeps (1 to 8) */
    int next;     /* index where the next value will be written */
    int count;    /* how many values are stored right now */
} RingBuffer;

/* Initialise an empty ring buffer. A capacity below 1 becomes 1 and a
 * capacity above RING_BUFFER_MAX_CAPACITY becomes the maximum. */
void ring_buffer_init(RingBuffer *buffer, int capacity);

/* Add a value. If the buffer is full, the oldest value is overwritten. */
void ring_buffer_push(RingBuffer *buffer, float value);

/* Number of values currently stored (0 when empty). */
int ring_buffer_count(const RingBuffer *buffer);

/* Average of the stored values, or 0.0 when the buffer is empty. */
float ring_buffer_average(const RingBuffer *buffer);

/* Oldest and newest stored value, or 0.0 when the buffer is empty. */
float ring_buffer_oldest(const RingBuffer *buffer);
float ring_buffer_newest(const RingBuffer *buffer);

#endif
