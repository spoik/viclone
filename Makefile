SRCS = $(wildcard src/*.c)
OBJS = $(SRCS:.c=.o)

# Compile main program
build/viclone: $(OBJS)
	@mkdir -p $(dir $@)
	gcc $(OBJS) -o build/viclone

build/%.o: src/%.c
	@mkdir -p $(dir $@)
	gcc -c $< -o $@

# Run main program
run: build/viclone
	build/viclone

# Tests
# Run the tests
test: tests/run_tests
	tests/run_tests

# Compile tests
tests/run_tests: tests/editor.c $(OBJS)
	gcc -o tests/run_tests tests/editor.c -lcriterion -Lbuild -leditor

# Clean
clean:
	rm -rf build
	rm tests/run_tests
