#ifndef VGA_H
#define VGA_H
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define VGA_WIDTH 80
#define VGA_HEIGHT 25

void vga_init(void);
void vga_clear(void);
void vga_putc(char c);
void vga_print(const char* s);
void vga_set_color(uint8_t fg, uint8_t bg);
int vga_get_x(void);
int vga_get_y(void);
void vga_set_cursor(int x, int y);

#ifdef __cplusplus
}
#endif

#endif
