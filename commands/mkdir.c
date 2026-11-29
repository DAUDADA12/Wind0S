#include "command.h"
#include "terminal.h"
#include "fs.h"

static void cmd_mkdir(const char* args){
    if(!args || !*args){ terminal_println("mkdir: missing dir"); return; }
    if(fs_mkdir(args)<0) terminal_println("mkdir: failed");
}

REGISTER_COMMAND("mkdir", cmd_mkdir, "Create dir: mkdir <dir>")
