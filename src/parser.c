#include <string.h>
#include "../include/arena.h"

char** tokenize(char *input, Arena *arena){
    size_t sz = strlen(input);
    
    //create array of pointers to start of tokens
    char **argv = arena_alloc(arena, (sz / 2 + 2) * sizeof(char*));

    //tokens reside here
    char *buf = arena_alloc(arena, sz + 1);

    //copy input to arena buffer
    memcpy(buf, input, sz + 1);

    int argc = 0;
    char *p = buf;

    while (*p != '\0') {
        while (*p == ' ') p++;
        if (*p == '\0') break;

        argv[argc++] = p;

        while (*p != ' ' && *p != '\0') p++;

        if (*p == ' ') {
            *p = '\0';
            p++;
        }
    }

    argv[argc] = NULL; 
    return argv;
}
