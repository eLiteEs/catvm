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

#include "vm.hpp"

static syscall_handler_t g_syscall = nullptr;

void vm_set_syscall_handler(syscall_handler_t handler) {
	g_syscall = handler;
}

void vm_init(struct VM* vm, uint8_t* mem, uint32_t mem_size,
			 int32_t* stack, uint32_t stack_size) {
	vm->memory = mem;
	vm->mem_size = mem_size;
	vm->stack = stack;
	vm->stack_size = stack_size;
	vm->sp = 0;
	vm->fp = 0;
	vm->ip = 0;
	vm->running = 0;
	vm->exit_code = 0;
	for (int i = 0; i < 256; i++) vm->locals[i] = 0;
}

static inline int32_t read_i32(const uint8_t* code, uint32_t* ip) {
	int32_t v = (int32_t)(code[*ip] | (code[*ip + 1] << 8) |
				          (code[*ip + 2] << 16) | (code[*ip + 3] << 24));
	*ip += 4;
	return v;
}

static inline uint32_t read_u32(const uint8_t* code, uint32_t* ip) {
	uint32_t v = (uint32_t)(code[*ip] | (code[*ip + 1] << 8) |
				            (code[*ip + 2] << 16) | (code[*ip + 3] << 24));
	*ip += 4;
	return v;
}

static inline uint8_t read_u8(const uint8_t* code, uint32_t* ip) {
	return code[(*ip)++];
}

void vm_run(struct VM* vm, const uint8_t* code, uint32_t code_size) {
	vm->running = 1;
	vm->ip = 0;

	while (vm->running && vm->ip < code_size) {
		uint8_t op = code[vm->ip++];
		int32_t a, b, c;

		switch (op) {
			case OP_HALT:
				vm->running = 0;
				break;

			case OP_PUSH:
				vm_push(vm, read_i32(code, &vm->ip));
				break;

			case OP_ADD: b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, a + b); break;
			case OP_SUB: b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, a - b); break;
			case OP_MUL: b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, a * b); break;
			case OP_DIV: b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, b != 0 ? a / b : 0); break;
			case OP_MOD: b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, b != 0 ? a % b : 0); break;
			case OP_NEG: vm_push(vm, -vm_pop(vm)); break;

			case OP_AND: b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, a & b); break;
			case OP_OR:  b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, a | b); break;
			case OP_XOR: b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, a ^ b); break;
			case OP_NOT: vm_push(vm, ~vm_pop(vm)); break;
			case OP_SHL: b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, a << (b & 31)); break;
			case OP_SHR: b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, (uint32_t)a >> (b & 31)); break;

			case OP_EQ: b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, a == b ? 1 : 0); break;
			case OP_NE: b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, a != b ? 1 : 0); break;
			case OP_LT: b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, a < b ? 1 : 0); break;
			case OP_GT: b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, a > b ? 1 : 0); break;
			case OP_LE: b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, a <= b ? 1 : 0); break;
			case OP_GE: b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, a >= b ? 1 : 0); break;

			case OP_DUP:  vm_push(vm, vm_peek(vm)); break;
			case OP_DROP: vm_pop(vm); break;
			case OP_SWAP: b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, b); vm_push(vm, a); break;
			case OP_OVER: vm_push(vm, vm->stack[vm->sp > 1 ? vm->sp - 2 : 0]); break;
			case OP_ROT:  c = vm_pop(vm); b = vm_pop(vm); a = vm_pop(vm); vm_push(vm, b); vm_push(vm, c); vm_push(vm, a); break;
			case OP_PICK: { uint32_t n = (uint32_t)vm_pop(vm); vm_push(vm, n < vm->sp ? vm->stack[vm->sp - 1 - n] : 0); } break;
			case OP_DEPTH: vm_push(vm, (int32_t)vm->sp); break;

			case OP_LOAD: {
				uint32_t addr = (uint32_t)vm_pop(vm);
				if (addr + 3 < vm->mem_size) {
				    int32_t v = (int32_t)(vm->memory[addr] | (vm->memory[addr+1] << 8) |
				                          (vm->memory[addr+2] << 16) | (vm->memory[addr+3] << 24));
				    vm_push(vm, v);
				} else vm_push(vm, 0);
				break;
			}
			case OP_STORE: {
				int32_t v = vm_pop(vm);
				uint32_t addr = (uint32_t)vm_pop(vm);
				if (addr + 3 < vm->mem_size) {
				    vm->memory[addr]   = v & 0xFF;
				    vm->memory[addr+1] = (v >> 8) & 0xFF;
				    vm->memory[addr+2] = (v >> 16) & 0xFF;
				    vm->memory[addr+3] = (v >> 24) & 0xFF;
				}
				break;
			}
			case OP_LOADB: {
				uint32_t addr = (uint32_t)vm_pop(vm);
				vm_push(vm, addr < vm->mem_size ? vm->memory[addr] : 0);
				break;
			}
			case OP_STOREB: {
				int32_t v = vm_pop(vm);
				uint32_t addr = (uint32_t)vm_pop(vm);
				if (addr < vm->mem_size) vm->memory[addr] = v & 0xFF;
				break;
			}

			case OP_LLOAD:  vm_push(vm, vm->locals[read_u8(code, &vm->ip)]); break;
			case OP_LSTORE: vm->locals[read_u8(code, &vm->ip)] = vm_pop(vm); break;

			case OP_JMP:  vm->ip = read_u32(code, &vm->ip); break;
			case OP_JZ:   { uint32_t t = read_u32(code, &vm->ip); if (vm_pop(vm) == 0) vm->ip = t; } break;
			case OP_JNZ:  { uint32_t t = read_u32(code, &vm->ip); if (vm_pop(vm) != 0) vm->ip = t; } break;
			case OP_CALL: { uint32_t t = read_u32(code, &vm->ip); vm_push(vm, (int32_t)vm->ip); vm->ip = t; } break;
			case OP_RET:  vm->ip = (uint32_t)vm_pop(vm); break;

			case OP_SYSCALL:
				if (g_syscall) g_syscall(vm, (uint32_t)read_u8(code, &vm->ip));
				break;

			case OP_NOP:
				break;

			case OP_INB: {
				uint32_t port = (uint32_t)vm_pop(vm);
				vm_push(vm, inb(port));
				break;
			}

			case OP_OUTB: {
				uint32_t value = (uint32_t)vm_pop(vm);
				uint32_t port = (uint32_t)vm_pop(vm);
				outb(port, (uint8_t)value);
				break;
			}

			default:
				vm->running = 0;
				vm->exit_code = -1;
				break;
		}
	}
}

