#ifndef FS_H
#define FS_H
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define FS_MAX_NAME  32
#define FS_MAX_NODES 32
#define FS_MAX_DATA  512

void fs_init(void);
int  fs_mkdir(const char* name);
int  fs_touch(const char* name);
int  fs_write(const char* name, const char* data);
int  fs_remove(const char* name);
void fs_ls(const char* path);
void fs_cat(const char* name);
int  fs_cd(const char* path);
void fs_pwd(void);

#ifdef __cplusplus
}
#endif

#endif
