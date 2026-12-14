#include <util/arena.h>

struct Arena {
  u64 capacity;
  u64 pos;
};

Arena *arena_alloc(u64 size) {
  Arena *arena = (Arena *)malloc(size);
  if (arena == NULL)
    return NULL;
  arena->capacity = size;
  arena->pos = ARENA_BASE_POS;

  return arena;
}
void *arena_push(Arena *arena, u64 size, b32 non_zero) {
  u64 pos_aligned = ALIGN_UP_POW2(arena->pos, ARENA_ALIGN);
  u64 new_pos = pos_aligned + size;
  if (new_pos > arena->capacity)
    return NULL;

  arena->pos = new_pos;
  u8 *out = (u8 *)(arena) + pos_aligned;
  if (!non_zero) {
    memset(out, 0, size);
  }

  return out;
}

void arena_pop(Arena *arena, u64 size) {
  size = MIN(size, arena->pos - ARENA_BASE_POS);
  arena->pos -= size;
}

void arena_set_pos_back(Arena *arena, u64 pos) {
  u64 size = pos < arena->pos ? arena->pos - pos : 0;
  arena_pop(arena, size);
}

void arena_release(Arena *arena) { arena_set_pos_back(arena, ARENA_BASE_POS); }
