#ifndef INSTRUCTIONS_H_
#define INSTRUCTIONS_H_

#define INSTRUCTION_MASK (0b11111)
#define PARAM_MASK ~(INSTRUCTION_MASK)
#define GET_INSTRUCTION(inst) ((INSTRUCTION_MASK & inst))
#define GET_VALUE(inst) ((PARAM_MASK & inst)>>5)
#define APPEND_VALUE(inst, val) ( (val << 5) | inst)

typedef enum {
    OP_NOP,
    OP_RETURN,
    OP_CALL,
    OP_JFALSE,
    OP_JTRUE,
    OP_PUSH,
    OP_POP,
    OP_ADD,
    OP_SUB,
    OP_DIV,
    OP_MUL,
    OP_MOD,
    OP_SHL,
    OP_SHR,
    OP_AND,
    OP_OR,
    OP_XOR,
    OP_NOT,
    OP_EQ,
    OP_NEQ,
    OP_GE,
    OP_GEQ,
    OP_LE,
    OP_LEQ,
    OP_DUP,
    OP_OVER,
    OP_SWAP,
    OP_ROT,
    OP_RPUSH,
    OP_RPOP,
    OP_READ,
    OP_WRITE,

    AMOUNT_OF_OP
} opcode_stack_e;

//typedef enum {} opcode_specialized_e;

#endif