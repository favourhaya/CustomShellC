#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>



#ifndef CUSTOMSHELL_H
#define CUSTOMSHELL_H

// Include necessary headers
#include <stdio.h>

// Function prototypes (declarations)
// Function Prototypes
void sighandler(int signum);
void add();
void command();
void current_dir(char*arg2,char * output);
void list_dir(char * output);
void clear_dir();
void list_env(char *output);
void echo_args(char *arg2, char * output);
void get_help(char* arg2,char * output);
void pause_env();
void leave();

#endif
