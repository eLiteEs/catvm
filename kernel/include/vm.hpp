/*
 * CatVM - Kernel-level Virtual Machine for programming languages.
 * Copyright (C) 2026 Blas Fernández
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 */

#pragma once

#include <stdint.h>
#include "io.hpp"

// Opcodes
#define OP_HALT	 	0x00
#define OP_PUSH	 	0x01
#define OP_ADD	  	0x02
#define OP_SUB	  	0x03
#define OP_MUL	  	0x04
#define OP_DIV	  	0x05
#define OP_MOD	  	0x06
#define OP_NEG	  	0x07
#define OP_AND	  	0x08
#define OP_OR	   	0x09
#define OP_XOR	  	0x0A
#define OP_NOT	  	0x0B
#define OP_SHL	  	0x0C
#define OP_SHR	  	0x0D
#define OP_EQ	   	0x0E
#define OP_NE	   	0x0F
#define OP_LT	   	0x10
#define OP_GT	   	0x11
#define OP_LE	   	0x12
#define OP_GE	   	0x13
#define OP_DUP	  	0x14
#define OP_DROP	 	0x15
#define OP_SWAP	 	0x16
#define OP_OVER	 	0x17
#define OP_ROT	  	0x18
#define OP_PICK		0x19
#define OP_DEPTH	0x1A
#define OP_LOAD	 	0x1B
#define OP_STORE	0x1C
#define OP_LOADB	0x1D
#define OP_STOREB   0x1E
#define OP_LLOAD	0x1F
#define OP_LSTORE   0x20
#define OP_JMP	  	0x21
#define OP_JZ	   	0x22
#define OP_JNZ	  	0x23
#define OP_CALL	 	0x24
#define OP_RET	  	0x25
#define OP_SYSCALL  0x26
#define OP_NOP	  	0x27
#define OP_INB 		0x28
#define OP_OUTB 	0x29

// Syscalls
#define SYS_EXIT	    0
#define SYS_PRINT_INT   1
#define SYS_PRINT_CHAR  2
#define SYS_PRINT_STR   3
#define SYS_READ_CHAR   4
#define SYS_READ_LINE   5
#define SYS_GET_TICKS   6
#define SYS_SLEEP_MS	7
#define SYS_CLEAR	   	8
#define SYS_SET_COLOR   9

struct VM {
	uint8_t* memory;
	uint32_t mem_size;
	uint32_t sp;
	uint32_t fp;
	uint32_t ip;
	int32_t* stack;
	uint32_t stack_size;
	int32_t locals[256];
	int32_t running;
	int32_t exit_code;
};

typedef void (*syscall_handler_t)(struct VM* vm, uint32_t num);

void vm_init(struct VM* vm, uint8_t* mem, uint32_t mem_size,
	     	 int32_t* stack, uint32_t stack_size);
void vm_set_syscall_handler(syscall_handler_t handler);
void vm_run(struct VM* vm, const uint8_t* code, uint32_t code_size);

// Inline helpers for syscall handlers
static inline void vm_push(struct VM* vm, int32_t v) {
	if (vm->sp < vm->stack_size) vm->stack[vm->sp++] = v;
}

static inline int32_t vm_pop(struct VM* vm) {
	if (vm->sp > 0) return vm->stack[--vm->sp];
	return 0;
}

static inline int32_t vm_peek(struct VM* vm) {
	if (vm->sp > 0) return vm->stack[vm->sp - 1];
	return 0;
}
