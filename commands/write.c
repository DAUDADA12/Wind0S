#include "command.h"
#include "terminal.h"
#include "fs.h"
#include "string.h"

static void cmd_write(const char* args){
    if(!args || !*args){ terminal_println("write: usage write <file> <text>"); return; }
    /* split first token */
    char buf[256];
    int i=0;
    while(args[i] && i<255){ buf[i]=args[i]; i++; }
    buf[i]=0;
    char* p=buf;
    while(*p==' '||*p=='\t') p++;
    char* file=p;
    while(*p && *p!=' ' && *p!='\t') p++;
    char* text=p;
    if(*p){ *p='\0'; p++; }
    while(*p==' '||*p=='\t') p++;
    text=p;
    if(!*file || !*text){ terminal_println("write: usage write <file> <text>"); return; }
    /* ensure file exists */
    if(fs_touch(file)<0){ /* may already exist; ignore */ }
    if(fs_write(file, text)<0) terminal_println("write: failed");
}

REGISTER_COMMAND("write", cmd_write, "Write text: write <file> <text>")
