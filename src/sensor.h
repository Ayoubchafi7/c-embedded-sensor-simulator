#ifndef SENSOR_H
#define SENSOR_H

#include "ring_buffer.h"

#define HIGH_TEMP_C 28.0f
#define FILTER_SIZE 5

typedef enum {
    STATE_NORMAL,
    STATE_WARNING,
    STATE_ALARM
} SensorState;

/* Moving-average filter for noisy sensor values. The last readings
 * are kept in a ring buffer, so the filter uses a fixed amount of
 * memory no matter how many readings arrive. */
typedef struct {
    RingBuffer buffer;
} MovingAverageFilter;

float sensor_average(const float *values, int count);
int sensor_is_warning(float temperature_c);
void filter_init(MovingAverageFilter *filter);
float filter_update(MovingAverageFilter *filter, float value);
SensorState sensor_state(float temperature_c);
const char *sensor_state_name(SensorState state);

#endif
