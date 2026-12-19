CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
all: sensor
sensor: src/main.c src/sensor.c src/sensor.h src/ring_buffer.c src/ring_buffer.h
	$(CC) $(CFLAGS) src/main.c src/sensor.c src/ring_buffer.c -o sensor
test: tests/test_sensor.c tests/test_ring_buffer.c src/sensor.c src/sensor.h src/ring_buffer.c src/ring_buffer.h
	$(CC) $(CFLAGS) tests/test_sensor.c src/sensor.c src/ring_buffer.c -lm -o test_sensor && ./test_sensor
	$(CC) $(CFLAGS) tests/test_ring_buffer.c src/ring_buffer.c -lm -o test_ring_buffer && ./test_ring_buffer
clean:
	rm -f sensor test_sensor test_ring_buffer
