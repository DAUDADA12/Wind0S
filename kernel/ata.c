#include "ata.h"

#define ATA_DATA        0x1F0
#define ATA_SECTOR_COUNT 0x1F2
#define ATA_LBA_LO      0x1F3
#define ATA_LBA_MID     0x1F4
#define ATA_LBA_HI      0x1F5
#define ATA_DRIVE       0x1F6
#define ATA_STATUS      0x1F7
#define ATA_COMMAND     0x1F7

#define ATA_SR_ERR      0x01
#define ATA_SR_DRQ      0x08
#define ATA_SR_DF       0x20
#define ATA_SR_BSY      0x80

static inline void outb(uint16_t port, uint8_t val){
    __asm__ volatile("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline uint8_t inb(uint16_t port){
    uint8_t r;
    __asm__ volatile("inb %1, %0" : "=a"(r) : "Nd"(port));
    return r;
}

static inline void outsw(uint16_t port, const void* buf, int words){
    const void* src = buf;
    int count = words;
    __asm__ volatile("cld\n\trep outsw"
                     : "+S"(src), "+c"(count)
                     : "d"(port)
                     : "memory");
}

static inline void insw(uint16_t port, void* buf, int words){
    void* dst = buf;
    int count = words;
    __asm__ volatile("cld\n\trep insw"
                     : "+D"(dst), "+c"(count)
                     : "d"(port)
                     : "memory");
}

static void ata_select(uint32_t lba){
    outb(ATA_DRIVE, (uint8_t)(0xE0 | ((lba >> 24) & 0x0F)));
    outb(ATA_SECTOR_COUNT, 1);
    outb(ATA_LBA_LO, (uint8_t)(lba & 0xFF));
    outb(ATA_LBA_MID, (uint8_t)((lba >> 8) & 0xFF));
    outb(ATA_LBA_HI, (uint8_t)((lba >> 16) & 0xFF));
    /* Small drive-select settling delay. */
    for(int i=0;i<4;i++) inb(ATA_STATUS);
}

/* Wait until BSY is clear. If want_drq is set, also wait for DRQ. */
static int ata_poll(int want_drq){
    for(int i=0;i<2000000;i++){
        uint8_t s = inb(ATA_STATUS);
        if(s & ATA_SR_BSY) continue;
        if(s & (ATA_SR_ERR | ATA_SR_DF)) return -1;
        if(!want_drq || (s & ATA_SR_DRQ)) return 0;
    }
    return -1;
}

static int ata_ready(void){
    /* 0xFF on an unattached bus is the common floating-bus reading. */
    return inb(ATA_STATUS) == 0xFF ? -1 : 0;
}

int ata_read_sectors(uint32_t lba, uint8_t count, void* buf){
    if(ata_ready() < 0) return -1;
    uint8_t* p = (uint8_t*)buf;
    for(uint8_t i=0;i<count;i++){
        ata_select(lba + i);
        outb(ATA_COMMAND, 0x20);          /* read sectors with PIO */
        if(ata_poll(1) < 0) return -1;
        insw(ATA_DATA, p, 256);
        p += 512;
        if(ata_poll(0) < 0) return -1;
    }
    return 0;
}

int ata_write_sectors(uint32_t lba, uint8_t count, const void* buf){
    if(ata_ready() < 0) return -1;
    const uint8_t* p = (const uint8_t*)buf;
    for(uint8_t i=0;i<count;i++){
        ata_select(lba + i);
        outb(ATA_COMMAND, 0x30);          /* write sectors with PIO */
        if(ata_poll(1) < 0) return -1;
        outsw(ATA_DATA, p, 256);
        p += 512;
        if(ata_poll(0) < 0) return -1;
    }
    return 0;
}
