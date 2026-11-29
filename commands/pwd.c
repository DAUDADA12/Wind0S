#include "command.h"
#include "terminal.h"
#include "fs.h"

static void cmd_pwd(const char* args){
    (void)args;
    fs_pwd();
}

REGISTER_COMMAND("pwd", cmd_pwd, "Print working directory")
