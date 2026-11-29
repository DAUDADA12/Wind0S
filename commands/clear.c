#include "command.h"
#include "terminal.h"
#include "vga.h"

static void cmd_clear(const char* args){
    (void)args;
    vga_clear();
    // reprint prompt handled by terminal? terminal_run prints prompt after command returns? No, terminal_run prints prompt on enter before command? Actually after command_run returns, terminal_run prints PROMPT. Good.
}

REGISTER_COMMAND("clear", cmd_clear, "Clear the screen")
