#ifndef D2_SURFACE_RECORD_H
#define D2_SURFACE_RECORD_H

#include "Develop/Units/d2.v1/gfx_surface.h"

/* T&L shape-bank textures use the GFX surface allocation. */
typedef GFX_SURFACE D2_SURFACE_RECORD;

#ifndef REBREW_GOLD
typedef char D2_SURFACE_RECORD_size_check[(sizeof(D2_SURFACE_RECORD) == 0x5c) ? 1 : -1];
#endif

#endif
