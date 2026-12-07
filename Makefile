# Compile main program
build/viclone: src/main.c build/libterminal.a build/libeditor.a
	gcc src/main.c -Lbuild -lterminal -leditor -o build/viclone

build/libterminal.a: build/terminal.o
	ar rcs build/libterminal.a build/terminal.o

build/terminal.o: src/terminal.c src/terminal.h
	mkdir -p build
	gcc -c src/terminal.c -o build/terminal.o

build/libeditor.a: build/editor.o
	ar rcs build/libeditor.a build/editor.o

build/editor.o: src/editor.c src/editor.h
	mkdir -p build
	gcc -c src/editor.c -o build/editor.o

# Tests
## Run the tests
test: tests/run_tests
	tests/run_tests

## Compile tests
tests/run_tests: tests/editor.c build/libeditor.a
	gcc -o tests/run_tests tests/editor.c -lcriterion -Lbuild -leditor

# Clean
clean:
	rm -rf build
	rm tests/run_tests
