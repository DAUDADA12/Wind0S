#include "command.h"
#include "terminal.h"

static void cmd_help(const char* args){
    (void)args;
    command_list();
}

REGISTER_COMMAND("help", cmd_help, "List available commands")
