#include <stdio.h>
#include "sensor.h"

int main(void) {
    float temps[] = {21.5f, 22.0f, 24.5f, 27.0f, 29.5f, 31.0f, 33.0f};
    int count = (int)(sizeof(temps) / sizeof(temps[0]));
    MovingAverageFilter filter;
    filter_init(&filter);

    for (int i = 0; i < count; i++) {
        float filtered = filter_update(&filter, temps[i]);
        SensorState state = sensor_state(filtered);
        printf("Reading %d: %.1f C (filtered %.1f C) -> %s%s\n",
               i + 1, temps[i], filtered, sensor_state_name(state),
               state != STATE_NORMAL ? " LED WARNING" : "");
    }
    printf("Average: %.1f C\n", sensor_average(temps, count));
    return 0;
}
