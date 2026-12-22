CC = gcc
CFLAGS = -Wall -Wextra -std=c11
THREAD_FLAGS = -pthread

TARGET = campuscompute

SOURCES = main.c job.c scheduling.c banker.c logger.c

HEADERS = job.h scheduling.h banker.h logger.h

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(THREAD_FLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) *.o test_job test_banker test_fcfs test_priority test_rr

.PHONY: all clean run
