#include "serial.h"
#include "types.h"

static inline void outb(uint16_t port, uint8_t val){
    __asm__ volatile("outb %0, %1" : : "a"(val), "Nd"(port));
}
static inline uint8_t inb(uint16_t port){
    uint8_t r;
    __asm__ volatile("inb %1, %0" : "=a"(r) : "Nd"(port));
    return r;
}

void serial_init(void){
    outb(0x3F9, 0x00);
    outb(0x3FB, 0x80);
    outb(0x3F8, 0x0C);
    outb(0x3F9, 0x00);
    outb(0x3FB, 0x03);
    outb(0x3FC, 0x03);
}

void serial_putc(char c){
    while(!(inb(0x3FD) & 0x20)) {}
    outb(0x3F8, (uint8_t)c);
    if(c=='\n') serial_putc('\r');
}

void serial_print(const char* s){
    while(s && *s) serial_putc(*s++);
}
