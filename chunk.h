#ifndef CHUNK_H_
#define CHUNK_H_
#include "common.h"
#include "memory.h"

typedef struct {
    int16_t count;
    int16_t capacity;
    instruction_t *codes;
} chunk_t;

void chunk_init(chunk_t *chunk);
void chunk_write(chunk_t *chunk, instruction_t inst);
void chunk_free(chunk_t *chunk);
#endif