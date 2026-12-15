#ifndef SENSOR_H
#define SENSOR_H
#define HIGH_TEMP_C 28.0f
float sensor_average(const float *values, int count);
int sensor_is_warning(float temperature_c);
#endif
