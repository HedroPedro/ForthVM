#ifndef VM_H_
#define VM_H_
#include "common.h"
#include "chunk.h"
#include "instructions.h"

typedef struct {
    address_t  pc;
    chunk_t *chunk;
    word_t *data_stack_top;
    address_t  *return_stack_top;
    address_t   return_stack[STACK_SIZE];  // Absolute offset for return
    word_t  data_stack[STACK_SIZE];
} vm_t;

typedef enum {
    INTERPRET_OK,
    INTERPRET_COMPILE_ERROR,
    INTERPRET_RUNTIME_ERROR
} interpret_result_e;

void vm_init(vm_t *vm);
void vm_free(vm_t *vm);

void push_data_stack(vm_t *vm, word_t value);
word_t pop_data_stack(vm_t *vm);
void push_return_stack(vm_t *vm, address_t offset);
address_t pop_return_stack(vm_t *vm);
interpret_result_e interpret(vm_t *vm, chunk_t *chunck);

#endif