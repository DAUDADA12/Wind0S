#include "command.h"
#include "terminal.h"

static void cmd_reboot(const char* args){
    (void)args;
    terminal_println("Rebooting...");
    unsigned char good = 0x02;
    while (good & 0x02){
        __asm__ volatile("inb $0x64, %0" : "=a"(good));
    }
    __asm__ volatile("outb %0, $0x64" : : "a"((unsigned char)0xFE));
}

REGISTER_COMMAND("reboot", cmd_reboot, "Reboot the machine")
