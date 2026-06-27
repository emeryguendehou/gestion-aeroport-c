all : PROJET EXECUTION

avion.o : avion.c avion.h
	gcc -c avion.c -Wall

main.o : main.c avion.h
	gcc -c main.c -Wall

PROJET : main.o avion.o
	gcc -o PROJET main.o avion.o

EXECUTION :
	./PROJET
