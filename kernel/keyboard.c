#include "keyboard.h"
#include "types.h"

static const char scancode_to_ascii[128] = {
 0,  27, '1','2','3','4','5','6','7','8','9','0','-','=','\b','\t',
 'q','w','e','r','t','y','u','i','o','p','[',']','\n',0,'a','s',
 'd','f','g','h','j','k','l',';','\'','`',0,'\\','z','x','c','v',
 'b','n','m',',','.','/',0, '*',0,' ',0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
};

static const char scancode_shift[128] = {
 0,  27, '!','@','#','$','%','^','&','*','(',')','_','+','\b','\t',
 'Q','W','E','R','T','Y','U','I','O','P','{','}','\n',0,'A','S',
 'D','F','G','H','J','K','L',':','"','~',0,'|','Z','X','C','V',
 'B','N','M','<','>','?',0, '*',0,' ',0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
};

static int shift_pressed = 0;

char keyboard_poll(void){
    uint8_t st;
    __asm__ volatile("inb %1, %0" : "=a"(st) : "Nd"((uint16_t)0x64));
    if(!(st & 1)) return 0;
    uint8_t sc;
    __asm__ volatile("inb %1, %0" : "=a"(sc) : "Nd"((uint16_t)0x60));
    if(sc & 0x80){
        uint8_t code = sc & 0x7F;
        if(code==0x2A || code==0x36) shift_pressed=0;
        return 0;
    }
    if(sc==0x2A || sc==0x36){ shift_pressed=1; return 0; }
    if(sc==0x3A) return 0;
    char c = shift_pressed ? scancode_shift[sc] : scancode_to_ascii[sc];
    return c;
}

int keyboard_has_char(void){
    uint8_t st;
    __asm__ volatile("inb %1, %0" : "=a"(st) : "Nd"((uint16_t)0x64));
    return st & 1;
}

char keyboard_getchar(void){
    char c=0;
    while((c=keyboard_poll())==0){
        __asm__ volatile("pause");
    }
    return c;
}
