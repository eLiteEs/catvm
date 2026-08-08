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

; io.asm — 32 bit version

global inb
global outb

; uint8_t inb(uint16_t port)
; Input: port in [esp + 4]
; Output: al

inb:
    push ebp
    mov ebp, esp
    mov dx, [ebp + 8]
    in al, dx
    pop ebp
    ret

; void outb(uint16_t port, uint8_t val)
; Input: value in [esp + 8], port in [esp + 4]

outb:
    push ebp
    mov ebp, esp
    mov dx, [ebp + 8]
    mov al, [ebp + 12]
    out dx, al
    pop ebp
    ret

