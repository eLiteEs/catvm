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
			//vm_push(vm, (int32_t)Console::getKey());
			break;

		case SYS_READ_LINE: {
			uint32_t max_len = (uint32_t)vm_pop(vm);
			uint32_t buf_addr = (uint32_t)vm_pop(vm);
			// Implement based on your Console::readLine
			// Read into vm->memory starting at buf_addr
			break;
		}

		case SYS_GET_TICKS:
			// vm_push(vm, (int32_t)get_pit_ticks());
			break;

		case SYS_SLEEP_MS: {
			int32_t ms = vm_pop(vm);
			// sleep_ms(ms);
			break;
		}

		case SYS_CLEAR:
			Console::clearScreen();
			break;

		case SYS_SET_COLOR: {
			int32_t bg = vm_pop(vm);
			int32_t fg = vm_pop(vm);
			// Console::setColor(fg, bg);
			break;
		}

		default:
			break;
	}
}
