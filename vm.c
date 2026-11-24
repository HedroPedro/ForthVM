#include "vm.h"

void static reset_stacks(vm_t *vm) {
    vm->data_stack_top = vm->data_stack;
    vm->return_stack_top = vm->return_stack;
}

void vm_init(vm_t *vm) {
    chunk_init(vm->chunk);
    reset_stacks(vm);
}

void vm_free(vm_t *vm) {
    chunk_free(vm->chunk);
}

static inline word_t peek(vm_t *vm) {
    return *vm->data_stack_top;
}

static inline word_t read_word(vm_t *vm) {
    word_t w = vm->chunk->codes;
    vm += vm->pc;
    return w;
}

static interpret_result_e run(vm_t *vm) {
    word_t a, b, c;
    address_t ad;
    
    uint8_t instruction;
    for (;;) {
        instruction = READ_WORD();
        switch (instruction) {
            case OP_RETURN:
                break;
            case OP_CALL: 
                break;
            case OP_JFALSE:
                break;
            case OP_JTRUE:
                break;
            case OP_PUSH:
                break;
            case OP_POP:
                break;
            case OP_ADD:
                break;
            case OP_SUB:
                break;
            case OP_DIV:
                break;
            case OP_MUL:
                break;
            case OP_MOD:
                break;
            case OP_SHL:
                break;
            case OP_SHR:
                break;
            case OP_AND:
                break;
            case OP_OR:
                break;
            case OP_XOR:
                break;
            case OP_EQ:
                break;
            case OP_NEQ:
                break;
            case OP_GE:
                break;
            case OP_GEQ:
                break;
            case OP_LE:
                break;
            case OP_LEQ:
                break;
            case OP_DUP:
                break;
            case OP_OVER:
                break;
            case OP_ROT:
                break;
            case OP_READ:
                break;
            case OP_WRITE:
                break;
            default:
                fprintf(stderr, "Bytecode value %04d not known\n", instruction);
                return INTERPRET_RUNTIME_ERROR;
        }
    }

}

interpret_result_e interpret(vm_t *vm, chunk_t *chunk) {
    vm->chunk = chunk;
    vm->pc = 0;
    return run(vm);
}

void push_data_stack(vm_t *vm, word_t value) {
    *vm->data_stack_top = value;
    vm->data_stack_top++;
}

word_t pop_data_stack(vm_t *vm) {
    word_t value = *vm->data_stack_top;
    vm->data_stack_top--;
    return value;
}

void push_return_stack(vm_t *vm, address_t offset) {
    *vm->return_stack_top = offset;
    vm->return_stack_top++;
}

address_t pop_return_stack(vm_t *vm) {
    address_t absolute = *vm->return_stack_top;
    vm->return_stack_top--;
    return absolute;
}
