# Wind0S Commands

Every file in this folder is compiled into the OS image. Commands are "locked in"
at build time: a user running Wind0S cannot add or change commands; only
editing the source and rebuilding changes them.

## Subcommands / folders

Put files in a subfolder to create a namespaced command:

```
commands/app/status.c
```

```c
#include "command.h"
#include "terminal.h"

static void cmd_status(const char* args) {
    (void)args;
    terminal_println("app status: OK");
}

REGISTER_CMD("status", cmd_status, "Show app status")
```

The build system defines `CMD_NAMESPACE` from the folder name, so
`REGISTER_CMD` registers it as `app status`. Run it with:

```
Wind0S> app status
```

## Adding a command (C)

Create `commands/mycommand.c`:

```c
#include "command.h"
#include "terminal.h"

static void cmd_mycommand(const char* args) {
    terminal_println("Hello from mycommand");
    terminal_print("args: ");
    terminal_println(args);
}

REGISTER_COMMAND("mycommand", cmd_mycommand, "Short description")
```

## Adding a command (C++)

Create `commands/mycommand.cpp`:

```cpp
#include "command.h"
#include "terminal.h"

extern "C" void cmd_mycommand(const char* args) {
    terminal_println("Hello from C++");
    (void)args;
}

REGISTER_COMMAND("mycommand", cmd_mycommand, "Short description")
```

Then run `make` and boot the new `windos.img`.

## Available helpers

## Filesystem commands

The filesystem tree is loaded from `windos.fs.img` at boot and saved back to
it after every change, so files and directories survive reboots. `make run`
attaches that image as a raw IDE drive automatically. Commands are compiled in
like everything else.

| Command | Description |
| --- | --- |
| `ls [path]` | List a directory (defaults to the current directory). |
| `cat <file>` | Print a file's contents. |
| `touch <file>` | Create an empty file. |
| `mkdir <dir>` | Create a directory. |
| `rm <name>` | Remove an empty directory or a file. |
| `write <file> <text>` | Write text to a file, creating it if needed. |
| `cd [path]` | Change directory; `cd` alone goes to root, `cd ..` goes up. |
| `pwd` | Print the current directory. |

Example:

```
Wind0S> mkdir foo
Wind0S> cd foo
Wind0S> write bar.txt hello world
Wind0S> cat bar.txt
hello world
Wind0S> pwd
/foo
Wind0S> cd ..
Wind0S> ls
[d] foo
```

Limits are defined in `kernel/fs.h`: 32 nodes, 32-character names, and
512 bytes of data per file.

## Available helpers

- `terminal_print(const char* s)` / `terminal_println(const char* s)`
- `vga_clear()` (include "vga.h")
- `strcmp`, `strlen`, ... (include "string.h")
- `fs_*` filesystem functions (include "fs.h")
