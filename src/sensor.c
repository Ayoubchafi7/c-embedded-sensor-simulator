#include "sensor.h"
#include <stddef.h>

float sensor_average(const float *values, int count) {
    if (values == NULL || count <= 0) return 0.0f;
    float sum = 0.0f;
    for (int i = 0; i < count; i++) sum += values[i];
    return sum / (float)count;
}

int sensor_is_warning(float temperature_c) { return temperature_c > HIGH_TEMP_C; }

void filter_init(MovingAverageFilter *filter) {
    if (filter == NULL) return;
    ring_buffer_init(&filter->buffer, FILTER_SIZE);
}

float filter_update(MovingAverageFilter *filter, float value) {
    if (filter == NULL) return value;
    /* The ring buffer keeps only the last FILTER_SIZE readings and
     * overwrites the oldest one, so the average always describes
     * the recent readings instead of the whole history. */
    ring_buffer_push(&filter->buffer, value);
    return ring_buffer_average(&filter->buffer);
}

SensorState sensor_state(float temperature_c) {
    if (temperature_c > 32.0f) return STATE_ALARM;
    if (temperature_c > HIGH_TEMP_C) return STATE_WARNING;
    return STATE_NORMAL;
}

const char *sensor_state_name(SensorState state) {
    switch (state) {
        case STATE_ALARM: return "ALARM";
        case STATE_WARNING: return "WARNING";
        default: return "NORMAL";
    }
}
