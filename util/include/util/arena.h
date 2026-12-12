#ifndef ARENA_H
#define ARENA_H

#include "types.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Arena Arena;

#define ARENA_BASE_POS (sizeof(Arena))
#define ARENA_ALIGN (sizeof(void *))

Arena *arena_alloc(u64 size);
void arena_release(Arena *arena);

void *arena_push(Arena *arena, u64 size, b32 non_zero);
void *arena_push_zero(Arena *arena, u64 size);

void arena_pop(Arena *arena, u64 size);
// we get how much we already allocated
u64 arena_get_pos(Arena *arena);

void arena_set_pos_back(Arena *arena, u64 pos);
void arena_clear(Arena *arena);

#endif
