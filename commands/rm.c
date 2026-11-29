#include "command.h"
#include "terminal.h"
#include "fs.h"

static void cmd_rm(const char* args){
    if(!args || !*args){ terminal_println("rm: missing name"); return; }
    if(fs_remove(args)<0) terminal_println("rm: failed");
}

REGISTER_COMMAND("rm", cmd_rm, "Remove file/dir: rm <name>")
