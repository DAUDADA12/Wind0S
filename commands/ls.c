#include "command.h"
#include "terminal.h"
#include "fs.h"

static void cmd_ls(const char* args){
    fs_ls(args);
}

REGISTER_COMMAND("ls", cmd_ls, "List directory: ls [path]")
