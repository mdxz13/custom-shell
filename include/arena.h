#ifndef ARENA_MDXZ
#define ARENA_MDXZ

#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct Arena{
    size_t capacity;
    size_t offset;
    uint8_t* dataptr;
} Arena;

Arena *arena_init(size_t capacity);
void *arena_alloc(Arena* arena, size_t size);
void arena_clear(Arena* arena);
void destroy_arena(Arena* arena);
#endif