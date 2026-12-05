
e.exe : main.o fonctions.o
	gcc -o e.exe main.o Fonction.o

fonctions.o : Fonction.c
	gcc -c Fonction.c

main.o: main.c
	gcc -c main.c
