exe:comment.o inclusion.o macro.o main.o
	gcc comment.o inclusion.o macro.o main.o -o exe
inclusion.o:inclusion.c header.h
	gcc -c inclusion.c
macro.o:macro.c header.h
	gcc -c macro.c
comment.o:comment.c header.h
	gcc -c comment.c
main.o:main.c header.h
	gcc -c main.c
clear:
	@echo "cleaning up..."
	rm -vr *.o 

