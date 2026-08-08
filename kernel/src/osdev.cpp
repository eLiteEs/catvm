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

 #include "osdev.hpp"

#include <stdint.h>

#include "io.hpp"

void pit_init(uint32_t frequency) {
	uint16_t divisor = (uint16_t)(PIT_FREQUENCY / frequency);

	// Send commnad: canal 0, mode 3 (square wave), access low/high
	outb(PIT_COMMAND, 0x36);

	// Send divisors in two parts (low, high)
	outb(PIT_CHANNEL0, (uint8_t)(divisor & 0xFF));		// Low byte
	outb(PIT_CHANNEL0, (uint8_t)((divisor >> 8) & 0xFF)); // High byte
}

void pit_set_frequency(uint32_t freq) {
	uint16_t divisor = (uint16_t)(PIT_FREQUENCY / freq);
	outb(PIT_COMMAND, 0x36); // canal 0, mode 3 (square wave)
	outb(PIT_CHANNEL0, divisor & 0xFF);	   // low byte
	outb(PIT_CHANNEL0, (divisor >> 8) & 0xFF); // high byte
}

uint64_t rdtsc() {
	uint32_t lo, hi;
	__asm__ volatile ("rdtsc" : "=a"(lo), "=d"(hi));
	return ((uint64_t)hi << 32) | lo;
}

void io_wait() {
	outb(0x80, 0);
}

// Wait a PIT interruption
void pit_wait_ticks(uint32_t ticks) {
	for (uint32_t i = 0; i < ticks; ++i) {
		while (!(inb(0x61) & 0x20)) {
			io_wait();
		}
		outb(0x61, inb(0x61) & ~0x20);
	}
}
