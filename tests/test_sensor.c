#include <stddef.h>
#include <assert.h>
#include <math.h>
#include "../src/sensor.h"
int main(void) {
    float v[] = {20.0f, 30.0f};
    assert(fabsf(sensor_average(v, 2) - 25.0f) < 0.001f);
    assert(sensor_is_warning(29.0f) == 1);
    assert(sensor_is_warning(25.0f) == 0);
    assert(sensor_average(NULL, 3) == 0.0f);
    MovingAverageFilter f; filter_init(&f);
    assert(fabsf(filter_update(&f, 10.0f) - 10.0f) < 0.001f);
    assert(fabsf(filter_update(&f, 20.0f) - 15.0f) < 0.001f);
    assert(sensor_state(25.0f) == STATE_NORMAL);
    assert(sensor_state(30.0f) == STATE_WARNING);
    assert(sensor_state(35.0f) == STATE_ALARM);
    return 0;
}
