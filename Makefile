# Directories
STM_SRC_DIR = Core/Src
INC_DIR = Core/Inc
UNITY_DIR = Unity/src
TEST_SRC_DIR = Tests
TEST_BUILD_DIR = build/test

STM_SRC_FILES = $(STM_SRC_DIR)/communication.c  $(STM_SRC_DIR)/fixedPoint.c $(STM_SRC_DIR)/sensorFusion.c
UNITY_FILES = $(UNITY_DIR)/unity.c
TEST_SRC_FILES = $(wildcard $(TEST_SRC_DIR)/*.c)

OBJS = $(patsubst $(STM_SRC_DIR)/%.c, $(TEST_BUILD_DIR)/%.o, $(STM_SRC_FILES))
OBJS += $(patsubst $(UNITY_DIR)/%.c, $(TEST_BUILD_DIR)/%.o, $(UNITY_FILES))
OBJS += $(patsubst $(TEST_SRC_DIR)/%.c, $(TEST_BUILD_DIR)/%.o, $(TEST_SRC_FILES))

TEST_TARGET = $(TEST_BUILD_DIR)/runTests

# Compiler and flags
CC = gcc
CFLAGS = -I$(INC_DIR)
CFLAGS += -I$(UNITY_DIR)
CFLAGS += -I$(TEST_SRC_DIR)
CFLAGS += -Wall

# Rules
all:
	@echo "The following targets are available"
	@echo "* clean - Cleans up created artifacts"
	@echo "* test - builds and runs the unit test suite"
	@echo "* client - builds the PC client"

$(TEST_TARGET): $(OBJS)
	@echo "Linking for: $@"
	@mkdir -p $(dir $@)
	$(CC) $(OBJS) -o $@

$(TEST_BUILD_DIR)/%.o: $(STM_SRC_DIR)/%.c
	@echo "Compiling $<"
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST_BUILD_DIR)/%.o: $(UNITY_DIR)/%.c
	@echo "Compiling $<"
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST_BUILD_DIR)/%.o: $(TEST_SRC_DIR)/%.c
	@echo "Compiling $<"
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

test: clean $(TEST_TARGET)
	@echo "Running tests"
	./$(TEST_TARGET)

clean:
	@echo "Running clean up"
	rm -rf $(TEST_BUILD_DIR)

.PHONY: all test clean