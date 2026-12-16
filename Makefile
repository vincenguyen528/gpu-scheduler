CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pthread -O2

all: scheduler lottery

scheduler: src/scheduler.c
	$(CC) $(CFLAGS) src/scheduler.c -o scheduler

lottery: src/lottery.c
	$(CC) $(CFLAGS) src/lottery.c -o lottery

clean:
	rm -f scheduler lottery

.PHONY: all clean