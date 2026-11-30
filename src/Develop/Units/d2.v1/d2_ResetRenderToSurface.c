

typedef void (__stdcall* f)(void*);

#if defined(REBREW_GOLDDE)
#define RENDER_TO_SURFACE 0x71b90c
#else
#define RENDER_TO_SURFACE 0x7725ec
#endif

/* ADDRESS: GOLDDE 0x00469270 */
void __cdecl d2_ResetRenderToSurface(void)
{
	void* p;

	p = *(void**) RENDER_TO_SURFACE;
	if (p != 0) {
		(*(f) ((int*) *(int*) p)[0x20 / 4])(p);
	}
}
