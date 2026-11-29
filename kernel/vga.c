#include "vga.h"
#include "types.h"
#include "serial.h"

static volatile uint16_t* const VGA = (volatile uint16_t*)0xB8000;
static uint8_t color = 0x0F;
static int cx = 0, cy = 0;

static void update_hw_cursor(void){
    uint16_t pos = cy * VGA_WIDTH + cx;
    // CRT controller
    __asm__ volatile("outb %0, %1" : : "a"((uint8_t)0x0F), "Nd"((uint16_t)0x3D4));
    __asm__ volatile("outb %0, %1" : : "a"((uint8_t)(pos & 0xFF)), "Nd"((uint16_t)0x3D5));
    __asm__ volatile("outb %0, %1" : : "a"((uint8_t)0x0E), "Nd"((uint16_t)0x3D4));
    __asm__ volatile("outb %0, %1" : : "a"((uint8_t)((pos>>8)&0xFF)), "Nd"((uint16_t)0x3D5));
}

void vga_init(void){
    vga_clear();
}

void vga_clear(void){
    for(int i=0;i<VGA_WIDTH*VGA_HEIGHT;i++){
        VGA[i] = (uint16_t)(' ' | (color<<8));
    }
    cx=0; cy=0;
    update_hw_cursor();
}

void vga_set_color(uint8_t fg, uint8_t bg){
    color = (bg<<4) | (fg & 0x0F);
}

void vga_set_cursor(int x, int y){
    if(x<0) x=0;
    if(x>=VGA_WIDTH) x=VGA_WIDTH-1;
    if(y<0) y=0;
    if(y>=VGA_HEIGHT) y=VGA_HEIGHT-1;
    cx=x; cy=y;
    update_hw_cursor();
}

int vga_get_x(void){ return cx; }
int vga_get_y(void){ return cy; }

static void scroll(void){
    for(int i=0;i<(VGA_HEIGHT-1)*VGA_WIDTH;i++){
        VGA[i]=VGA[i+VGA_WIDTH];
    }
    for(int i=(VGA_HEIGHT-1)*VGA_WIDTH;i<VGA_HEIGHT*VGA_WIDTH;i++){
        VGA[i]=(uint16_t)(' ' | (color<<8));
    }
    if(cy>0) cy--;
}

void vga_putc(char c){
    serial_putc(c);
    if(c=='\n'){
        cx=0; cy++;
        if(cy>=VGA_HEIGHT) scroll();
        update_hw_cursor();
        return;
    }
    if(c=='\r'){
        cx=0;
        update_hw_cursor();
        return;
    }
    if(c=='\t'){
        cx=(cx+8)&~7;
        if(cx>=VGA_WIDTH){ cx=0; cy++; if(cy>=VGA_HEIGHT) scroll(); }
        update_hw_cursor();
        return;
    }
    if(c=='\b'){
        if(cx>0){ cx--; VGA[cy*VGA_WIDTH+cx]=(uint16_t)(' ' | (color<<8)); }
        update_hw_cursor();
        return;
    }
    VGA[cy*VGA_WIDTH+cx] = (uint16_t)(c | (color<<8));
    cx++;
    if(cx>=VGA_WIDTH){ cx=0; cy++; if(cy>=VGA_HEIGHT) scroll(); }
    update_hw_cursor();
}

void vga_print(const char* s){
    while(s && *s) vga_putc(*s++);
}
