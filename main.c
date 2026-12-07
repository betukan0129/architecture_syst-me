#include "Fonctions.h"
#include <stdio.h>   
#include <stdlib.h> 
#include <string.h>  


int main(){
    char path[1024];

    while (1) {
        size_t taille = 0;
        char* ligne = NULL;

        char* repertoire = getcwd(path, sizeof(path));
        printf("mini_shell %s > ", repertoire);

        // Fin de saisie (Ctrl+D) : on quitte proprement
        if (getline(&ligne, &taille, stdin) == -1) {
            free(ligne);
            printf("\n");
            exit(0);
        }

        int argc;
        char* argv[256];
        decouper(ligne, argv, &argc);

        if (argc > 0) {
            if (strcmp(argv[0], "exit") == 0) {
                ecrire_log("exit", "INTERNE", 1);
                free(ligne);
                exit(1);
            }
            else if (strcmp(argv[0], "pwd") == 0) {
                executer_pwd(path, argv, &argc);
            }
            else if (strcmp(argv[0], "echo") == 0) {
                executer_echo(argv, &argc);
            }
            else if (strcmp(argv[0], "cd") == 0) {
                executer_cd(argv);
            }
            else {
                execute_commande_fils(argc, argv);
            }
        }

        free(ligne);   // un seul free, atteint à chaque tour (ligne vide comprise)
    }
}
