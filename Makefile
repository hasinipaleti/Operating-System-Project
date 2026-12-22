CC = gcc
CFLAGS = -Wall -Wextra -std=c11
THREAD_FLAGS = -pthread

TARGET = campuscompute

SOURCES = main.c job.c scheduling.c banker.c logger.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(THREAD_FLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o test_job test_banker

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
