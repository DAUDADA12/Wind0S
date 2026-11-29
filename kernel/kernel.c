#include "types.h"
#include "serial.h"
#include "vga.h"
#include "terminal.h"
#include "fs.h"

void kernel_main(void){
    serial_init();
    vga_init();
    fs_init();
    terminal_init();
    terminal_run();
}
