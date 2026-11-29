#include "command.h"
#include "terminal.h"
#include "fs.h"

static void cmd_cat(const char* args){
    if(!args || !*args){ terminal_println("cat: missing file"); return; }
    fs_cat(args);
}

REGISTER_COMMAND("cat", cmd_cat, "Print file: cat <file>")
