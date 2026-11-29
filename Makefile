build/viclone: src/main.c build/libterminal.a
	gcc src/main.c -Lbuild -lterminal -o build/viclone

build/libterminal.a: build/terminal.o
	ar rcs build/libterminal.a build/terminal.o

build/terminal.o: src/terminal.c src/terminal.h
	mkdir -p build
	gcc -c src/terminal.c -o build/terminal.o

clean:
	rm -rf build
