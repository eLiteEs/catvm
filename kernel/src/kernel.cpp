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

#include <stdint.h>

#include "Console.hpp"
#include "io.hpp"
#include "vm.hpp"
#include "multiboot.hpp"
#include "syscall.hpp"
#include "osdev.hpp"

extern "C" void kmain(uint32_t magic, multiboot_info* mbi) {
	Console::println("CatVM v0.0.2");

	// Prepare things for the kernel
	Console::clearScreen();
	pit_init(1000);
	Console::enable_cursor_blink();
	Console::enable_cursor(0, 15);
	Console::set_cursor(0);
	
	// Check for multiboot magic number
	if (magic != 0x2BADB002) {
		Console::println("ERR: Invalid multiboot magic");
		while(1){}
	}

	// Check for modules
	if (!(mbi->flags & (1 << 3))) {
		Console::println("ERR: No modules loaded");
		while(1){}
	}

	// Show how many modules have been imported
	Console::write("Modules: ");
	Console::writeInt(mbi->mods_count);
	Console::println("");

	// Show an error if no modules were imported
	if (mbi->mods_count == 0) {
		Console::println("ERR: No bytecode module");
		while(1){}
	}

	// Read first module
	multiboot_mod* mod = (multiboot_mod*)mbi->mods_addr;
	uint32_t mod_size = mod->mod_end - mod->mod_start;
	uint8_t* bytecode = (uint8_t*)mod->mod_start;
	uint8_t* data = (uint8_t*)mod->mod_start;
	uint32_t bytecode_size = mod->mod_end - mod->mod_start;
	
	// /Display information about the module
	Console::write("Bytecode at 0x");
	Console::writeInt((uint32_t)mod->mod_start);
	Console::write(" size=");
	Console::write((int32_t)mod_size);
	Console::println(" bytes");

	Console::println("-------------------------");

	// Run the module in the VM
	struct VM vm;
	static int32_t vm_stack[4096];
	static uint8_t vm_ram[64 * 1024];

	vm_init(&vm, vm_ram, sizeof(vm_ram), vm_stack, 4096);
	vm_set_syscall_handler(catvm_syscall);
	vm_run(&vm, bytecode, bytecode_size);

	while(1){}
}

