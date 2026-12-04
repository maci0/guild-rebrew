

typedef void (__stdcall* D3_PRESENT_FN)(void*, int, int, int, int);

extern void * d3_Direct3DDevice8;
#if defined(REBREW_GOLDDE)
#define PRESENT_SURFACE 0x1473630
#else
#define PRESENT_SURFACE 0x14ce730
#endif

/* ADDRESS: GOLDDE 0x00419950 */
void __cdecl d3_PresentFrame(void)
{
	void* obj;

	obj = d3_Direct3DDevice8;
	((D3_PRESENT_FN) ((int*) *(int*) obj)[0xf])(obj, 0, 0, *(int*) PRESENT_SURFACE, 0);
}
