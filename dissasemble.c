#include "dissasemble.h"

static int zero_op_instruction(const char *name, int offset) {
    printf("%s\n", name);
    return offset+1;
}

static int one_op_instruction(const char *name, int offset, int16_t value) {
    printf("%s %06d\n", name, value);
    return offset+1;
}

void disassemble_chunk(chunk_t *chunk, const char *name) {
    printf("== %s ==\n", name);
    for (int offset = 0; offset < chunk->count;) offset = disassemble_instruction(chunk, offset);
}

int disassemble_instruction(chunk_t *chunk, int offset) {
    printf("%04d ", offset*2);
    instruction_t whole_inst = chunk->codes[offset];
    switch (GET_INSTRUCTION(whole_inst)) {
        case OP_NOP:
            return zero_op_instruction(STR(OP_NOP), offset);
        case OP_RETURN:
            return zero_op_instruction(STR(OP_RETURN), offset);
        case OP_CALL:
            return one_op_instruction(STR(OP_CALL), offset, GET_VALUE(whole_inst));
        case OP_JFALSE:
            return one_op_instruction(STR(OP_JFALSE), offset, GET_VALUE(whole_inst));
        case OP_JTRUE:
            return one_op_instruction(STR(OP_JTRUE), offset, GET_VALUE(whole_inst));
        case OP_PUSH:
            return one_op_instruction(STR(OP_PUSH), offset, GET_VALUE(whole_inst));
        case OP_POP:
            return zero_op_instruction(STR(OP_POP), offset);
        case OP_ADD:
            return zero_op_instruction(STR(OP_ADD), offset);
    }
    puts("UNKNOW OPCODE");
    return offset + 1;
}
