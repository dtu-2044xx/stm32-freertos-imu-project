# Directories
inc_dir = Core/Inc
unity_dir = Unity/src
test_dir = Tests
build_dir = build
stm_src_dir = Core/Src
client_src_dir = PC-Client

# Source files
unity_src_file = $(unity_dir)/unity.c
common_src_files = $(stm_src_dir)/communication.c $(stm_src_dir)/fixedPoint.c $(stm_src_dir)/sensorFusion.c
test_src_files = $(wildcard $(test_dir)/*.c)
client_src_files = $(client_src_dir)/serialAPI.c $(client_src_dir)/timerAPI.c

# Targets
unit_tests = $(build_dir)/runTests
pc_client = $(build_dir)/PC-Client

# Compiler and common flags
CC = gcc
CFLAGS = -Wall
CFLAGS = -I$(inc_dir) -I$(client_src_dir)

# Rules
all:
	@echo "The following targets are available"
	@echo "* clean"
	@echo "* test"
	@echo "* client"

clean:
	@echo "Cleaning up"
	rm -rf $(build_dir)

test: clean $(unit_tests)

client: clean $(pc_client)

$(unit_tests):
	@echo "Compiling the unit tests"
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I$(unity_dir) -I$(test_dir) $(unity_src_file) $(common_src_files) $(test_src_files) $(client_src_files) -o $@
	@echo "Running tests"
	./$(unit_tests)

$(pc_client):
	@echo "Compiling the PC client"
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(common_src_files) $(client_src_files) $(client_src_dir)/main.c -o $@ -lzmq

.PHONY: all test clean client