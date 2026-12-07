#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern char d2_WindowActiveView[];
extern char g_102ce50[];
#include <stdio.h>

typedef struct VfsEntry {
	char name[0x30];
	int offset;
	void* data;
	int size;
	int kind;
	int refs;
	int flags;
	int stamp;
	char pad[8];
} VfsEntry;
/* SIZE 0x54 */

extern char* d2_FileObjTable;
extern int d2_ResourceCacheBytes;
#ifndef REBREW_GOLD
extern int d2_ScreenSurface;
#endif
extern char* d2_CurrentFontBank;
extern int d2_BlackTexture;
extern void** d2_ZOrderStack;
extern FILE* d2_ResourceFile;
#include "Develop/Units/d2.v1/d2_surface.h"
#include "Develop/Units/d2.v1/d2_capacity.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
extern int d2_DirtyRectBuffers;
extern int d2_RedrawInfo1;
extern int d2_RedrawInfo2;
extern void* d2_DirtyRects;
extern int d2_ExcludedShapeNames;
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern int d3_LastReleaseRefCount;

void d2_FreeAllSprites(void);
void d2_CloseWindow(int a1);
void d2_FreeAnimTrackList(void* p);
void d2_ReleaseSurface(void* o);
void vfs_ResourceShutdownNoop(void);
void d2_ReleaseRenderToSurface(void);
#if defined(REBREW_GOLD)
extern char* d2_Controls;
extern int d2_ScreenSurface;
void d2_ClearOverlaySprites(void);
void d2_DestroyGuiElement(int id);
void d2_DestroySurface(void* o);
void d2_FreeSpriteRemapLut(void);
void d3_ReleaseSceneResource(void* a1);
#endif

#if defined(REBREW_GOLD)
extern int g_f8f3a0[];
extern int g_fa5d20[];
extern int g_6ed920;
extern void *g_6ed928;
extern char *g_6ed92c;
extern void *g_6ed930;
extern void *g_6ed960;
extern void *g_6ed988;
extern void *g_6ed994;
extern void *g_6ed998;
extern void *g_6ed99c;
int fcn_005ded3f(void *file);
#endif

/* Shuts the resource system down: drops the animation tracks, every entry of
 * the file table, the open archive handles and the tracked allocations. */
