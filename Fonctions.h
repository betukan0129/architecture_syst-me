
#include <stdio.h>     
#include <stdlib.h>    
#include <string.h>   
#include <unistd.h>    
#include <sys/wait.h>  
#include <sys/types.h>
#include <errno.h>    
#include <time.h>     


void decouper(char* ligne, char** argv, int* nb_mots); 

void executer_exit(char* argv);
void ecrire_log(char* argv, char* type, int code_retour);
void executer_pwd(char* path, char** argv, int* argc);
void commande_introuvable(char* ligne, int code_retour);
void executer_echo(char** argv, int* argc);
int execute_commande_fils(int argc, char** argv);
void executer_cd(char** argv);
