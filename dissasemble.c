#include "dissasemble.h"

static int simple_instruction(const char *name, int offset) {
    printf("%s\n", name);
    return offset+WORD_SIZE;
}

static int constant_instruction(const char *name, int offset) {
    
    return offset+WORD_SIZE;
}

void disassemble_chunk(chunk_t *chunk, const char *name) {
    printf("== %s ==\n", name);
    for (int offset = 0; offset < chunk->count;) offset = disassemble_instruction(chunk, offset);
}

int disassemble_instruction(chunk_t *chunk, int offset) {
    printf("%04d ", offset);
    uint16_t byte = chunk->codes[offset];
    switch (byte) {

    }
    fputs("UNKNOW OPCODE\n", stderr);
    return offset + WORD_SIZE;
}
