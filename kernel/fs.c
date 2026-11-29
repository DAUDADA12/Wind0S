#include "fs.h"
#include "string.h"
#include "terminal.h"
#include "ata.h"

/* Persistent image layout. Kept in sync with the FS_SECTORS value in Makefile. */
#define FS_MAGIC          0x31534F57U  /* "WOS1" */
#define FS_VERSION        1U
#define FS_DISK_SECTORS   64
#define FS_DISK_SIZE      (FS_DISK_SECTORS * 512)
#define FS_HEADER_SIZE    32
#define FS_NODE_DISK_SIZE 560

static uint8_t fs_disk_buf[FS_DISK_SIZE];

static void put32(uint8_t* p, uint32_t v){
    p[0] = (uint8_t)(v);
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

static uint32_t get32(const uint8_t* p){
    return (uint32_t)p[0]
         | ((uint32_t)p[1] << 8)
         | ((uint32_t)p[2] << 16)
         | ((uint32_t)p[3] << 24);
}

typedef struct {
    char name[FS_MAX_NAME];
    int is_dir;
    int parent;
    char data[FS_MAX_DATA];
    int size;
    int used;
} FsNode;

static FsNode nodes[FS_MAX_NODES];
static int node_count = 0;
static int cwd = 0;

static int fs_find_child(int parent, const char* name){
    for(int i=0;i<node_count;i++){
        if(nodes[i].used && nodes[i].parent==parent && strcmp(nodes[i].name,name)==0){
            return i;
        }
    }
    return -1;
}

static int fs_resolve(const char* path){
    if(!path || !*path) return cwd;
    int start = (path[0]=='/') ? 0 : cwd;
    /* copy path */
    char buf[128];
    int i=0;
    while(path[i] && i<127){ buf[i]=path[i]; i++; }
    buf[i]=0;

    int cur = start;
    char* p = buf;
    /* skip leading slash */
    while(*p=='/') p++;
    while(*p){
        char* seg = p;
        while(*p && *p!='/') p++;
        if(*p){ *p='\0'; p++; }
        /* skip empty */
        if(*seg=='\0') { while(*p=='/') p++; continue; }
        if(strcmp(seg,".")==0) continue;
        if(strcmp(seg,"..")==0){
            if(nodes[cur].parent>=0) cur=nodes[cur].parent;
            continue;
        }
        int idx = fs_find_child(cur, seg);
        if(idx<0) return -1;
        if(!nodes[idx].is_dir && *p) return -1; /* not dir but more path */
        cur = idx;
        while(*p=='/') p++;
    }
    return cur;
}

static int fs_create_node(const char* path, int is_dir){
    if(!path || !*path) return -1;
    char tmp[128];
    int i=0;
    while(path[i] && i<127){ tmp[i]=path[i]; i++; }
    tmp[i]=0;
    /* remove trailing slashes */
    while(i>1 && tmp[i-1]=='/'){ tmp[--i]='\0'; }

    int last = -1;
    for(int j=0; tmp[j]; j++) if(tmp[j]=='/') last=j;

    int parent;
    char* base;
    if(last < 0){
        parent = cwd;
        base = tmp;
    } else if(last == 0){
        parent = 0;
        tmp[0]='\0';
        base = tmp+1;
    } else {
        tmp[last]='\0';
        parent = fs_resolve(tmp);
        base = tmp+last+1;
    }
    if(parent < 0 || !nodes[parent].is_dir) return -1;
    if(!*base) return -1;
    if(fs_find_child(parent, base) >= 0) return -1; /* exists */
    if(node_count >= FS_MAX_NODES) return -1;

    int idx = node_count++;
    /* init */
    for(int j=0;j<FS_MAX_NAME;j++) nodes[idx].name[j]=0;
    int k=0;
    while(base[k] && k<FS_MAX_NAME-1){ nodes[idx].name[k]=base[k]; k++; }
    nodes[idx].is_dir = is_dir;
    nodes[idx].parent = parent;
    nodes[idx].size = 0;
    nodes[idx].used = 1;
    for(int j=0;j<FS_MAX_DATA;j++) nodes[idx].data[j]=0;
    return idx;
}

static void fs_reset(void){
    memset(nodes, 0, sizeof(nodes));
    nodes[0].name[0]='/'; nodes[0].name[1]=0;
    nodes[0].is_dir = 1;
    nodes[0].parent = -1;
    nodes[0].used = 1;
    node_count = 1;
    cwd = 0;
}

static int fs_save(void){
    memset(fs_disk_buf, 0, FS_DISK_SIZE);
    put32(fs_disk_buf + 0, FS_MAGIC);
    put32(fs_disk_buf + 4, FS_VERSION);
    put32(fs_disk_buf + 8, (uint32_t)node_count);
    put32(fs_disk_buf + 12, (uint32_t)cwd);

    for(int i=0;i<FS_MAX_NODES;i++){
        uint8_t* p = fs_disk_buf + FS_HEADER_SIZE + i * FS_NODE_DISK_SIZE;
        if(i < node_count && nodes[i].used){
            put32(p + 0, 1);
            put32(p + 4, (uint32_t)(nodes[i].is_dir ? 1 : 0));
            put32(p + 8, (uint32_t)nodes[i].parent);
            memcpy(p + 12, nodes[i].name, FS_MAX_NAME);
            put32(p + 44, (uint32_t)nodes[i].size);
            memcpy(p + 48, nodes[i].data, FS_MAX_DATA);
        } else {
            put32(p + 0, 0);
            put32(p + 4, 0);
            put32(p + 8, 0xFFFFFFFFU);
        }
    }
    return ata_write_sectors(0, FS_DISK_SECTORS, fs_disk_buf);
}

static int fs_load(void){
    if(ata_read_sectors(0, FS_DISK_SECTORS, fs_disk_buf) < 0) return -1;
    if(get32(fs_disk_buf) != FS_MAGIC || get32(fs_disk_buf + 4) != FS_VERSION) return -1;

    int count = (int)get32(fs_disk_buf + 8);
    if(count < 1 || count > FS_MAX_NODES) return -1;

    memset(nodes, 0, sizeof(nodes));
    for(int i=0;i<count;i++){
        const uint8_t* p = fs_disk_buf + FS_HEADER_SIZE + i * FS_NODE_DISK_SIZE;
        nodes[i].used = get32(p) ? 1 : 0;
        nodes[i].is_dir = get32(p + 4) ? 1 : 0;
        int parent = (int)get32(p + 8);
        nodes[i].parent = (parent < -1 || parent >= count) ? -1 : parent;
        memcpy(nodes[i].name, p + 12, FS_MAX_NAME);
        nodes[i].name[FS_MAX_NAME - 1] = 0;
        nodes[i].size = (int)get32(p + 44);
        if(nodes[i].size < 0 || nodes[i].size > FS_MAX_DATA) nodes[i].size = FS_MAX_DATA;
        memcpy(nodes[i].data, p + 48, FS_MAX_DATA);
        nodes[i].data[FS_MAX_DATA - 1] = 0;
    }
    node_count = count;
    cwd = 0; /* always boot into the root directory */
    if(!nodes[0].used || !nodes[0].is_dir) return -1;
    return 0;
}

void fs_init(void){
    fs_reset();
    if(fs_load() < 0) fs_reset();
}

int fs_mkdir(const char* name){
    int idx = fs_create_node(name, 1);
    if(idx >= 0) fs_save();
    return idx;
}

int fs_touch(const char* name){
    int idx = fs_create_node(name, 0);
    if(idx >= 0) fs_save();
    return idx;
}

int fs_write(const char* name, const char* data){
    int idx = fs_resolve(name);
    if(idx < 0 || nodes[idx].is_dir) return -1;
    int i=0;
    while(data && data[i] && i<FS_MAX_DATA-1){ nodes[idx].data[i]=data[i]; i++; }
    nodes[idx].data[i]=0;
    nodes[idx].size = i;
    if(fs_save() < 0) return -1;
    return 0;
}

int fs_remove(const char* name){
    int idx = fs_resolve(name);
    if(idx <= 0) return -1; /* can't remove root */
    /* if dir, ensure empty */
    if(nodes[idx].is_dir){
        for(int i=0;i<node_count;i++){
            if(nodes[i].used && nodes[i].parent==idx) return -1;
        }
    }
    nodes[idx].used = 0;
    nodes[idx].name[0]=0;
    if(fs_save() < 0) return -1;
    return 0;
}

void fs_cat(const char* name){
    int idx = fs_resolve(name);
    if(idx < 0){ terminal_println("cat: not found"); return; }
    if(nodes[idx].is_dir){ terminal_println("cat: is a directory"); return; }
    if(nodes[idx].size==0){ terminal_println(""); return; }
    terminal_println(nodes[idx].data);
}

void fs_ls(const char* path){
    int dir = (path && *path) ? fs_resolve(path) : cwd;
    if(dir < 0 || !nodes[dir].is_dir){ terminal_println("ls: not a directory"); return; }
    int found = 0;
    for(int i=0;i<node_count;i++){
        if(nodes[i].used && nodes[i].parent==dir){
            terminal_print(nodes[i].is_dir ? "[d] " : "[f] ");
            terminal_println(nodes[i].name);
            found = 1;
        }
    }
    if(!found) terminal_println("(empty)");
}

int fs_cd(const char* path){
    if(!path || !*path){ cwd = 0; return 0; }
    int idx = fs_resolve(path);
    if(idx < 0 || !nodes[idx].is_dir) return -1;
    cwd = idx;
    return 0;
}

void fs_pwd(void){
    int depth=0;
    int chain[32];
    int cur = cwd;
    while(cur >= 0){ chain[depth++]=cur; if(nodes[cur].parent<0) break; cur=nodes[cur].parent; }
    /* print from root down */
    terminal_print("/");
    /* if cwd is root, done */
    if(cwd==0){ terminal_println(""); return; }
    /* collect names in reverse */
    /* chain[depth-1] is root, chain[0] is cwd */
    for(int i=depth-2;i>=0;i--){
        terminal_print(nodes[chain[i]].name);
        if(i>0) terminal_print("/");
    }
    terminal_println("");
}
