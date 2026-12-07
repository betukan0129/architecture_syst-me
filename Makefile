
e.exe : main.o fonctions.o
	gcc -o e.exe main.o fonctions.o

fonctions.o : Fonctions.c
	gcc -c Fonctions.c

main.o: main.c
	gcc -c main.c
