#ifndef VM_H
#define VM_H

#include <stdint.h>

// Opcodes
#define OP_HALT       0x00
#define OP_PUSH       0x01
#define OP_ADD        0x02
#define OP_SUB        0x03
#define OP_MUL        0x04
#define OP_DIV        0x05
#define OP_PRINT      0x06
#define OP_PRINT_CHAR 0x07
#define OP_DUP        0x08
#define OP_DROP       0x09
#define OP_EQ         0x0A
#define OP_JMP        0x0B
#define OP_JZ         0x0C

void vm_run(const uint8_t* code, uint32_t size);

#endif

