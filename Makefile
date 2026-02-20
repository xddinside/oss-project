CC = gcc
CFLAGS = -Wall -std=c11
SRC = main.c fcfs.c sjf.c srtf.c priority.c round_robin.c output.c
BIN = rtos_sim

all: $(BIN)

$(BIN): $(SRC) scheduler.h
	$(CC) $(CFLAGS) -o $(BIN) $(SRC)

clean:
	rm -f $(BIN)

.PHONY: all clean
