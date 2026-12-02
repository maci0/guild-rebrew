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
    chunk = floor + 0x13e;
    for (i = 0; i < 8; ++i) {
        for (j = 0; j < 8; ++j, chunk += 0x64) {
            chunk[1] = 0;
            chunk[0] = 0;
            *(int*)(chunk - 0x3e) = 0;
            *(int*)(chunk - 0x4e) = 0;
            if (*(void**)(chunk - 0x46) != 0) {
                m_FreeTracked(*(void**)(chunk - 0x46));
                *(void**)(chunk - 0x46) = 0;
            }
            if (*(void**)(chunk - 0x36) != 0) {
                m_FreeTracked(*(void**)(chunk - 0x36));
                *(void**)(chunk - 0x36) = 0;
            }
            if (*(void**)(chunk - 0x2e) != 0) {
                m_FreeTracked(*(void**)(chunk - 0x2e));
                *(void**)(chunk - 0x2e) = 0;
            }
            if (*(void**)(chunk - 0x22) != 0) {
                m_FreeTracked(*(void**)(chunk - 0x22));
                *(void**)(chunk - 0x22) = 0;
            }
            if (chunk[2] != 0) {
                m_FreeTracked(*(void**)(chunk - 0x2a));
                *(void**)(chunk - 0x2a) = 0;
                m_FreeTracked(*(void**)(chunk - 0x42));
                *(void**)(chunk - 0x42) = 0;
                m_FreeTracked(*(void**)(chunk - 0x32));
                *(void**)(chunk - 0x32) = 0;
            }
        }
    }
}
