#include "Console.h"
#include "io.h"
#include "vm.h"

#include <stdint.h>

#define DISK_SIZE_BYTES (128 * 1024)
#define MAX_FILE_SIZE   2048

#define PIT_CHANNEL0 0x40
#define PIT_COMMAND  0x43
#define PIT_FREQUENCY 1193182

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

// Wait a PIT interruption
void pit_wait_ticks(uint32_t ticks) {
	for (uint32_t i = 0; i < ticks; ++i) {
		while (!(inb(0x61) & 0x20)) {
			io_wait();
		}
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

void enable_cursor_blink() {
	outb(0x3D4, 0x0A);
	uint8_t val = inb(0x3D5);
	val &= ~(1 << 5); // clear bit 5 = blinking on
	outb(0x3D5, val);
}

// Multiboot header classes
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
	// Prepare things for the kernel
	pit_init(1000);	
	g_cycles_per_ms = measure_cpu_frequency();
	enable_cursor_blink();
	Console::enable_cursor(0, 15);
	Console::set_cursor(0);

	Console::println("CatVM v0.0.1");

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

	// Display information about the module
	Console::write("Bytecode at 0x");
	Console::writeInt((uint32_t)mod->mod_start);
	Console::write(" size=");
	Console::write((int32_t)mod_size);
	Console::println(" bytes");

	// Run the module in the VM
	Console::println("--- VM START ---");
    	vm_run(data, mod_size);
    	Console::println("\n--- VM HALT ---");

	while(1){}
}

