#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <unistd.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "../include/builtins.h"
#include "../include/arena.h"
#include "../include/parser.h"


int main(){
    Arena *st_arena = arena_init(64 * 1024);
    char *line = NULL;
    size_t line_size = 0;

    while(true){
        arena_clear(st_arena);

        char cwd [PATH_MAX];
        const char *home = getenv("HOME");

        if(home == NULL){
            // printing to errorstream FD: 2
            fprintf(stderr, "HOME not defined, NO_WAY_HOME!");
            return EXIT_FAILURE;
        }


        if (getcwd(cwd, sizeof(cwd)) == NULL){
            fprintf(stderr, "Failed to fetch cwd.");
            return 0;
        }

        // replace home directory by '~' symbol
        // flush the printf buffer
        if(strcmp(cwd, home) == 0) printf("~$ ");
        else printf("%s$ ", cwd);
        fflush(stdout);
        

        if(getline(&line, &line_size, stdin) == -1) break;
        line[strcspn(line, "\n")] = '\0';

        //tokenize and return a pointer to the array of tokens
        char ** argv = tokenize(line, st_arena);

        if(strcmp(argv[0], "exit") == 0){
            break;
        }

        if (strcmp(argv[0], "cd") == 0){
            cd_inbuilt(argv[1]);
        }

        else{
            // code for ls
            // 1. make a new subprocess
            // 2. establish a pipe
            // run the command
            // read and print

            // Temporary placeholdER DELETE LATER!!!!!!
            for (int i = 0; argv[i] != NULL; i++) {
                printf("argv[%d]: '%s'\n", i, argv[i]);
            }
        }
    }
    
    destroy_arena(st_arena);
    free(st_arena);
    free(line);
}
