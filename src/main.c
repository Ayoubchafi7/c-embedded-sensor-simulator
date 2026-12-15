#include <stdio.h>
#include "sensor.h"
int main(void) {
    float temps[] = {21.5f, 22.0f, 24.5f, 27.0f, 29.5f, 31.0f};
    int count = (int)(sizeof(temps) / sizeof(temps[0]));
    for (int i = 0; i < count; i++)
        printf("Reading %d: %.1f C%s\n", i + 1, temps[i],
               sensor_is_warning(temps[i]) ? " -> LED WARNING" : "");
    printf("Average: %.1f C\n", sensor_average(temps, count));
    return 0;
}
