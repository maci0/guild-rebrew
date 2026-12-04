extern unsigned long d3_LastReleaseRefCount;
#if defined(REBREW_GOLDDE)
#define PRIMARY_BUFFER_ADDR 0x65efd4
#define SECONDARY_BUFFER_ADDR 0x65efd8
#else
#define PRIMARY_BUFFER_ADDR 0x6b5cb4
#define SECONDARY_BUFFER_ADDR 0x6b5cb8
#endif


typedef struct {
	int (*f0)(void);
	int (*f1)(void);
	int (__stdcall* release)(void*);
} D3_VBUF_VTBL;
// SIZE 0xc

/* ADDRESS: GOLDDE 0x00416440 */
void __cdecl d3_ReleaseRenderVertexBuffers(void)
{
	void** p;

	p = (void**) *(int*) PRIMARY_BUFFER_ADDR;
	if (p != 0) {
		*(int*) &d3_LastReleaseRefCount = ((D3_VBUF_VTBL*) p[0])->release(p);
		*(int*) PRIMARY_BUFFER_ADDR = 0;
	}
	p = (void**) *(int*) SECONDARY_BUFFER_ADDR;
	if (p != 0) {
		*(int*) &d3_LastReleaseRefCount = ((D3_VBUF_VTBL*) p[0])->release(p);
		*(int*) SECONDARY_BUFFER_ADDR = 0;
	}
}
