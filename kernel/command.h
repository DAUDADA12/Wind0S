#ifndef COMMAND_H
#define COMMAND_H
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*cmd_fn_t)(const char* args);
typedef struct {
    const char* name;
    cmd_fn_t fn;
    const char* help;
} Command;

#define REGISTER_COMMAND(namestr, fn, helpstr) \
    __attribute__((section(".commands"), used)) static Command _reg_##fn = { namestr, fn, helpstr };

/* Convenience macro: when compiled inside a commands/<folder>/ file,
   registers the command as "<folder> <name>". */
#ifdef CMD_NAMESPACE
#define REGISTER_CMD(namestr, fn, helpstr) REGISTER_COMMAND(CMD_NAMESPACE " " namestr, fn, helpstr)
#else
#define REGISTER_CMD(namestr, fn, helpstr) REGISTER_COMMAND(namestr, fn, helpstr)
#endif

extern Command __commands_start;
extern Command __commands_end;

/* Find command by name */
Command* command_find(const char* name);
void command_run(const char* line);
void command_list(void);

#ifdef __cplusplus
}
#endif

#endif
