CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 -Iinclude
SRC_DIR = src
TEST_DIR = test
BUILD_DIR = build

# Source files for main program
SRCS = $(wildcard $(SRC_DIR)/*.c)

# Test sources
TEST_SRCS = $(wildcard $(TEST_DIR)/*.c)

# Executables
MAIN_BIN = $(BUILD_DIR)/main
TEST_BINS = $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%) $(TEST_SRCS:$(TEST_DIR)/%.c=$(BUILD_DIR)/test_%)

# Default target
all: $(BUILD_DIR) $(MAIN_BIN) $(TEST_BINS)

$(BUILD_DIR):
	mkdir $(BUILD_DIR)

# Main program
$(MAIN_BIN): $(SRCS)
	$(CC) $(CFLAGS) -o $@ $^

# Test binaries
$(BUILD_DIR)/test_%: $(TEST_DIR)/%.c
	$(CC) $(CFLAGS) -o $@ $<

# Run all tests
test: $(TEST_BINS)
	@echo "Running all tests..."
	@for test in $(TEST_BINS); do \
		echo "----------------------------------------"; \
		echo "Running $$test..."; \
		./$$test; \
		echo ""; \
	done
	@echo "All tests completed!"

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean test runCC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 -Iinclude
SRC_DIR = src
TEST_DIR = test
BUILD_DIR = build

# Source files for main program
SRCS = $(wildcard $(SRC_DIR)/*.c)

# Test sources
TEST_SRCS = $(wildcard $(TEST_DIR)/*.c)

# Executables
MAIN_BIN = $(BUILD_DIR)/main
TEST_BINS = $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%) $(TEST_SRCS:$(TEST_DIR)/%.c=$(BUILD_DIR)/test_%)

# Default target
all: $(BUILD_DIR) $(MAIN_BIN) $(TEST_BINS)

$(BUILD_DIR):
	mkdir $(BUILD_DIR)

# Main program
$(MAIN_BIN): $(SRCS)
	$(CC) $(CFLAGS) -o $@ $^

# Test binaries
$(BUILD_DIR)/test_%: $(TEST_DIR)/%.c
	$(CC) $(CFLAGS) -o $@ $<

# Run all tests
test: $(TEST_BINS)
	@echo "Running all tests..."
	@for test in $(TEST_BINS); do \
		echo "----------------------------------------"; \
		echo "Running $$test..."; \
		./$$test; \
		echo ""; \
	done
	@echo "All tests completed!"

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean test run