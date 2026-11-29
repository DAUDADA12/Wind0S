#include "command.h"
#include "terminal.h"

static void cmd_status(const char* args) {
    (void)args;
    terminal_println("app status: OK");
}

REGISTER_CMD("status", cmd_status, "Show app status")
