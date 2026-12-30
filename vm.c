#include "vm.h"

#define READ_INST(vm) vm->chunk->codes[vm->pc++];
#define CONVERT_TO_ADDR(x) (((convert) {.word=x}).address)
#define CONVERT_TO_WORD(x) (((convert) {.address=x}).word)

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
    vm->state = VM_OK;
    for (;;) {
        uint16_t instruction = READ_INST(vm);
        uint16_t suffix = GET_SUFFIX(instruction);
        if (suffix == PUSH_MASK) {
            push_data_stack(vm, GET_PARAM(instruction));
            continue;
        }

        if (suffix != 0) return INTERPRET_RUNTIME_ERROR;

        switch (GET_PARAM(instruction)) {
            case OP_STACK_NOP: break;
            case OP_STACK_POP: 
                pop_data_stack(vm);
                break;
            case OP_STACK_CALL:
                ad = pop_return_stack(vm);
                push_return_stack(vm, vm->pc);
                vm->pc = ad;
                break;
            case OP_STACK_RET:
                vm->pc = pop_return_stack(vm);
                break;
            case OP_STACK_JTRUE:
                COMP_OP(a, != 0);
                break;
            case OP_STACK_JFALSE:
                COMP_OP(a, == 0);
                break;
            case OP_STACK_EQ:
                BINARY_OP(a, b, ==);
                break;
            case OP_STACK_NEQ:
                BINARY_OP(a, b, !=);
                break;
            case OP_STACK_GET:
                BINARY_OP(a, b, >);
                break;
            case OP_STACK_LET:
                BINARY_OP(a, b, <);
                break;
            case OP_STACK_GEQ:
                BINARY_OP(a, b, >=);
                break;
            case OP_STACK_LEQ:
                BINARY_OP(a, b, <=);
                break;
            case OP_STACK_ADD:
                BINARY_OP(a, b, +);
                break;
            case OP_STACK_SUB:
                BINARY_OP(a, b, -);
                break;
            case OP_STACK_MUL:
                BINARY_OP(a, b, *);
                break;
            case OP_STACK_DIVMOD:
                a = pop_data_stack(vm);
                b = pop_data_stack(vm);
                if (b == 0) return INTERPRET_RUNTIME_ERROR;
                push_data_stack(vm, a / b);
                push_data_stack(vm, a % b);
            case OP_STACK_SHR:
                BINARY_OP(a, b, >>);
                break;
            case OP_STACK_SHL:
                BINARY_OP(a, b, <<);
                break;
            case OP_STACK_SWAP:
                b = pop_data_stack(vm);
                a = pop_data_stack(vm);
                push_data_stack(vm, b);
                push_data_stack(vm, a);
                break;
            case OP_STACK_DUP:
                a = pop_data_stack(vm);
                push_data_stack(vm, a);
                push_data_stack(vm, a);
                break;
            case OP_STACK_OVER:
                a = pop_data_stack(vm);
                b = pop_data_stack(vm);
                push_data_stack(vm, b);
                push_data_stack(vm, a);
                push_data_stack(vm, b);
            case OP_STACK_ROT:
                c = pop_data_stack(vm);
                b = pop_data_stack(vm);
                a = pop_data_stack(vm);
                push_data_stack(vm, b);
                push_data_stack(vm, c);
                push_data_stack(vm, a);
            case OP_STACK_NOT:
                SINGLE_OP(a, ~);
                break;
            case OP_STACK_AND:
                BINARY_OP(a, b, &);
                break;
            case OP_STACK_OR:
                BINARY_OP(a, b, |);
                break;
            case OP_STACK_XOR:
                BINARY_OP(a, b, ^);
                break;
            case OP_STACK_PUSH_ADDR:
                ad = CONVERT_TO_ADDR(pop_return_stack(vm));
                push_return_stack(vm, ad);
                break;
            case OP_STACK_POP_ADDR:
                a = CONVERT_TO_WORD(pop_return_stack(vm));
                push_data_stack(vm, a);
                break;
            case OP_STACK_READ:
                //TODO: implement read from memory
                ad = pop_return_stack(vm);
                break;
            case OP_STACK_WRITE:
                ad = pop_return_stack(vm);
                a = pop_data_stack(vm);
                break;
            default: return INTERPRET_RUNTIME_ERROR;
        }

        if (vm->state != VM_OK) return INTERPRET_RUNTIME_ERROR;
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

