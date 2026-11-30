

typedef void (__stdcall* D3_PRESENT_FN)(void*, int, int, int, int);

#if defined(REBREW_GOLDDE)
#define RENDER_DEVICE 0x65f100
#define PRESENT_SURFACE 0x1473630
#else
#define RENDER_DEVICE 0x6b5de0
#define PRESENT_SURFACE 0x14ce730
#endif

/* ADDRESS: GOLDDE 0x00419950 */
void __cdecl d3_PresentFrame(void)
{
	void* obj;

	obj = *(void**) RENDER_DEVICE;
	((D3_PRESENT_FN) ((int*) *(int*) obj)[0xf])(obj, 0, 0, *(int*) PRESENT_SURFACE, 0);
}
