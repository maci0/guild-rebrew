/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern unsigned long d3_LastReleaseRefCount;

typedef struct {
	int (*f0)(void);
	int (*f1)(void);
	int(__stdcall* release)(void*);
} D3_VBUF_VTBL;
/* SIZE 0xc */

/* ADDRESS: GOLDDETL 0x00416440 */
void d3_ReleaseRenderVertexBuffers(void)
{
	void** p;

	p = (void**) *(int*) &d3_RainVertexBuffer;
	if (p != 0) {
		*(int*) &d3_LastReleaseRefCount = ((D3_VBUF_VTBL*) p[0])->release(p);
		*(int*) &d3_RainVertexBuffer = 0;
	}
	p = (void**) *(int*) &d3_SnowVertexBuffer;
	if (p != 0) {
		*(int*) &d3_LastReleaseRefCount = ((D3_VBUF_VTBL*) p[0])->release(p);
		*(int*) &d3_SnowVertexBuffer = 0;
	}
}
