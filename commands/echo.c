#include "command.h"
#include "terminal.h"

static void cmd_echo(const char* args){
    terminal_println(args);
}

REGISTER_COMMAND("echo", cmd_echo, "Print text: echo <text>")
