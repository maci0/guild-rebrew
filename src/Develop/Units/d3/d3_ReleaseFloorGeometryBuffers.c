#include "Develop/Units/m_alloc/m_alloc.h"

/* Inferred: release masks and the raw geometry owned by the 64 Gold chunks. */
/* ADDRESS: GOLD 0x00441db0 */
void __cdecl d3_ReleaseFloorGeometryBuffers(char* floor)
{
    char* chunk;
    void** mip;
    int i, j;
    if (*(void**)(floor + 0x1c) != 0) {
        m_FreeTracked(*(void**)(floor + 0x1c));
        *(void**)(floor + 0x1c) = 0;
    }
    mip = (void**)(floor + 0x24);
    for (i = 0; i < 3; ++i, ++mip) {
        if (*mip != 0) {
            m_FreeTracked(*mip);
            *mip = 0;
        }
    }
    chunk = floor + 0xe0;
    for (i = 0; i < 8; ++i) {
        for (j = 0; j < 8; ++j, chunk += 0x64) {
            chunk[0x5f] = 0;
            chunk[0x5e] = 0;
            *(int*)(chunk + 0x20) = 0;
            *(int*)(chunk + 0x10) = 0;
            if (*(void**)(chunk + 0x18) != 0) {
                m_FreeTracked(*(void**)(chunk + 0x18));
                *(void**)(chunk + 0x18) = 0;
            }
            if (*(void**)(chunk + 0x28) != 0) {
                m_FreeTracked(*(void**)(chunk + 0x28));
                *(void**)(chunk + 0x28) = 0;
            }
            if (*(void**)(chunk + 0x30) != 0) {
                m_FreeTracked(*(void**)(chunk + 0x30));
                *(void**)(chunk + 0x30) = 0;
            }
            if (*(void**)(chunk + 0x3c) != 0) {
                m_FreeTracked(*(void**)(chunk + 0x3c));
                *(void**)(chunk + 0x3c) = 0;
            }
            if (chunk[0x60] != 0) {
                m_FreeTracked(*(void**)(chunk + 0x34));
                *(void**)(chunk + 0x34) = 0;
                m_FreeTracked(*(void**)(chunk + 0x1c));
                *(void**)(chunk + 0x1c) = 0;
                m_FreeTracked(*(void**)(chunk + 0x2c));
                *(void**)(chunk + 0x2c) = 0;
            }
        }
    }
}
