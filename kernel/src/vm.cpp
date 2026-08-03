#include "vm.h"
#include "Console.h"

#define STACK_SIZE 1024

static int32_t stack[STACK_SIZE];
static uint32_t sp = 0;

static inline void push(int32_t v) {
    if (sp < STACK_SIZE) stack[sp++] = v;
}

static inline int32_t pop() {
    if (sp > 0) return stack[--sp];
    return 0;
}

static inline int32_t peek() {
    if (sp > 0) return stack[sp - 1];
    return 0;
}

// Leer int32 little-endian del bytecode
static inline int32_t read_i32(const uint8_t* code, uint32_t& ip) {
    int32_t val = (int32_t)(code[ip] | (code[ip+1] << 8) |
                            (code[ip+2] << 16) | (code[ip+3] << 24));
    ip += 4;
    return val;
}

void vm_run(const uint8_t* code, uint32_t size) {
    uint32_t ip = 0;
    int32_t a, b;

    while (ip < size) {
        uint8_t op = code[ip++];

        switch (op) {
            case OP_HALT:
                return;

            case OP_PUSH:
                push(read_i32(code, ip));
                break;

            case OP_ADD:
                b = pop(); a = pop(); push(a + b); break;

            case OP_SUB:
                b = pop(); a = pop(); push(a - b); break;

            case OP_MUL:
                b = pop(); a = pop(); push(a * b); break;

            case OP_DIV:
                b = pop(); a = pop();
                push(b != 0 ? a / b : 0);
                break;

            case OP_PRINT: {
                int32_t val = pop();
                Console::writeInt(val);        // o como imprimas ints
                Console::println("");          // newline
                break;
            }

            case OP_PRINT_CHAR:
                Console::putChar((char)pop());
                break;

            case OP_DUP:
                push(peek());
                break;

            case OP_DROP:
                pop();
                break;

            case OP_EQ:
                b = pop(); a = pop(); push(a == b ? 1 : 0);
                break;

            case OP_JMP:
                ip = (uint32_t)read_i32(code, ip);
                break;

            case OP_JZ: {
                uint32_t target = (uint32_t)read_i32(code, ip);
                if (pop() == 0) ip = target;
                break;
            }

            default:
                Console::println("VM: unknown opcode");
                return;
        }
    }
}

