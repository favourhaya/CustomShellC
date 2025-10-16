#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

#include "customshell.h"

void sighandler(int signum){  //fucntion for handling signals such as control c
printf("Received a signal %d\n",signum);
exit(0);
}




void command(char *func,char *arg){  // takes in the function name and its arguments

// this function checks if args matches function name, if so it carries out functions
if (strcmp(func,"cd") == 0){  
    current_dir(arg);
  //  printf("%s",func);
    }




else if (strcmp(func,"dir") == 0){
    list_dir(func);
    }



else if (strcmp(func,"clr") == 0){
    clear_dir();
    }


else if (strcmp(func,"environ") == 0){
    list_env();
    }

else if (strcmp(func,"echo") == 0){
    echo_args(arg);
    }



else if (strcmp(func,"help") == 0){
    get_help(arg);
    }

else if (strcmp(func,"pause") == 0){
    pause_env();
    }

else if (strcmp(func,"quit") == 0){
    leave();
    }


else{
printf("command error\n");
}
}




void current_dir(char *arg2){
arg2[strcspn(arg2, "\0")] = 0; //removes terminating string chars
if (strlen(arg2) == 2){

execlp("pwd","pwd",NULL);

}

arg2[strcspn(arg2, "    ")] = 0; // gets rid of tab
pid_t pid;// starts process

    pid = fork();  // creates child process 
  //  while(1){

    if (pid < 0){
        fprintf(stderr, "Fork Failed");
//        return 1;
    }

else if (pid == 0){
    printf("Your Current Directory is:%s/%s \n",getenv("PWD"),arg2);
}
}




void list_dir(char *arg){
pid_t pid;

    pid = fork();
  //  while(1){

    if (pid < 0){
        fprintf(stderr, "Fork Failed");
//        return 1;
    }

     else if (pid == 0){
       execlp("ls","ls","-al",NULL);
    }



}

void clear_dir(){
pid_t pid;

    pid = fork();
  //  while(1){

    if (pid < 0){
        fprintf(stderr, "Fork Failed");
//        return 1;
    }

else if (pid == 0){
        execlp("clear","clear", "-x",NULL);
        printf("working\n");
    }

}

void list_env(){
pid_t pid;

    pid = fork();
  //  while(1){

    if (pid < 0){
        fprintf(stderr, "Fork Failed");
//        return 1;
    }

else if (pid == 0){
        execlp("env","env",NULL);
      //  printf("working\n");
    }

}



void echo_args(char *arg2 ){
pid_t pid;

    pid = fork();
  //  while(1){

    if (pid < 0){
        fprintf(stderr, "Fork Failed");
//        return 1;
    }


//        printf("%s\n",arg2);
     else if (pid == 0){
       execlp("echo","echo",arg2,NULL);
}

}


void get_help(char*arg2){
pid_t pid;

    pid = fork();
  //  while(1){

    if (pid < 0){
 
       fprintf(stderr, "Fork Failed");
//        return 1;
    }


   else if (pid == 0){
      // printf("%s",token);
       char command[50] = "help "; 
       strcat(command, arg2);  // turns "help " and args into string which can be run in the execlp command below
       execlp("bash", "bash", "-c",command, NULL);


}
}


void pause_env(){

printf("shell is paused\n");
while(getchar()!= '\n'){
        char cmd[50];
        fgets(cmd, sizeof(cmd), stdin);
        if(cmd,"\n" != 0){

        printf("shell is paused\n");
        char cmd[50];
        fgets(cmd, sizeof(cmd), stdin);

        }
}




}
void leave(){
printf("quitting\n");
exit(0);

}

/*
int main(int argc, char*argv[]){
if (argv[1] != NULL){
//batch(argv[1]);
}

else{

//runner();
}

}
*/
s
