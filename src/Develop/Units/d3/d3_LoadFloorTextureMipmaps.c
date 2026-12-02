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
    int idx;
    int i;
    if (slot < 0) {
        for (idx = 0; floor[0x1a64 + idx * 64] != 0; ++idx) {
        }
    } else {
        idx = slot;
    }
    if (idx >= 8) return -1;
    slot_name = floor + 0x1a64 + idx * 64;
    strcpy(slot_name, "");
    for (i = 0; i < 3; ++i) *(char**)(floor + 0x30 + idx * 4 + i * 32) = 0;
    if (d3_ResolveTexturePath(name) != 0) {
        strncpy(slot_name, name, 64);
        for (i = 0; i < 3; ++i) {
            strcpy(path, name);
            strcat(path, (char*)(0x5ebaa8 + i * 11));
            resolved = d3_ResolveTexturePath(path);
            if (resolved != 0) {
                *(char**)(floor + 0x30 + idx * 4 + i * 32) = (char*)m_alloc(0x4000, "d3_fl:fltx_SourceData");
                vfs_LoadBmpBuffer(resolved, *(char**)(floor + 0x30 + idx * 4 + i * 32), 0, 0x11);
            } else {
                strcat(path, " not found (FloorTexture)!");
            }
        }
        return idx;
    }
    sprintf(path, "Floor-Texture \"%s\" not found!", name);
    return -1;
}
