#include <stdio.h>
#include <unistd.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

void cd_inbuilt(char *path){
    if(path == NULL || strcmp(path, "") == 0 || strcmp(path, "~") == 0){
        path = getenv("HOME");

        if(path == NULL){
            //printing to errorstream FD: 2
            fprintf(stderr, "cd: HOME not defined, NO_WAY_HOME!");
            return;
        }
    }

    // change the directory to path specified.
    if(chdir(path) != 0){
        perror("cd");
    }
}

