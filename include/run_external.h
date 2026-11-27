#ifndef RUN_EXTERN_MDXZ
#define RUN_EXTERN_MDXZ

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

void execute_extern(char ** argv);
#endif