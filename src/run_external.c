#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int execute_extern(char ** argv){
    pid_t child = fork();

    if(child == -1){
        fprintf(stderr, "Failed to run program");
        perror("fork");
        return EXIT_FAILURE;
    }

    if(child == 0){
        execvp(argv[0], argv);

        perror(argv[0]);
        _exit(EXIT_FAILURE);
    }
    else{
        int status;
        if (waitpid(child, &status, 0) < 0) {
            perror("waitpid");
            return -1;
        }

        if (WIFEXITED(status)) {
            return WEXITSTATUS(status);
        }
        return -1;
    }
}