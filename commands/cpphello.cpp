#include "command.h"
#include "terminal.h"

extern "C" void cmd_cpphello(const char* args){
    terminal_print("Hello from C++ command! args: ");
    terminal_println(args);
}

REGISTER_COMMAND("cpphello", cmd_cpphello, "Demo C++ command")
