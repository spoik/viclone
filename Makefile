CFLAGS = -Wall -Wextra -Werror -fsanitize=address -g -Isrc
SRCS = $(shell find src -name '*.c')
OBJS = $(patsubst src/%.c, build/%.o, $(SRCS))

TEST_SRCS = $(wildcard tests/*.c tests/*/*.c tests/*/*/*.c)
TEST_OBJS = $(filter-out src/main.c build/main.o, $(OBJS))

.DEFAULT_GOAL := build

bear: clean
	bear -- make build tests/run_tests

# Compile main program
build: $(OBJS)
	@mkdir -p $(dir $@)
	gcc $(CFLAGS) $(OBJS) -o build/viclone

build/%.o: src/%.c
	@mkdir -p $(dir $@)
	gcc $(CFLAGS) -c $< -o $@

# Run main program
run: build/viclone
	build/viclone

# Tests
# Run the tests
test: tests/run_tests
	tests/run_tests

# Compile tests
tests/run_tests: CFLAGS += -Itests
tests/run_tests: $(TEST_OBJS) $(TEST_SRCS)
	gcc $(CFLAGS) $(TEST_OBJS) $(TEST_SRCS) -lcriterion -o tests/run_tests

# Clean
clean:
	rm -rf build
	rm -f tests/run_tests
