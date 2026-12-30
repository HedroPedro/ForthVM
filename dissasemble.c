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
    if (GET_SUFFIX(whole_inst) == PUSH_MASK)
		return one_op_instruction(STR(OP_STACK_PUSH), offset, GET_PARAM(whole_inst));

	switch (GET_PARAM(whole_inst)) {
	case OP_STACK_NOP:       return zero_op_instruction(STR(OP_STACK_NOP), offset);
	case OP_STACK_POP:       return zero_op_instruction(STR(OP_STACK_POP), offset);
	case OP_STACK_CALL:      return zero_op_instruction(STR(OP_STACK_CALL), offset);
	case OP_STACK_RET:       return zero_op_instruction(STR(OP_STACK_RET), offset);
	case OP_STACK_JTRUE:     return zero_op_instruction(STR(OP_STACK_JTRUE), offset);
    case OP_STACK_JFALSE:    return zero_op_instruction(STR(OP_STACK_JFALSE), offset);
    case OP_STACK_EQ:	     return zero_op_instruction(STR(OP_STACK_EQ), offset);
    case OP_STACK_NEQ:       return zero_op_instruction(STR(OP_STACK_NEQ), offset);
    case OP_STACK_GET:	     return zero_op_instruction(STR(OP_STACK_GET), offset);
    case OP_STACK_LET:       return zero_op_instruction(STR(OP_STACK_LET), offset);
    case OP_STACK_GEQ:       return zero_op_instruction(STR(OP_STACK_GEQ), offset);
    case OP_STACK_LEQ:	     return zero_op_instruction(STR(OP_STACK_LEQ), offset);
	case OP_STACK_ADD:	     return zero_op_instruction(STR(OP_STACK_ADD), offset);
	case OP_STACK_SUB:	     return zero_op_instruction(STR(OP_STACK_SUB), offset);
	case OP_STACK_MUL:	     return zero_op_instruction(STR(OP_STACK_MUL), offset);
	case OP_STACK_DIVMOD:    return zero_op_instruction(STR(OP_STACK_DIV), offset);
	case OP_STACK_SHR:       return zero_op_instruction(STR(OP_STACK_SHR), offset);
	case OP_STACK_SHL:	     return zero_op_instruction(STR(OP_STACK_SHL), offset);
	case OP_STACK_SWAP:      return zero_op_instruction(STR(OP_STACK_SWAP), offset);
	case OP_STACK_DUP:	     return zero_op_instruction(STR(OP_STACK_DUP), offset);
	case OP_STACK_OVER:      return zero_op_instruction(STR(OP_STACK_OVER), offset);
	case OP_STACK_ROT:	     return zero_op_instruction(STR(OP_STACK_ROT), offset);
	case OP_STACK_NOT:	     return zero_op_instruction(STR(OP_STACK_NOT), offset);
	case OP_STACK_AND:	     return zero_op_instruction(STR(OP_STACK_AND), offset);
	case OP_STACK_OR:	     return zero_op_instruction(STR(OP_STACK_OR), offset);
	case OP_STACK_XOR:	     return zero_op_instruction(STR(OP_STACK_XOR), offset);
	case OP_STACK_PUSH_ADDR: return zero_op_instruction(STR(OP_STACK_PUSH_ADDR), offset);
	case OP_STACK_POP_ADDR:  return zero_op_instruction(STR(OP_STACK_POP_ADDR), offset);
	case OP_STACK_READ:		 return zero_op_instruction(STR(OP_STACK_READ), offset);
	case OP_STACK_WRITE:	 return zero_op_instruction(STR(OP_STACK_WRITE), offset);
	}	

    puts("UNKNOW OPCODE");
    return offset + 1;
}
