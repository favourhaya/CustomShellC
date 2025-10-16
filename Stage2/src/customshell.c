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
int batch(char *file){
FILE * batch_file = fopen(file, "r");  //opens file
    //printf("%s",batch_file);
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


    char  inputfile[20] = "";

    char  outputfile[20] = "idk";

    char  other[20] = "";

    char tmp[20];



args[1][strcspn(args[1], "\n")] = 0; // gets rid of newline again
//printf("%s",ptoken);


ptoken[strcspn(ptoken, "\n")] = 0;
char *pargs = args[1];  //creates pointer out of the second arg


//printf("1");
command(ptoken,pargs,outputfile);  // runs command function taking the first word and its args
}


//strcpy(args[0],"");
    }


return 0;
}













int runner(){ // runs commands until its terminated
//while(1){

signal(SIGINT, sighandler); //singal handling, waits for user to press control + z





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

	if (strcmp(token,"quit\n") == 0){
//		printf("works\n");
		exit(0);
}

    char *ptoken = token; //pointer to the first word of the line

    token = strtok(NULL, " ");

    char  inputfile[20] = ""; //takes in the name of the input file
    char  outputfile[20] = "idk"; // takes in the name of the output file

    char  other[20] = ""; //takes in symbol if the & symbol is found it treats command like an external command

    char tmp[20]; 

while(token != NULL){
    if (strcmp(tmp,"<") == 0){ // if the argument has < symbol it treats next line like a input file
        strcpy(inputfile,token);  // collects file name
       // printf("%s\n",token);
    }

      if (strcmp(tmp,">>") == 0){ // if the argument has < symbol it treats next line like a output file
	 strcpy(outputfile,"-");
	 strcat(outputfile,token);
//	printf("%c",outputfile[0]); // collects file name
    //     printf("%s\n",token);
    }


     if (strcmp(tmp,">") == 0){ // if the argument has < symbol it treats next line like a output file
        strcpy(outputfile,token); // collects file name
    //     printf("%s\n",token);
    }

    else if (strcmp(token,"&\n") == 0){ //checks if this command is internal or external
        strcpy(other,token);
      //   printf("%s\n",token);
    }



   // printf("%s")
    strcat(args[1],token); //adds potential arguments to a string incase they are needed for commands such as echo
  
    strcat(args[1]," ");
  
    strcpy(tmp,token);
  
    token = strtok(NULL, " ");
    i++;
}

//printf("%s",args[1]);
    args[1][strcspn(args[1], "\n")] = 0; // removes the newline

    ptoken[strcspn(ptoken, "\n")] = 0;

    char *pargs = args[1];  // creates pointer for the argumnets string

    char *pfile = inputfile;

//printf("%s\n",inputfile);

if (outputfile != NULL){
//printf("%s\n",outputfile);


}








    if  (strcmp(other,"") != 0){  // if the other file isnt empty then the steps for an external command are taken
        args[1][strcspn(args[1], "&")] = 0;
    
        args[1][strcspn(args[1], " ")] = 0;

        pid_t pid = fork();  // Fork a child process

    if (pid < 0) {  // Error handling
        fprintf(stderr, "Fork Failed\n");
        return;
                         }

if (pid == 0) {  // Child process
    char command[50];// file to create an argument to be sent to the command line
    strcat(ptoken," "); 
  strcat(ptoken,pargs); // add the external command and it's arguments together
    strcat(command,ptoken);

    setsid();
//printf("%s ",&ptoken);
    execlp("bash","bash","-c", command,NULL); // carry out full command using bash

    }
 else{
    printf("Background process started (PID: %d)\n", pid); // getting pid of command to show its running independtly

    }
}

else{
if (strcmp(inputfile,"") != 0){ // checks if input file exists
    inputfile[strcspn(inputfile, "\n")] = '\0'; // gets rid of inputfile

    FILE * batch_file = fopen(inputfile, "r");  //opens file
    char input[90];
    char *args[1024];

        if (NULL == batch_file) {
              printf("file can't be opened \n");
            }
    fgets(input,64,batch_file);

    char argument[50] = ""; 

    char *token = strtok(input, " ");

    while (token != NULL){//while loop to collect and concatenate the inputs the from the file 

        strcat(argument,token);

        strcat(argument," ");

        token = strtok(NULL, " ");
    }

  //  printf("%s",argument );
    char * pargument = argument;
    command(ptoken,pargument,outputfile); // carries out command function on them

}
                   // fclose(batch_file);
else{
command(ptoken,pargs,outputfile); // carries out command as normal
}
}}

}
int main(int argc, char*argv[]){
if (argc > 1){

batch(argv[1]); // batchfile mode
//printf("works\n");
}


else{
runner();
}

}
