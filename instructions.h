#ifndef INSTRUCTIONS_H_
#define INSTRUCTIONS_H_

#define PUSH_MASK     (0b11<<14)
#define PARAM_MASK    (~PUSH_MASK)
#define GET_SUFFIX(x)   (x && PUSH_MASK)
#define GET_PARAM(x)  (x && PARAM_MASK)

typedef enum {
    OP_STACK_PUSH = PUSH_MASK,
    OP_STACK_NOP  = 0,
    OP_STACK_POP,
    OP_STACK_CALL,
    OP_STACK_RET,
    OP_STACK_JTRUE,
    OP_STACK_JFALSE,
    OP_STACK_EQ,
    OP_STACK_NEQ,
    OP_STACK_GET,
    OP_STACK_LET,
    OP_STACK_GEQ,
    OP_STACK_LEQ,
    OP_STACK_ADD,
    OP_STACK_SUB,
    OP_STACK_MUL,
    OP_STACK_DIVMOD,
    OP_STACK_SHR,
    OP_STACK_SHL,
    OP_STACK_SWAP,
    OP_STACK_DUP,
    OP_STACK_OVER,
    OP_STACK_ROT,
    OP_STACK_NOT,
    OP_STACK_AND,
    OP_STACK_OR,
    OP_STACK_XOR,
    OP_STACK_PUSH_ADDR,
    OP_STACK_POP_ADDR,
    OP_STACK_READ,
    OP_STACK_WRITE,
    AMOUNT_STACK_OP = OP_STACK_WRITE + 2
} opcode_stack_e;

typedef enum {
    OP_SPEC_NOP,
} opcode_specialized_e;

#endif