viclone: main.c libterminal.a
	gcc main.c -L. -lterminal -o viclone

libterminal.a: terminal.o
	ar rcs libterminal.a terminal.o

terminal.o: terminal.c terminal.h
	gcc -c terminal.c -o terminal.o

clean:
	rm viclone *.o *.a
