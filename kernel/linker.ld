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

ENTRY(_start)

SECTIONS {
    . = 1M;

    .text : {
        *(.multiboot)
        *(.text*)
        *(.iplt*)       /* Algunas versiones de g++ agregan esto */
        *(.eh_frame)    /* Mismo caso, necesario para algunos entornos */
        *(.rel.dyn)     /* A veces aparece, lo metemos por seguridad */
    } :text

    .rodata : {
        *(.rodata*)
    } :text

    .data : {
        *(.data*)
        *(.got*)
        *(.got.plt*)
        *(.igot.plt*)
    } :data

    .bss : {
        *(.bss*)
    } :nobits
}

PHDRS {
    text PT_LOAD FLAGS(5);  /* R + X == 0x1 | 0x4 = 0x5 */
    data PT_LOAD FLAGS(6);  /* R + W == 0x2 | 0x4 = 0x6 */
    nobits PT_LOAD FLAGS(6);
}

