#include "ring_buffer.h"
#include <stddef.h>

void ring_buffer_init(RingBuffer *buffer, int capacity) {
    if (buffer == NULL) return;
    if (capacity < 1) capacity = 1;
    if (capacity > RING_BUFFER_MAX_CAPACITY) {
        capacity = RING_BUFFER_MAX_CAPACITY;
    }
    buffer->capacity = capacity;
    buffer->next = 0;
    buffer->count = 0;
    for (int i = 0; i < RING_BUFFER_MAX_CAPACITY; i++) {
        buffer->values[i] = 0.0f;
    }
}

void ring_buffer_push(RingBuffer *buffer, float value) {
    if (buffer == NULL || buffer->capacity <= 0) return;
    buffer->values[buffer->next] = value;
    /* The modulo makes the index wrap around to 0 at the end,
     * so the oldest value is overwritten once the buffer is full. */
    buffer->next = (buffer->next + 1) % buffer->capacity;
    if (buffer->count < buffer->capacity) buffer->count++;
}

int ring_buffer_count(const RingBuffer *buffer) {
    if (buffer == NULL) return 0;
    return buffer->count;
}

float ring_buffer_average(const RingBuffer *buffer) {
    if (buffer == NULL || buffer->count <= 0) return 0.0f;
    float sum = 0.0f;
    /* Only the first count slots hold real values before the buffer
     * is full; afterwards every slot up to capacity does. The order
     * does not matter for a sum, so a simple loop is enough. */
    for (int i = 0; i < buffer->count; i++) sum += buffer->values[i];
    return sum / (float)buffer->count;
}

float ring_buffer_oldest(const RingBuffer *buffer) {
    if (buffer == NULL || buffer->count <= 0) return 0.0f;
    if (buffer->count < buffer->capacity) return buffer->values[0];
    /* When full, the next write position holds the oldest value,
     * because that is the one that will be overwritten next. */
    return buffer->values[buffer->next];
}

float ring_buffer_newest(const RingBuffer *buffer) {
    if (buffer == NULL || buffer->count <= 0) return 0.0f;
    int last = buffer->next - 1;
    if (last < 0) last += buffer->capacity;
    return buffer->values[last];
}
