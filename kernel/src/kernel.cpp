#include "Console.h"
#include "io.h"

#include <stdint.h>

#define DISK_SIZE_BYTES (128 * 1024)
#define MAX_FILE_SIZE   2048

#define PIT_CHANNEL0 0x40
#define PIT_COMMAND  0x43
#define PIT_FREQUENCY 1193182

// Colorines
#define VGA_COLOR_BLACK		 0
#define VGA_COLOR_BLUE		  1
#define VGA_COLOR_GREEN		 2
#define VGA_COLOR_CYAN		  3
#define VGA_COLOR_RED		   4
#define VGA_COLOR_MAGENTA	   5
#define VGA_COLOR_BROWN		 6
#define VGA_COLOR_LIGHT_GREY	7
#define VGA_COLOR_DARK_GREY	 8
#define VGA_COLOR_LIGHT_BLUE	9
#define VGA_COLOR_LIGHT_GREEN   10
#define VGA_COLOR_LIGHT_CYAN	11
#define VGA_COLOR_LIGHT_RED	 12
#define VGA_COLOR_LIGHT_MAGENTA 13
#define VGA_COLOR_YELLOW		14
#define VGA_COLOR_WHITE		 15

// Cosas del parrot
uint64_t rdtsc();

void set_cursor(uint8_t row, uint8_t col) {
	uint16_t pos = row * 80 + col;

	outb(0x3D4, 0x0F);
	outb(0x3D5, (uint8_t)(pos & 0xFF));
	outb(0x3D4, 0x0E);
	outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

void pit_init(uint32_t frequency) {
	uint16_t divisor = (uint16_t)(PIT_FREQUENCY / frequency);

	// Enviar comando: canal 0, modo 3 (square wave), acceso low/high
	outb(PIT_COMMAND, 0x36);

	// Enviar divisor en dos partes (low, high)
	outb(PIT_CHANNEL0, (uint8_t)(divisor & 0xFF));	    // Low byte
	outb(PIT_CHANNEL0, (uint8_t)((divisor >> 8) & 0xFF)); // High byte
}

void pit_set_frequency(uint32_t freq) {
	uint16_t divisor = (uint16_t)(PIT_FREQUENCY / freq);
	outb(PIT_COMMAND, 0x36); // canal 0, modo 3 (square wave)
	outb(PIT_CHANNEL0, divisor & 0xFF);	   // low byte
	outb(PIT_CHANNEL0, (divisor >> 8) & 0xFF); // high byte
}

uint64_t g_cycles_per_ms = 0;

void delay_ms(uint32_t ms) {
	uint64_t start = rdtsc();
	uint64_t end = start + g_cycles_per_ms * ms;
	while (rdtsc() < end);
}

uint64_t rdtsc() {
	uint32_t lo, hi;
	__asm__ volatile ("rdtsc" : "=a"(lo), "=d"(hi));
	return ((uint64_t)hi << 32) | lo;
}

void io_wait() {
	outb(0x80, 0);
}

// Espera una interrupción del PIT (método simple sin IDT):
void pit_wait_ticks(uint32_t ticks) {
	for (uint32_t i = 0; i < ticks; ++i) {
		// Canal 0 cuenta hasta 0 → bit 7 del puerto 0x61 se vuelve 1 (Hack)
		while (!(inb(0x61) & 0x20)) {
		    io_wait();
		}
		// Clear bit para esperar siguiente tick
		outb(0x61, inb(0x61) & ~0x20);
	}
}

uint32_t measure_cpu_frequency() {
	pit_init(100); // 100 Hz = 10 ms tick

	uint32_t start = (uint32_t)rdtsc();
	pit_wait_ticks(10);
	uint32_t end = (uint32_t)rdtsc();

	uint32_t cycles = end - start;
	return cycles / 100;
}


int keyboard_key_available() {
	return inb(0x64) & 1;
}

uint8_t keyboard_read_scancode() {
	return inb(0x60);
}


#define CMOS_ADDRESS 0x70
#define CMOS_DATA	0x71

uint8_t read_cmos(uint8_t reg) {
	outb(CMOS_ADDRESS, reg);
	return inb(CMOS_DATA);
}

uint8_t bcd_to_bin(uint8_t val) {
	return (val & 0x0F) + ((val >> 4) * 10);
}

uint8_t getSecond() {
	return bcd_to_bin(read_cmos(0x00));
}

uint8_t getMinute() {
	return bcd_to_bin(read_cmos(0x02));
}

uint8_t getHour() {
	return bcd_to_bin(read_cmos(0x04));
}

uint8_t getDay() {
	return bcd_to_bin(read_cmos(0x07));
}

uint8_t getMonth() {
	return bcd_to_bin(read_cmos(0x08));
}

uint8_t getYear() {
	return bcd_to_bin(read_cmos(0x09)); // Solo últimos dos dígitos
}
const char* get_weekday_name() {
	int day = getDay();
	int month = getMonth();
	int year = getYear() + 2000;
	static const char* weekdays[] = {
		"Sat", "Sun", "Mon", "Tue", "Wed", "Thu", "Fri"
	};

	if (month < 3) {
		month += 12;
		year -= 1;
	}

	int k = year % 100;
	int j = year / 100;

	int h = (day + 13*(month + 1)/5 + k + k/4 + j/4 + 5*j) % 7;

	return weekdays[h];
}


// Funciones útiles para no usar libc
int strcmp(const char* a, const char* b) {
	while (*a && *b) {
			if (*a != *b) {
		    	    return (*a - *b);
			}
			a++;
			b++;
	}
	return (*a - *b);
}

char* substr(const char* str, int start, int length = -1) {
	static char buffer[256]; // Ajusta el tamaño según tus necesidades
	int i = 0;

	if (length == -1) {
		// Copia desde `start` hasta el final del string
		while (str[start + i] != '\0' && i < 255) {
		    buffer[i] = str[start + i];
		    i++;
		}
	} else {
		// Copia desde `start` hasta `start + length`
		while (i < length && str[start + i] != '\0') {
		    buffer[i] = str[start + i];
		    i++;
		}
	}

	buffer[i] = '\0';
	return buffer;
}

void enable_cursor_blink() {
	outb(0x3D4, 0x0A);
	uint8_t val = inb(0x3D5);
	val &= ~(1 << 5); // clear bit 5 = habilitar parpadeo
	outb(0x3D5, val);
}

struct multiboot_info {
	uint32_t flags;
	uint32_t mem_lower;
	uint32_t mem_upper;
	uint32_t boot_device;
	uint32_t cmdline;
	uint32_t mods_count;
	uint32_t mods_addr;
};

struct multiboot_mod {
	uint32_t mod_start;
	uint32_t mod_end;
	uint32_t cmdline;
	uint32_t pad;
};

extern "C" void kmain(uint32_t magic, multiboot_info* mbi) {
	Console::clearScreen();
	pit_init(1000);	
	g_cycles_per_ms = measure_cpu_frequency();
	enable_cursor_blink();
	Console::enable_cursor(0, 15);
	Console::set_cursor(0);

	Console::write("Kernel debloated!");

	if (magic != 0x2BADB002) {
		Console::write("ERR: Invalid multiboot magic");
		while(1){}
	}

	// Verificar que hay módulos
	if (!(mbi->flags & (1 << 3))) {
		Console::write("ERR: No modules loaded");
		while(1){}
	}

	Console::write("Modules: ");
	//Console::write(mbi->mods_count);  // o como imprimas ints
	Console::write("");

	if (mbi->mods_count == 0) {
		Console::write("ERR: No bytecode module");
		while(1){}
	}

	// Leer primer módulo
	multiboot_mod* mod = (multiboot_mod*)mbi->mods_addr;
	uint32_t mod_size = mod->mod_end - mod->mod_start;
	uint8_t* bytecode = (uint8_t*)mod->mod_start;

	Console::write("Bytecode at 0x");
	//Console::write((uint32_t)mod->mod_start);
	Console::write(" size=");
	Console::write((int32_t)mod_size);
	Console::write(" bytes");


	while(1){}
}

