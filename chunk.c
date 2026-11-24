#include "chunk.h"

void chunk_init(chunk_t *chunk) {
    chunk->capacity = 0;
    chunk->count = 0;
    chunk->codes = NULL;
}

void chunk_write(chunk_t *chunk, instruction_t *add) {
    int32_t old_size = chunk->capacity;
    if (chunk->count == old_size) {
        int32_t new_size = GROW_CAPACITY(old_size);
        chunk->codes = GROW_ARRAY(instruction_t, new_size, old_size, chunk->codes);
        chunk->capacity = new_size;
    }
    chunk->codes[chunk->count++] = *add;

}

void chunk_free(chunk_t *chunk) {
    FREE_ARRAY(instruction_t, chunk->capacity, chunk->codes);
    chunk_init(chunk);
}
