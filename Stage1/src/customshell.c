#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
//#include "utility.c"
#include "customshell.h" // this file is imported for function protyping




int runner(); //file to run shell


int batch(char*file); // function to carry out functions for batch files.



int batch(char*file){
FILE * batch_file = fopen(file, "r");  //opens file
if (file !=NULL){
    char input[64];                           
    char *args[1024];

    while(fgets(input,64,batch_file)){    // gets each line of the file
    input[strcspn(input, "\n")];   // removes the newline character

char *token = strtok(input, " ");            //splits function into the spaces


char args[3][20];   // string for taking in the args
strcpy(args[1],""); 
int i = 1;
 char *ptoken = token;   //pointer to the first word of the line
 
 token = strtok(NULL, " ");
while(token != NULL){   // this loop takes in every other arg in a line after the first then puts it into one string 
    strcat(args[1],token);
    strcat(args[1]," ");
   // printf("%s\n",token );
    token = strtok(NULL, " ");
    i++;
}


args[1][strcspn(args[1], "\n")] = 0; // gets rid of newline again
//printf("%s",ptoken);

ptoken[strcspn(ptoken, "\n")] = 0;
char *pargs = args[1];  //creates pointer out of the second arg

//printf("1");
command(ptoken,pargs);  // runs command function taking the first word and its args
}

//strcpy(args[0],"");
    }


return 0;
}













int runner(){ 
//while(1){
signal(SIGINT, sighandler); //singal handling





while(1){
printf("favour/shell%: "); 
char cmd[50];  //string to take in command line args

fgets(cmd, sizeof(cmd), stdin);  // gets each line of the file

if (strcmp(cmd,"\n") == 0){  //checks if the no command line arg is given
    while (strcmp(cmd,"\n") == 0){
    printf("favour/shell%: ");
    fgets(cmd, sizeof(cmd), stdin);
    }}


char *token = strtok(cmd, " "); // seperates the arg into tokens which are seperated by spaces


char args[3][20]; // string for taking in the args
strcpy(args[1],"");
int i = 1;
 char *ptoken = token; //pointer to the first word of the line
 //printf("%d\n",*token);
 token = strtok(NULL, " ");
while(token != NULL){
    strcat(args[1],token);
    strcat(args[1]," ");
   // printf("%s\n",token );
    token = strtok(NULL, " ");
    i++;
}
args[1][strcspn(args[1], "\n")] = 0;
//printf("%s",ptoken);

ptoken[strcspn(ptoken, "\n")] = 0;
char *pargs = args[1];
command(ptoken,pargs);

}

}


int main(int argc, char*argv[]){
if (argv[1] != NULL){
batch(argv[1]);
}

else{runner();}

}
