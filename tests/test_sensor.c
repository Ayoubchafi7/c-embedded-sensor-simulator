#include <assert.h>
#include <math.h>
#include "../src/sensor.h"
int main(void) {
    float v[] = {20.0f, 30.0f};
    assert(fabsf(sensor_average(v, 2) - 25.0f) < 0.001f);
    assert(sensor_is_warning(29.0f) == 1);
    assert(sensor_is_warning(25.0f) == 0);
    return 0;
}
