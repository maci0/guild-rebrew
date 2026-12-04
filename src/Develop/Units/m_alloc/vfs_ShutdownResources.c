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
// SIZE 0x54

extern char* d2_FileObjTable;
extern int d2_ResourceCacheBytes;
#ifndef REBREW_GOLD
extern int d2_ScreenSurface;
#endif
extern int d2_CurrentFontBank;
extern int d2_BlackTexture;
extern int d2_ZOrderStack;
extern FILE* d2_ResourceFile;
#include "Develop/Units/d2.v1/d2_surface.h"
#include "Develop/Units/d2.v1/d2_capacity.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
extern int d2_DirtyRectBuffers;
extern int d2_RedrawInfo1;
extern int d2_RedrawInfo2;
extern int d2_DirtyRects;
extern int d2_ExcludedShapeNames;
#ifndef REBREW_GOLD
extern int d2_Controls;
#endif
extern int d3_LastReleaseRefCount;

void __cdecl d2_FreeAllSprites(void);
void __cdecl d2_CloseWindow(int a1);
void __cdecl d2_FreeAnimTrackList(void* p);
void __cdecl d2_ReleaseSurface(void* o);
void __cdecl vfs_ResourceShutdownNoop(void);
void __cdecl d2_ReleaseRenderToSurface(void);
#if defined(REBREW_GOLD)
extern void* d2_Controls;
extern void* d2_ScreenSurface;
void __cdecl d2_ClearOverlaySprites(void);
void __cdecl d2_DestroyGuiElement(int id);
void __cdecl d2_DestroySurface(void* o);
void __cdecl d2_FreeSpriteRemapLut(void);
void __cdecl d3_ReleaseSceneResource(void* a1);
#endif

/* Shuts the resource system down: drops the animation tracks, every entry of
 * the file table, the open archive handles and the tracked allocations. */
/* ADDRESS: GOLDTL 0x00465c60 */
/* ADDRESS: GOLDDE 0x00459890 */
/* ADDRESS: GOLD 0x00468a80 */
void __cdecl vfs_ShutdownResources(void)
{
#if defined(REBREW_GOLD)
	int* track;
	int i;
	VfsEntry* entry;
	void* p;
	int sz;

	d2_ClearOverlaySprites();
	i = 0;
	track = (int*) 0xf8f3a0;
	do {
		if (*track == 1) {
			d2_CloseWindow(i);
		}
		track = (int*) ((char*) track + 0x3c4);
		i++;
	} while ((int) track < 0xfa5d20);
	i = 0;
	do {
		d2_DestroyGuiElement(i);
		i++;
	} while (i < 0x2ff);
	for (i = 0; i < 0x800; i++) {
		entry = (VfsEntry*) (d2_FileObjTable + i * 0x54);
		if (entry->data != 0 && entry->size != 0) {
			m_FreeTracked(entry->data);
			sz = entry->size;
			entry->data = 0;
			*(int*) 0x6ed920 -= sz;
		}
	}
	p = *(void**) 0x6ed92c;
	if (p != 0) {
		d2_DestroySurface(p);
		*(void**) 0x6ed92c = 0;
	}
	if (d2_ScreenSurface != 0) {
		d2_DestroySurface(d2_ScreenSurface);
		d2_ScreenSurface = 0;
	}
	p = *(void**) 0x6ed928;
	if (p != 0) {
		d2_DestroySurface(p);
		*(void**) 0x6ed928 = 0;
	}
	p = *(void**) 0x6ed930;
	if (p != 0) {
		d2_DestroySurface(p);
		*(void**) 0x6ed930 = 0;
	}
	d2_FreeSpriteRemapLut();
	p = *(void**) 0x6ed960;
	if (p != 0) {
		d3_ReleaseSceneResource(p);
		*(void**) 0x6ed960 = 0;
	}
	p = *(void**) 0x6ed988;
	if (p != 0) {
		fclose((FILE*) p);
	}
	*(int*) 0x6ed948 = 0;
	*(void**) 0x6ed988 = 0;
	p = *(void**) 0x6ed964;
	if (p != 0) {
		m_FreeTracked(p);
		*(void**) 0x6ed964 = 0;
	}
	if (d2_Controls != 0) {
		m_FreeTracked(d2_Controls);
		d2_Controls = 0;
	}
	if (d2_FileObjTable != 0) {
		m_FreeTracked(d2_FileObjTable);
		d2_FileObjTable = 0;
	}
	p = *(void**) 0x6ed994;
	if (p != 0) {
		m_FreeTracked(p);
		*(void**) 0x6ed994 = 0;
	}
	p = *(void**) 0x6ed998;
	if (p != 0) {
		m_FreeTracked(p);
		*(void**) 0x6ed998 = 0;
	}
	p = *(void**) 0x6ed99c;
	if (p != 0) {
		m_FreeTracked(p);
		*(void**) 0x6ed99c = 0;
	}
	p = *(void**) &d2_DirtyRects;
	if (p != 0) {
		m_FreeTracked(p);
		*(void**) &d2_DirtyRects = 0;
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
