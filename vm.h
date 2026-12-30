#ifndef VM_H_
#define VM_H_
#include "common.h"
#include "chunk.h"
#include "instructions.h"

typedef enum {
	INTERPRET_OK,
	INTERPRET_COMPILE_ERROR,
	INTERPRET_RUNTIME_ERROR
} interpret_result_e;

typedef enum {
    VM_OK,
    VM_STACK_UNDERFLOW,
    VM_STACK_OVERFLOW,
    VM_STACK_ADDR_UNDERFLOW,
    VM_STACK_ADDR_OVERFLOW
} vm_state_e;

typedef  interpret_result_e (*run_vm)(vm_t *, chunk_t *chk);

typedef struct {
    address_t  pc;
    chunk_t *chunk;
    word_t *data_stack_top;
    word_t  data_stack[STACK_SIZE];
    union {
        struct {
            address_t  *return_stack_top;
            address_t   return_stack[STACK_SIZE];
        };
        struct {
            word_t a,b,c;
        };
    };
    uint8_t state;
} vm_t;

void vm_init(vm_t *vm);
void vm_free(vm_t *vm);

void push_data_stack(vm_t *vm, word_t value);
word_t pop_data_stack(vm_t *vm);
void push_return_stack(vm_t *vm, address_t offset);
address_t pop_return_stack(vm_t *vm);
interpret_result_e interpret_stack(vm_t *vm, chunk_t *chk);
interpret_result_e interpret_specialized(vm_t *vm, chunk_t *chk);

#endif
