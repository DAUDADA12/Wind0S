#include "command.h"
#include "terminal.h"
#include "fs.h"

static void cmd_touch(const char* args){
    if(!args || !*args){ terminal_println("touch: missing file"); return; }
    if(fs_touch(args)<0) terminal_println("touch: failed");
}

REGISTER_COMMAND("touch", cmd_touch, "Create file: touch <file>")
