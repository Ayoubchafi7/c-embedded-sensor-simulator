#include <stddef.h>
#include <assert.h>
#include <math.h>
#include "../src/ring_buffer.h"

static int close_to(float a, float b) {
    return fabsf(a - b) < 0.001f;
}

int main(void) {
    RingBuffer buffer;

    /* Empty buffer: nothing stored, average and values are 0. */
    ring_buffer_init(&buffer, 4);
    assert(ring_buffer_count(&buffer) == 0);
    assert(close_to(ring_buffer_average(&buffer), 0.0f));
    assert(close_to(ring_buffer_oldest(&buffer), 0.0f));
    assert(close_to(ring_buffer_newest(&buffer), 0.0f));

    /* Not yet full: values are kept in arrival order. */
    ring_buffer_push(&buffer, 10.0f);
    ring_buffer_push(&buffer, 20.0f);
    assert(ring_buffer_count(&buffer) == 2);
    assert(close_to(ring_buffer_average(&buffer), 15.0f));
    assert(close_to(ring_buffer_oldest(&buffer), 10.0f));
    assert(close_to(ring_buffer_newest(&buffer), 20.0f));

    /* Exactly full: average covers all four values. */
    ring_buffer_push(&buffer, 30.0f);
    ring_buffer_push(&buffer, 40.0f);
    assert(ring_buffer_count(&buffer) == 4);
    assert(close_to(ring_buffer_average(&buffer), 25.0f));
    assert(close_to(ring_buffer_oldest(&buffer), 10.0f));
    assert(close_to(ring_buffer_newest(&buffer), 40.0f));

    /* Full buffer overwrites the oldest value: 10 is replaced by 50,
     * so the stored values are 20, 30, 40, 50. */
    ring_buffer_push(&buffer, 50.0f);
    assert(ring_buffer_count(&buffer) == 4);
    assert(close_to(ring_buffer_average(&buffer), 35.0f));
    assert(close_to(ring_buffer_oldest(&buffer), 20.0f));
    assert(close_to(ring_buffer_newest(&buffer), 50.0f));

    /* Wraparound over several rounds: after pushing 60, 70, 80 and 90
     * the stored values are 60, 70, 80, 90. */
    ring_buffer_push(&buffer, 60.0f);
    ring_buffer_push(&buffer, 70.0f);
    ring_buffer_push(&buffer, 80.0f);
    ring_buffer_push(&buffer, 90.0f);
    assert(ring_buffer_count(&buffer) == 4);
    assert(close_to(ring_buffer_average(&buffer), 75.0f));
    assert(close_to(ring_buffer_oldest(&buffer), 60.0f));
    assert(close_to(ring_buffer_newest(&buffer), 90.0f));

    /* Capacity is clamped to the fixed maximum and at least 1. */
    ring_buffer_init(&buffer, 100);
    for (int i = 1; i <= 10; i++) ring_buffer_push(&buffer, (float)i);
    assert(ring_buffer_count(&buffer) == RING_BUFFER_MAX_CAPACITY);
    assert(close_to(ring_buffer_oldest(&buffer), 3.0f));
    assert(close_to(ring_buffer_newest(&buffer), 10.0f));

    ring_buffer_init(&buffer, 0);
    ring_buffer_push(&buffer, 5.0f);
    ring_buffer_push(&buffer, 7.0f);
    assert(ring_buffer_count(&buffer) == 1);
    assert(close_to(ring_buffer_average(&buffer), 7.0f));

    /* NULL is handled safely. */
    ring_buffer_init(NULL, 4);
    ring_buffer_push(NULL, 1.0f);
    assert(ring_buffer_count(NULL) == 0);
    assert(close_to(ring_buffer_average(NULL), 0.0f));
    assert(close_to(ring_buffer_oldest(NULL), 0.0f));
    assert(close_to(ring_buffer_newest(NULL), 0.0f));

    return 0;
}
