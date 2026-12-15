CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
all: sensor
sensor: src/main.c src/sensor.c src/sensor.h
	$(CC) $(CFLAGS) src/main.c src/sensor.c -o sensor
test: tests/test_sensor.c src/sensor.c src/sensor.h
	$(CC) $(CFLAGS) tests/test_sensor.c src/sensor.c -lm -o test_sensor && ./test_sensor
clean:
	rm -f sensor test_sensor
