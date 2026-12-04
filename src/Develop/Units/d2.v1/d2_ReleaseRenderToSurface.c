typedef int (__stdcall* D2_COM_RELEASE_FN)(void*);

extern unsigned long d3_LastReleaseRefCount;
#if defined(REBREW_GOLDDE)
#define RENDER_TO_SURFACE 0x71b90c
#else
#define RENDER_TO_SURFACE 0x7725ec
#endif

/* ADDRESS: GOLDDE 0x00469240 */
void __cdecl d2_ReleaseRenderToSurface(void)
{
	void* p;

	p = *(void**) RENDER_TO_SURFACE;
	if (p != 0) {
		*(int*) &d3_LastReleaseRefCount = ((D2_COM_RELEASE_FN) ((int*) *(int*) p)[2])(p);
		*(int*) RENDER_TO_SURFACE = 0;
	}
}
