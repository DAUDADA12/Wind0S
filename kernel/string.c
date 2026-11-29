#include "string.h"

int strlen(const char* s){ int n=0; while(s && s[n]) n++; return n; }

int strcmp(const char* a, const char* b){
    if(!a||!b) return -1;
    while(*a && *a==*b){ a++; b++; }
    return (unsigned char)*a - (unsigned char)*b;
}

char* strcpy(char* d, const char* s){
    char* r=d;
    while((*d++=*s++));
    return r;
}

char* strncpy(char* d, const char* s, int n){
    char* r=d;
    int i=0;
    while(i<n && s[i]){ d[i]=s[i]; i++; }
    while(i<n){ d[i]=0; i++; }
    return r;
}

void memset(void* p, uint8_t v, uint32_t n){
    uint8_t* b=p;
    for(uint32_t i=0;i<n;i++) b[i]=v;
}

void memcpy(void* d, const void* s, uint32_t n){
    uint8_t* dd=d; const uint8_t* ss=s;
    for(uint32_t i=0;i<n;i++) dd[i]=ss[i];
}

/* Splits line in place by spaces; fills argv with pointers; returns argc */
int tokenize(char* line, char** argv, int maxargs){
    int argc=0;
    char* p=line;
    while(*p){
        while(*p==' '||*p=='\t') p++;
        if(!*p) break;
        if(argc>=maxargs) break;
        argv[argc++]=p;
        while(*p && *p!=' ' && *p!='\t') p++;
        if(*p){ *p='\0'; p++; }
    }
    return argc;
}
