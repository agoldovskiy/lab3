CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
TARGET = lab4.exe

OBJECTS = main.o deque.o sorting.o files.o benchmark.o

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)

main.o: main.c files.h sorting.h benchmark.h deque.h
deque.o: deque.c deque.h
sorting.o: sorting.c sorting.h deque.h
files.o: files.c files.h deque.h
benchmark.o: benchmark.c benchmark.h files.h sorting.h deque.h

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

data: $(TARGET)
	./$(TARGET) --generate

bench: $(TARGET)
	./$(TARGET) --test times.csv

clean:
	powershell -NoProfile -Command "Remove-Item -LiteralPath 'main.o','deque.o','sorting.o','files.o','benchmark.o','lab4.exe' -Force -ErrorAction SilentlyContinue; exit 0"

.PHONY: all data bench clean
