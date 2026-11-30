

typedef int (__stdcall* D3_VB_RELEASE_FN)(void*);

#if defined(REBREW_GOLDDE)
#define VERTEX_BUFFER 0xfe5d9c
#define LAST_RELEASE_COUNT 0x1473628
#else
#define VERTEX_BUFFER 0x104095c
#define LAST_RELEASE_COUNT 0x14ce728
#endif

/* ADDRESS: GOLDDE 0x00447bf0 */
void __cdecl d3_ReleaseVertexBufferPtr(void)
{
	void* p;

	p = *(void**) VERTEX_BUFFER;
	*(int*) LAST_RELEASE_COUNT = ((D3_VB_RELEASE_FN) ((int*) *(int*) p)[2])(p);
	*(int*) VERTEX_BUFFER = 0;
}
