#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern unsigned long d3_LastReleaseRefCount;
typedef struct {
	int (*f0)(void);
	int (*f1)(void);
	int(__stdcall* release)(void*);
} D3_RENDER_CTX_VTBL;
/* SIZE 0xc */

/* ADDRESS: GOLDTL 0x0043bcf0 */
/* ADDRESS: GOLDDETL 0x004349b0 */
void d3_ReleaseRenderDeviceContext(D3_FLOOR_TL* a)
{
	char* e;
	char* q;
	char* s;
	int* p;
	int i;
	int j;
	int k;

	for (i = 0; i < 8; i++) {
		if (*(int*) (((int) a) + 0x30 + i * 4) != 0) {
			d3_ReleaseTexture(*(int*) (((int) a) + 0x30 + i * 4));
		}
	}
	q = (char*) a + 0x258;
	for (i = 0; i < 8; i++) {
		e = q;
		for (j = 0; j < 8; j++) {
			if (e[4] != 0) {
				m_FreeTracked((void*) *(int*) e);
				*(int*) e = 0;
				m_FreeTracked((void*) *(int*) (e - 4));
				*(int*) (e - 4) = 0;
				p = (int*) *(int*) (e - 0x18);
				if (p != 0) {
					d3_LastReleaseRefCount = ((D3_RENDER_CTX_VTBL*) *p)->release(p);
					*(int*) (e - 0x18) = 0;
				}
				p = (int*) *(int*) (e - 0x14);
				if (p != 0) {
					d3_LastReleaseRefCount = ((D3_RENDER_CTX_VTBL*) *p)->release(p);
					*(int*) (e - 0x14) = 0;
				}
			}
			s = e - 0x1a0;
			for (k = 0; k < 8; k++) {
				p = (int*) *(int*) (s - 4);
				if (p != 0) {
					d3_LastReleaseRefCount = ((D3_RENDER_CTX_VTBL*) *p)->release(p);
					*(int*) (s - 4) = 0;
				}
				p = (int*) *(int*) s;
				if (p != 0) {
					d3_LastReleaseRefCount = ((D3_RENDER_CTX_VTBL*) *p)->release(p);
					*(int*) s = 0;
				}
				if (*(int*) (s - 0x14) != 0) {
					m_FreeTracked((void*) *(int*) (s - 0x14));
					*(int*) (s - 0x14) = 0;
				}
				if (*(int*) (s - 0x10) != 0) {
					m_FreeTracked((void*) *(int*) (s - 0x10));
					*(int*) (s - 0x10) = 0;
				}
				if (*(int*) (s - 0xc) != 0) {
					m_FreeTracked((void*) *(int*) (s - 0xc));
					*(int*) (s - 0xc) = 0;
				}
				if (*(int*) (s - 8) != 0) {
					m_FreeTracked((void*) *(int*) (s - 8));
					*(int*) (s - 8) = 0;
				}
				if (*(int*) (s - 0x18) != 0) {
					m_FreeTracked((void*) *(int*) (s - 0x18));
					*(int*) (s - 0x18) = 0;
				}
				s += 0x34;
			}
			e += 0x1f4;
		}
		q = e;
	}
	if (a->heightMap.s32 != 0) {
		m_FreeTracked((void*) a->heightMap.s32);
		a->heightMap.s32 = 0;
	}
	if (a->textureMap.s32 != 0) {
		m_FreeTracked((void*) a->textureMap.s32);
		a->textureMap.s32 = 0;
	}
	if (a->waterHeightMap.s32 != 0) {
		m_FreeTracked((void*) a->waterHeightMap.s32);
		a->waterHeightMap.s32 = 0;
	}
	if (a->lightMask != 0) {
		m_FreeTracked((void*) a->lightMask);
		a->lightMask = 0;
	}
	if (a->textureCoords != 0) {
		m_FreeTracked(a->textureCoords);
		a->textureCoords = 0;
	}
	if (a->waterRegions != 0) {
		for (i = 0; i < a->waterRegionCount; i++) {
			d3_ReleaseTexture(*(int*) (a->waterRegions + i * 0x158));
		}
		m_FreeTracked((void*) a->waterRegions);
		a->waterRegions = 0;
	}
	for (i = 0; i < 3; i++) {
		if (*(int*) (((int) a) + 0x24 + i * 4) != 0) {
			m_FreeTracked((void*) *(int*) (((int) a) + 0x24 + i * 4));
			*(int*) (((int) a) + 0x24 + i * 4) = 0;
		}
	}
	m_FreeTracked((void*) a);
}
