;
; CatVM - Kernel-level Virtual Machine for programming languages.
; Copyright (C) 2026 Blas Fernández
;
; This program is free software: you can redistribute it and/or modify
; it under the terms of the GNU General Public License as published by
; the Free Software Foundation, either version 3 of the License, or
; (at your option) any later version.
;
; This program is distributed in the hope that it will be useful,
; but WITHOUT ANY WARRANTY; without even the implied warranty of
; MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
; GNU General Public License for more details.
;
; You should have received a copy of the GNU General Public License
; along with this program.  If not, see <https://www.gnu.org/licenses/>.
;

[bits 32]
section .multiboot
align 4
multiboot_header:
    dd 0x1BADB002
    dd 0x00
    dd - (0x1BADB002 + 0x00)

section .text
global _start
extern kmain

_start:
    push ebx        ; arg2: mbi
    push eax        ; arg1: magic
    call kmain
    add esp, 8

.halt:
    jmp .halt
