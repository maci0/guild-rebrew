

typedef int (__stdcall* D3_VB_RELEASE_FN)(void*);

extern unsigned long d3_LastReleaseRefCount;
#if defined(REBREW_GOLDDE)
#define VERTEX_BUFFER 0xfe5d9c
#else
#define VERTEX_BUFFER 0x104095c
#endif

/* ADDRESS: GOLDDE 0x00447bf0 */
void __cdecl d3_ReleaseVertexBufferPtr(void)
{
	void* p;

	p = *(void**) VERTEX_BUFFER;
	*(int*) &d3_LastReleaseRefCount = ((D3_VB_RELEASE_FN) ((int*) *(int*) p)[2])(p);
	*(int*) VERTEX_BUFFER = 0;
}
