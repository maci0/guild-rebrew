#include <stdio.h>
#include <string.h>
#include "Develop/Units/m_alloc/m_alloc.h"
/* Gold 44217a..4421a0 uses the resolver's result as a pathname pointer. */
char* __cdecl d3_ResolveTexturePath(char* name);
char __cdecl vfs_LoadBmpBuffer(const char* name, char* pixels, char* palette, int flags);

/* Inferred: load base/_high_1/_high_2 source bitmaps for a Gold floor slot. */
/* ADDRESS: GOLD 0x00442080 */
int __cdecl d3_LoadFloorTextureMipmaps(char* floor, char* name, int slot)
{
    char path[256];
    char *slot_name, *resolved;
    char** mip;
    int i;
    if (slot < 0) {
        for (slot = 0; floor[0x1a64 + slot*64] != 0; ++slot) {
        }
    }
    if (slot >= 8) return -1;
    slot_name = floor + 0x1a64 + slot*64;
    slot_name[0] = *(char*)0x631090;
    mip = (char**)(floor + 0x30 + slot*4);
    for (i = 0; i < 3; ++i) mip[i*8] = 0;
    if (d3_ResolveTexturePath(name) == 0) {
        sprintf(path, (char*)0x5fbb74, name);
        return -1;
    }
    strncpy(slot_name, name, 64);
    for (i = 0; i < 3; ++i) {
        strcpy(path, name);
        strcat(path, (char*)(0x5ebaa8 + i*11));
        resolved = d3_ResolveTexturePath(path);
        if (resolved != 0) {
            mip[i*8] = (char*)m_alloc(0x4000, (char*)0x5fbbb0);
            vfs_LoadBmpBuffer(resolved, mip[i*8], 0, 0x11);
        } else {
            strcat(path, (char*)0x5fbb94);
        }
    }
    return slot;
}
