#include "sensor.h"
float sensor_average(const float *values, int count) {
    if (count <= 0) return 0.0f;
    float sum = 0.0f;
    for (int i = 0; i < count; i++) sum += values[i];
    return sum / (float)count;
}
int sensor_is_warning(float temperature_c) { return temperature_c > HIGH_TEMP_C; }
