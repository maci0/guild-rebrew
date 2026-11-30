typedef int (__stdcall* D2_COM_RELEASE_FN)(void*);

#if defined(REBREW_GOLDDE)
#define RENDER_TO_SURFACE 0x71b90c
#define LAST_RELEASE_COUNT 0x1473628
#else
#define RENDER_TO_SURFACE 0x7725ec
#define LAST_RELEASE_COUNT 0x14ce728
#endif

/* ADDRESS: GOLDDE 0x00469240 */
void __cdecl d2_ReleaseRenderToSurface(void)
{
	void* p;

	p = *(void**) RENDER_TO_SURFACE;
	if (p != 0) {
		*(int*) LAST_RELEASE_COUNT = ((D2_COM_RELEASE_FN) ((int*) *(int*) p)[2])(p);
		*(int*) RENDER_TO_SURFACE = 0;
	}
}
