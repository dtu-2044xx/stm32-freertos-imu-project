# Directories
SRC_DIR = Core/Src
INC_DIR = Core/Inc
UNITY_DIR = Unity/src
TEST_DIR = Tests
BUILD_DIR = build/test

SRC_FILES = $(SRC_DIR)/communication.c  $(SRC_DIR)/fixedPoint.c $(SRC_DIR)/sensorFusion.c
UNITY_FILES = $(UNITY_DIR)/unity.c
TEST_FILES = $(wildcard $(TEST_DIR)/*.c)

SOURCES = $(SRC_FILES) $(UNITY_FILES) $(TEST_FILES)

OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRC_FILES))
OBJS += $(patsubst $(UNITY_DIR)/%.c, $(BUILD_DIR)/%.o, $(UNITY_FILES))
OBJS += $(patsubst $(TEST_DIR)/%.c, $(BUILD_DIR)/%.o, $(TEST_FILES))

TARGET = $(BUILD_DIR)/runTests

# Compiler and flags
CC = gcc
CFLAGS = -I$(INC_DIR)
CFLAGS += -I$(UNITY_DIR)
CFLAGS += -I$(TEST_DIR)
CFLAGS += -Wall

# Rules
all: $(TARGET)

$(TARGET): $(OBJS)
	@echo "Linking for: $@"
	@mkdir -p $(dir $@)
	$(CC) $(OBJS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@echo "Compiling $<"
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(UNITY_DIR)/%.c
	@echo "Compiling $<"
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(TEST_DIR)/%.c
	@echo "Compiling $<"
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

test: clean all
	@echo "Running tests"
	./$(TARGET)

clean:
	@echo "Running clean up"
	rm -rf $(BUILD_DIR)

.PHONY: all test clean