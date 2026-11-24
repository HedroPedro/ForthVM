#ifndef CHUNK_H_
#define CHUNK_H_
#include "common.h"
#include "memory.h"

typedef struct {
    int32_t count;
    int32_t capacity;
    instruction_t *codes;
} chunk_t;

void chunk_init(chunk_t *chunk);
void chunk_write(chunk_t *chunk, instruction_t *byte);
void chunk_free(chunk_t *chunk);
#endif