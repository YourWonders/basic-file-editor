#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char err_msg[27] = "no such file or directory!";



char readFunction(char *rargv[]){
    
    char *read_directory = rargv[2];
    char *buffer = malloc(1024 * sizeof(char));

    FILE *pRfile = fopen(read_directory,"r");

    
    if (pRfile == NULL){
        printf("%s\n",err_msg);
    }


    while (fgets(buffer,sizeof(buffer),pRfile) != NULL){
        printf("%s",buffer);
    }


    fclose(pRfile);
    pRfile = NULL;

}


char writeFunction(int wargc, char *wargv[]){

    int w_size = 1024;
    char write_message[w_size];
    char *w_directory = wargv[2];


    FILE *p_Wfile = fopen(w_directory, "w");

    if (p_Wfile == NULL){
        printf("%s\n",err_msg);
        return 1;
    }


    printf("enter a message -> ");
    fgets(write_message, sizeof(write_message),stdin);
    write_message[strlen(write_message) - 1] = '\0';


    fprintf(p_Wfile,"%s",write_message);


    fclose(p_Wfile);
    p_Wfile = NULL;

}


char appendFunction(int appargc,char *appargv[]){

    int append_size = 1024;
    char *append_directory = appargv[2];
    char append_message[append_size];


    FILE *pAfile = fopen(append_directory,"a");

    if (pAfile == NULL){
        printf("%s\n",err_msg);
        return 1;
    }

    printf("append message -> ");
    fgets(append_message, sizeof(append_message),stdin);


    fprintf(pAfile,"%s",append_message);

    fclose(pAfile);
    pAfile = NULL;

}


int main(int argc, char *argv[]){


    int initial_size = 100;
    char *buffer = malloc(initial_size * sizeof(char));
    char *arg_1 = strcpy(buffer,argv[1]);
    char cmds[3][12] = {"read","write","append"};

    if (strcmp(arg_1,cmds[0]) == 0){
        readFunction(argv);
    }

    else if (strcmp(arg_1,cmds[1]) == 0){
        writeFunction(argc,argv);
    }

    else if (strcmp(arg_1,cmds[2]) == 0){
        appendFunction(argc,argv);
    }


    else{
        printf("something has happened!\n");
        return 1;
    }

    free(buffer);
    buffer = NULL;

    return 0;
}