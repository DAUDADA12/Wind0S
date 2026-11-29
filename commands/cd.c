#include "command.h"
#include "terminal.h"
#include "fs.h"

static void cmd_cd(const char* args){
    if(fs_cd(args)<0) terminal_println("cd: failed");
}

REGISTER_COMMAND("cd", cmd_cd, "Change dir: cd [path]")
