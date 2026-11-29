#include "command.h"
#include "string.h"
#include "terminal.h"

Command* command_find(const char* name){
    Command* c = &__commands_start;
    while(c < &__commands_end){
        if(strcmp(c->name, name)==0) return c;
        c++;
    }
    return 0;
}

void command_list(void){
    Command* c = &__commands_start;
    terminal_println("Available commands:");
    while(c < &__commands_end){
        terminal_print("  ");
        terminal_print(c->name);
        terminal_print(" - ");
        terminal_println(c->help ? c->help : "");
        c++;
    }
}

void command_run(const char* line){
    char buf[256];
    int i=0;
    while(line[i] && i<255){ buf[i]=line[i]; i++; }
    buf[i]=0;

    char* p = buf;
    while(*p==' '||*p=='\t') p++;
    if(!*p) return;
    char* first = p;
    while(*p && *p!=' ' && *p!='\t') p++;
    char* rest = p;
    if(*p){ *p='\0'; p++; }
    while(*p==' '||*p=='\t') p++;
    rest = p;

    Command* c = command_find(first);
    char* args = rest;
    if(!c && *rest){
        static char key[256];
        int i=0;
        while(first[i] && i<127){ key[i]=first[i]; i++; }
        key[i]=' '; i++;
        char* r=rest;
        while(*r && *r!=' ' && *r!='\t' && i<254){ key[i++]=*r++; }
        key[i]=0;
        c = command_find(key);
        if(c){
            char* q = rest;
            while(*q && *q!=' ' && *q!='\t') q++;
            while(*q==' '||*q=='\t') q++;
            args = q;
        }
    }
    if(!c){
        terminal_print("Unknown command: ");
        terminal_println(first);
        terminal_println("Type 'help' for list.");
        return;
    }
    c->fn(args);
}
