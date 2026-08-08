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

// Estructura para una entrada de la IDT (interrupt gate)
struct IDTEntry {
    uint16_t offset_low;   // bits 0–15 de la dirección del handler
    uint16_t selector;     // selector de segmento de código (p.ej. 0x08)
    uint8_t  zero;         // debe ser cero
    uint8_t  flags;        // tipo y atributos (p.e. 0x8E)
    uint16_t offset_high;  // bits 16–31 de la dirección
} __attribute__((packed));

// Puntero que usa la instrucción lidt
struct IDTPtr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

// Carga la IDT usando lidt(ptr)
extern "C" void load_idt(uint32_t idt_ptr_address);

/**
 * Instalación de una entrada de interrupción en el vector 'num'.
 *  - num: número de vector (0–255)
 *  - base: dirección de la función handler
 *  - sel: selector de segmento de código (0x08)
 *  - flags: atributos (0x8E para interrupt gate)
 */
void set_idt_gate(uint8_t num, uint32_t base, uint16_t sel, uint8_t flags);
