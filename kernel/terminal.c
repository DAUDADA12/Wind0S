#include "terminal.h"
#include "vga.h"
#include "keyboard.h"
#include "command.h"
#include "string.h"

#define LINE_MAX 256
static char linebuf[LINE_MAX];
static int linelen = 0;
static const char* PROMPT = "Wind0S> ";

void terminal_init(void){
    vga_clear();
    vga_print("Wind0S v0.1\n");
    vga_print("Type 'help' for commands.\n");
    vga_print(PROMPT);
}

void terminal_print(const char* s){ vga_print(s); }
void terminal_println(const char* s){ vga_print(s); vga_putc('\n'); }

void terminal_run(void){
    for(;;){
        char c = keyboard_getchar();
        if(c=='\n'){
            vga_putc('\n');
            linebuf[linelen]=0;
            command_run(linebuf);
            linelen=0;
            vga_print(PROMPT);
        } else if(c=='\b'){
            if(linelen>0){
                linelen--;
                linebuf[linelen]=0;
                vga_putc('\b');
            }
        } else if(c=='\t'){
            // ignore
        } else if(c>=32 && c<127){
            if(linelen < LINE_MAX-1){
                linebuf[linelen++]=c;
                vga_putc(c);
            }
        }
    }
}
