#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct Arena{
    size_t capacity;
    size_t offset;
    uint8_t* dataptr;
} Arena;

Arena *arena_init(size_t capacity){
    Arena *curarena = malloc(sizeof(Arena));
    if(!curarena) return NULL;

    curarena->offset = 0;
    curarena->capacity = capacity;

    curarena->dataptr = NULL;
    curarena->dataptr = malloc(capacity);

    if(!curarena->dataptr){
        free(curarena);
        return NULL;
    }

    return curarena;
}

void *arena_alloc(Arena* arena, size_t size){
    size_t alignment = (arena->offset + 7) & ~(size_t)7;
    
    if(alignment + size > arena->capacity){
        fprintf(stderr, "Arena memory limit exceeded");
        return NULL;
    }

    void* ptr = arena->dataptr + alignment;
    arena->offset = alignment + size;
    return ptr;
}

void arena_clear(Arena* arena){
    arena->offset = 0;
    return;
}

void destroy_arena(Arena* arena){
    free(arena->dataptr);

    arena->dataptr = NULL;
    arena->capacity = 0;
    arena->offset = 0;

    return;
}