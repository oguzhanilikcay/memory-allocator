CC = gcc
CFLAGS = -Wall -Wextra -g

SRC_DIR = src
TEST_DIR = tests

SRC = $(SRC_DIR)/memory_allocator.c
HDR = $(SRC_DIR)/memory_allocator.h
TEST_SRC = $(TEST_DIR)/test_allocator.c

TARGET = test_allocator

all: $(TARGET)

$(TARGET): $(SRC) $(TEST_SRC) $(HDR)
	$(CC) $(CFLAGS) $(SRC) $(TEST_SRC) -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

debug: $(SRC) $(TEST_SRC) $(HDR)
	$(CC) $(CFLAGS) -fsanitize=address $(SRC) $(TEST_SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all test debug clean
