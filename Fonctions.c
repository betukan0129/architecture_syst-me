#include "Fonctions.h"
#include <stdio.h>
#include <stdlib.h>   
#include <string.h>    
#include <unistd.h>   
#include <sys/wait.h>  
#include <sys/types.h> 
#include <errno.h>    
#include <time.h>      

void decouper(char* ligne, char** argv, int* nb_mots) {
    *nb_mots = 0;
    char* mot = strtok(ligne, " \n");

    while (mot != NULL) {
        argv[*nb_mots] = mot;          
        (*nb_mots)++;
        mot = strtok(NULL, " \n");
    }
    argv[(*nb_mots)] = NULL;  
    
}
void ecrire_log(char* argv, char* type, int code_retour){
    static char repertoire_log[1024] = "";
    static int initialise = 0;

    if(!initialise){
        getcwd(repertoire_log, sizeof(repertoire_log));
        initialise = 1;
    }

    time_t t = time(NULL);
    struct tm* currTime = localtime(&t);
    char date[30];
    strftime(date, sizeof(date), "%a-%d-%b-%Y -- %H:%M:%S", currTime);

    char chemin_log[1100];
    snprintf(chemin_log, sizeof(chemin_log), "%s/log.txt", repertoire_log);

    FILE* fp = fopen(chemin_log, "a");
    if(fp == NULL){
        perror("fopen log.txt");
        return;
    }
    fprintf(fp, "%s - %s - %s - %d\n", date, argv, type, code_retour);
    fclose(fp);
}

void executer_pwd(char* path, char** argv, int* argc){
    if (*argc > 1) {
        printf("pwd: option(s) ignorée(s)\n");
        ecrire_log(argv[0], "Commande interne", 0);
    }
    
    if (getcwd(path, 1024) != NULL) {
        printf("%s\n", path);
        ecrire_log(argv[0], "Commande interne", 1);
    } else {
        perror("pwd");
        ecrire_log(argv[0], "Commande interne", 0);
    }
}   
void executer_cd(char** argv){
    if (argv[1] == NULL)
    {
        
        ecrire_log("cd", "commmande interne", 0);
        chdir(getenv("HOMEPATH"));
    }
    else{
        if (chdir(argv[1]) == -1)
        {
            printf("No such a file or directory : %s \n", argv[1]);
            ecrire_log(argv[0], "commmande interne", -1);
        }
        else 
        {
            ecrire_log(argv[0], "commmande interne", 0);
        }
        
        
        
    }
    
    
} 
    


void commande_introuvable(char* ligne,int code_retour){
    printf("Commande introuvable : %s \n", ligne);

}

void executer_echo(char** argv, int* argc){
    for(int i = 1 ; i < *argc ; i++){
        printf("%s ", argv[i]);
    }
    printf("\n");
    ecrire_log(argv[0], "Commande interne", 0);
}



//Partie pour exécuter la commande dans le fils

int execute_commande_fils(int argc, char** argv){
   /*
      Creer un fils
      Le fils exécute la commande
      Le père attends le fils
   */
   
    pid_t mon_pid = fork();

    if (mon_pid < 0) {
        perror("Erreur lors de la création du fils");
        ecrire_log(argv[0], "EXTERNE", -1);
        return 1;
    }

    if (mon_pid == 0) {
        //printf("Je suis le fils \n");
       
        //execvp(argv[0], argv);
         if (execvp(argv[0], argv) == -1){
           //s'il y a une erreur, cette ligne s'affiche. sinon, elle sera ignorée
           ecrire_log(argv[0],"Commande introuvable", -1);
           return 1;
           exit(1);
         }
    }

   else{
      int statut;
       waitpid(mon_pid, &statut, 0);
       ecrire_log(argv[0], "Commmande externe", 0);
   }
   
    return 0;
}