/* ADDRESS: GOLDTL 0x00465c60 */
/* ADDRESS: GOLDDE 0x00459890 */
/* ADDRESS: GOLD 0x00468a80 */
void vfs_ShutdownResources(void)
{
#if defined(REBREW_GOLD)
    int *track;
    int i;
    int offset;
    int bytes;
    VfsEntry *entry;

    d2_ClearOverlaySprites();
    i = 0;
    track = g_f8f3a0;
    do {
        if (*track == 1) {
            d2_CloseWindow(i);
        }
        track += 0xf1;
        ++i;
    } while ((int) track < (int) g_fa5d20);

    i = 0;
    do {
        d2_DestroyGuiElement(i);
        ++i;
    } while (i < 0x2ff);

    for (offset = 0; offset < 0x800; ++offset) {
        entry = &((VfsEntry*) d2_FileObjTable)[offset];
        if (entry->data != 0 && entry->size != 0) {
            m_FreeTracked(entry->data);
            bytes = entry->size;
            entry->data = 0;
            g_6ed920 -= bytes;
        }
    }

    if (g_6ed92c != 0) {
        d2_DestroySurface(g_6ed92c);
        g_6ed92c = 0;
    }
    if (d2_ScreenSurface != 0) {
        d2_DestroySurface((void*) d2_ScreenSurface);
        d2_ScreenSurface = 0;
    }
    if (g_6ed928 != 0) {
        d2_DestroySurface(g_6ed928);
        g_6ed928 = 0;
    }
    if (g_6ed930 != 0) {
        d2_DestroySurface(g_6ed930);
        g_6ed930 = 0;
    }
    d2_FreeSpriteRemapLut();
    if (g_6ed960 != 0) {
        d3_ReleaseSceneResource(g_6ed960);
        g_6ed960 = 0;
    }
    if (g_6ed988 != 0) {
        fcn_005ded3f(g_6ed988);
    }
    d2_CurrentFontBank = 0;
    g_6ed988 = 0;
    if (d2_ZOrderStack != 0) {
        m_FreeTracked((void*) d2_ZOrderStack);
        d2_ZOrderStack = 0;
    }
    if (d2_Controls != 0) {
        m_FreeTracked(d2_Controls);
        d2_Controls = 0;
    }
    if (d2_FileObjTable != 0) {
        m_FreeTracked(d2_FileObjTable);
        d2_FileObjTable = 0;
    }
    if (g_6ed994 != 0) {
        m_FreeTracked(g_6ed994);
        g_6ed994 = 0;
    }
    if (g_6ed998 != 0) {
        m_FreeTracked(g_6ed998);
        g_6ed998 = 0;
    }
    if (g_6ed99c != 0) {
        m_FreeTracked(g_6ed99c);
        g_6ed99c = 0;
    }
    if (d2_DirtyRects != 0) {
        m_FreeTracked((void*) d2_DirtyRects);
        d2_DirtyRects = 0;
    }
#else
	int* track;

	int i;
	int off;
	VfsEntry* entry;
	void* object;

	d2_FreeAllSprites();
	i = 0;
	track = (int*) &d2_WindowActiveView;
	do {
		if (*track == 1) {
			d2_CloseWindow(i);
		}
		track = (int*) ((char*) track + 0x3cc);
		i++;
	} while ((int) track < (int) &g_102ce50);
	i = 0;
	do {
		d2_DestroyElement(i);
		i++;
	} while (i < d2_ELEMENT_CAPACITY - 1);
	for (i = 0; i < 0x800; i++) {
		entry = (VfsEntry*) (d2_FileObjTable + i * 0x54);
		if (entry->data != 0 && entry->size != 0) {
			if (entry->kind < 0x10) {
				d2_FreeAnimTrackList(entry->data);
			} else {
				m_FreeTracked(entry->data);
				entry->data = 0;
			}
			d2_ResourceCacheBytes -= entry->size;
			entry->data = 0;
		}
	}
	if (d2_ScreenSurface != 0) {
		object = *(void**) (d2_ScreenSurface + 0x24);
		d3_LastReleaseRefCount = (*(int (__stdcall**) (void*)) (*(int*) object + 8))(object);
		*(int*) (d2_ScreenSurface + 0x24) = 0;
		d2_ReleaseSurface((void*) d2_ScreenSurface);
		d2_ScreenSurface = 0;
	}
	if (d2_WhiteSurface != 0) {
		d2_ReleaseSurface(d2_WhiteSurface);
		d2_WhiteSurface = 0;
	}
	vfs_ResourceShutdownNoop();
	if (d2_BlackTexture != 0) {
		d3_SafeReleaseSceneResource(d2_BlackTexture);
		d2_BlackTexture = 0;
	}
	if (d2_ResourceFile != 0) {
		fclose(d2_ResourceFile);
	}
	d2_CurrentFontBank = 0;
	d2_ResourceFile = 0;
	if (d2_ZOrderStack != 0) {
		m_FreeTracked((void*) d2_ZOrderStack);
		d2_ZOrderStack = 0;
	}
	if (d2_Controls != 0) {
		m_FreeTracked((void*) d2_Controls);
		d2_Controls = 0;
	}
	if (d2_FileObjTable != 0) {
		m_FreeTracked(d2_FileObjTable);
		d2_FileObjTable = 0;
	}
	if (d2_DirtyRectBuffers != 0) {
		m_FreeTracked((void*) d2_DirtyRectBuffers);
		d2_DirtyRectBuffers = 0;
	}
	if (d2_RedrawInfo1 != 0) {
		m_FreeTracked((void*) d2_RedrawInfo1);
		d2_RedrawInfo1 = 0;
	}
	if (d2_RedrawInfo2 != 0) {
		m_FreeTracked((void*) d2_RedrawInfo2);
		d2_RedrawInfo2 = 0;
	}
	if (d2_DirtyRects != 0) {
		m_FreeTracked((void*) d2_DirtyRects);
		d2_DirtyRects = 0;
	}
	if (d2_ExcludedShapeNames != 0) {
		m_FreeTracked((void*) d2_ExcludedShapeNames);
		d2_ExcludedShapeNames = 0;
	}
	d2_DestroyQuadVertexBuffer();
	d2_ReleaseRenderToSurface();
#endif
}
