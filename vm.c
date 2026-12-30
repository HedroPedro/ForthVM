#include "vm.h"

#define READ_INST(vm) vm->chunk->codes[vm->pc++];
#define CONVERT_TO_ADD(x) ((convert) {.word=x}).address
#define CONVERT_TO_WORD(x) ((convert) {.address=x}).word

typedef union {
    word_t word;
    address_t address;
} convert;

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

static inline word_t peek(vm_t *vm) {
    return *vm->data_stack_top;
}

static interpret_result_e run_stack(vm_t *vm) {
    #define BINARY_OP(a, b, op) do { \
     b = pop_data_stack(vm);\
     a = pop_data_stack(vm);\
     push_data_stack(vm, a op b);\
    } while(false)

    #define SINGLE_OP(a, op) do {\
     a = pop_data_stack(vm);\
     push_data_stack(vm, op a);\
    } while(false)

    #define COMP_OP(a, op) do {\
     a = pop_data_stack(vm);\
     ad = pop_return_stack(vm);\
     if (a op) \
        vm->pc = ad; \
    } while(false)
    word_t a, b, c;
    address_t ad;
    
    uint16_t instruction;
    for (;;) {
        instruction = READ_INST(vm);
        switch (GET_INSTRUCTION(instruction)) {
            case OP_NOP:
                break;
            case OP_RETURN:
                vm->pc = pop_return_stack(vm);
                break;
            case OP_CALL:
                ad = pop_return_stack(vm);
                push_return_stack(vm, vm->pc);
                vm->pc = ad;
                break;
            case OP_JFALSE:
                COMP_OP(a, == 0);
                break;
            case OP_JTRUE:
                COMP_OP(a, != 0);
                break;
            case OP_PUSH:
                push_data_stack(vm, CONVERT_TO_WORD(GET_VALUE(instruction)));
                break;
            case OP_POP:
                pop_data_stack(vm);
                break;
            case OP_ADD:
                BINARY_OP(a, b, +);
                break;
            case OP_SUB:
                BINARY_OP(a, b, -);
                break;
            case OP_DIV:
                a = pop_data_stack(vm);
                if (a == 0) return INTERPRET_RUNTIME_ERROR;
                b = pop_data_stack(b);
                push_data_stack(vm, a / b);
                break;
            case OP_MUL:
                BINARY_OP(a, b, *);
                break;
            case OP_MOD:
                a = pop_data_stack(vm);
                if (a == 0) return INTERPRET_RUNTIME_ERROR;
                push_data_stack(vm, a);
                BINARY_OP(a, b, %);
                break;
            case OP_SHL:
                BINARY_OP(a, b, >>);
                break;
            case OP_SHR:
                BINARY_OP(a, b, <<);
                break;
            case OP_AND:
                BINARY_OP(a, b, &);
                break;
            case OP_OR:
                BINARY_OP(a, b, |);
                break;
            case OP_XOR:
                BINARY_OP(a, b, ^);
                break;
            case OP_NOT:
                SINGLE_OP(a, !);
                break;
            case OP_EQ:
                BINARY_OP(a, b, ==);
                break;
            case OP_NEQ:
                BINARY_OP(a, b, !=);
                break;
            case OP_GE:
                BINARY_OP(a, b, >);
                break;
            case OP_GEQ:
                BINARY_OP(a, b, >=);
                break;
            case OP_LE:
                BINARY_OP(a, b, <);
                break;
            case OP_LEQ:
                BINARY_OP(a, b, <=);
                break;
            case OP_DUP:
                push_data_stack(vm, peek(vm));
                break;
            case OP_OVER:
                a = pop_data_stack(vm);
                b = pop_data_stack(vm);
                push_data_stack(vm, b);
                push_data_stack(vm, a);
                break;
            case OP_SWAP:
                a = pop_data_stack(vm);
                b = pop_data_stack(vm);
                push_data_stack(vm, b);
                push_data_stack(vm, a);
            case OP_ROT:
                a = pop_data_stack(vm);
                b = pop_data_stack(vm);
                c = pop_data_stack(vm);
                push_data_stack(vm, b);
                push_data_stack(vm, c);
                push_data_stack(vm, a);
                break;
            case OP_RPUSH:
                push_return_stack(vm, (convert) {.word=pop_data_stack(vm)}.address);
                break;
            case OP_RPOP:
                push_data_stack(vm, (convert) {.address=pop_return_stack(vm)}.word);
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
    #undef BINARY_OP
    #undef SINGLE_OP
    #undef COMP_OP
}

interpret_result_e interpret_stack(vm_t *vm, chunk_t *chk) {
    vm->pc = 0;
    vm->chunk = chk;
    return run_stack(vm);
}

static interpret_result_e run_specialized(vm_t *vm) {}

interpret_result_e interpret_specialized(vm_t *vm, chunk_t *chk) {
    vm->pc = 0;
    vm->chunk = chk;
    return run_specialized(vm);
}

#undef READ_INST
#undef CONVERT_TO_ADD
#undef CONVERT_TO_WORD

