#include "command.h"
#include "terminal.h"

static void cmd_version(const char* args){
    (void)args;
    terminal_println("Wind0S v0.1 (terminal OS)");
}

REGISTER_COMMAND("version", cmd_version, "Show OS version")
