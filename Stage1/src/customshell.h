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
void current_dir();
void list_dir();
void clear_dir();
void list_env();
void echo_args();
void get_help();
void pause_env();
void leave();

#endif
