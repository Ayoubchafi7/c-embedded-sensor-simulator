#include <stdio.h>
#include "sensor.h"

int main(void) {
    float temps[] = {21.5f, 22.0f, 24.5f, 27.0f, 29.5f,
                     31.0f, 33.0f, 34.0f, 32.5f, 30.0f};
    int count = (int)(sizeof(temps) / sizeof(temps[0]));
    MovingAverageFilter filter;
    filter_init(&filter);

    for (int i = 0; i < count; i++) {
        float filtered = filter_update(&filter, temps[i]);
        SensorState state = sensor_state(filtered);
        printf("Reading %d: %.1f C (filtered %.1f C) -> %s%s\n",
               i + 1, temps[i], filtered, sensor_state_name(state),
               state == STATE_ALARM ? " LED ALARM" :
               state == STATE_WARNING ? " LED WARNING" : "");
    }
    printf("Average: %.1f C\n", sensor_average(temps, count));
    /* The ring buffer inside the filter keeps only the last
     * FILTER_SIZE readings, even though more readings arrived. */
    printf("Ring buffer: %d of %d readings stored "
           "(oldest %.1f C, newest %.1f C)\n",
           ring_buffer_count(&filter.buffer), FILTER_SIZE,
           ring_buffer_oldest(&filter.buffer),
           ring_buffer_newest(&filter.buffer));
    return 0;
}
