#ifndef COMMON_H_
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#define WORD_SIZE sizeof(word_t)
#define ADDRESS_SIZE sizeof(address_t)
#define STACK_SIZE (4*1024*WORD_SIZE)
#define STR(x) (#x)
typedef int16_t word_t;
typedef uint16_t address_t;
typedef uint16_t instruction_t;

#endif