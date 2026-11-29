#ifndef ATA_H
#define ATA_H
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Minimal PIO/LBA28 driver for the primary IDE drive (0x1F0). */
int ata_read_sectors(uint32_t lba, uint8_t count, void* buf);
int ata_write_sectors(uint32_t lba, uint8_t count, const void* buf);

#ifdef __cplusplus
}
#endif

#endif
