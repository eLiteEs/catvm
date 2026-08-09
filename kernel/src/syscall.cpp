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

#include "syscall.h"

#include <stdint.h>

#include "Console.hpp"
#include "vm.hpp"
#include "io.hpp"

void catvm_syscall(struct VM* vm, uint32_t num) {
	switch (num) {
		case SYS_EXIT:
			vm->running = 0;
			vm->exit_code = vm_pop(vm);
			break;

		case SYS_PRINT_INT: {
			int32_t v = vm_pop(vm);
			Console::writeInt(v);
			Console::println("");
			break;
		}

		case SYS_PRINT_CHAR:
			Console::putChar((char)vm_pop(vm));
			break;

		case SYS_PRINT_STR: {
			uint32_t addr = (uint32_t)vm_pop(vm);
			while (addr < vm->mem_size && vm->memory[addr] != 0) {
				Console::putChar((char)vm->memory[addr++]);
			}
			break;
		}

		case SYS_READ_CHAR:
			vm_push(vm, (int32_t)getKey());
			break;

		case SYS_READ_LINE: {
			uint32_t max_len = (uint32_t)vm_pop(vm);
			uint32_t buf_addr = (uint32_t)vm_pop(vm);
			
			if (buf_addr >= vm->mem_size || max_len == 0) {
				vm_push(vm, 0);
				break;
			}
			
			if (buf_addr + max_len > vm->mem_size) {
				max_len = vm->mem_size - buf_addr;
			}
			
			char temp_buffer[256];
			uint32_t temp_len = max_len > sizeof(temp_buffer) - 1 ? 
								sizeof(temp_buffer) - 1 : max_len;
			
			int result_len = Console::readLineBuf(temp_buffer, temp_len);
			
			if (result_len > 0) {
				for (uint32_t i = 0; i < (uint32_t)result_len && i < max_len - 1; ++i) {
					vm->memory[buf_addr + i] = (uint8_t)temp_buffer[i];
				}
				vm->memory[buf_addr + result_len] = '\0';
				vm_push(vm, result_len);
			} else {
				vm_push(vm, 0);
			}
			break;
		}

		case SYS_SLEEP_MS: {
			int32_t ms = vm_pop(vm);
			//sleep_ms(ms);
			break;
		}

		case SYS_CLEAR:
			Console::clearScreen();
			break;

		case SYS_SET_COLOR: {
			int32_t fg = vm_pop(vm);
			Console::setColor(fg);
			break;
		}

		default:
			break;
	}
}
