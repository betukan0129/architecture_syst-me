#include "Fonctions.h"
#include <stdio.h>   
#include <stdlib.h> 
#include <string.h>  


int main(){
    char* path[1024];
    while(1){

        // On récupère la ligne saisit par l'user
        size_t taille = 0;
        char* ligne = NULL;
        
        char* repertoire = getcwd(path, 1024);
        printf("mini_shell %s > ", repertoire);
        getline(&ligne, &taille, stdin);
        int argc;
        char* argv[256];
        decouper(ligne, argv, &argc);
        
        // si 1 ou au moins un mots est passé dans le shell
        if(argc>0) {

            // Commande interne
            if (strcmp(argv[0], "exit") == 0)
                {
                ecrire_log(ligne, "commande interne",0);
                exit(1);
                }
            else if (strcmp(argv[0], "pwd") == 0)
                {
                executer_pwd(repertoire, argv, &argc);
            }
                
            else if (strcmp(argv[0], "echo") == 0)
            {
                executer_echo(argv,&argc);
            }
            else if (strcmp(argv[0], "cd") == 0)
            {
                executer_cd(argv);
            }
            // Commande interne
            else if (execute_commande_fils(argc, argv) != 0){
            commande_introuvable(ligne,1);
            free(ligne);
        }
        }
        // Sinon on continue 
        else{
            continue;
        }
    }
  
}
