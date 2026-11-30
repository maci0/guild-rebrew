#if defined(REBREW_GOLDDE)
#define D3_FONT_PTR 0x65f104
#define D3_VB_PTR 0x65f114
#define D3_LAST_RELEASE_REF 0x1473628
#else
#define D3_FONT_PTR 0x6b5de4
#define D3_VB_PTR 0x6b5df4
#define D3_LAST_RELEASE_REF 0x14ce728
#endif

typedef void (__stdcall* D3_FONT_LOST_FN)(void*);
typedef int (__stdcall* D3_COM_RELEASE_FN)(void*);

/* ADDRESS: GOLDDE 0x00419460 */
void __cdecl d3_InvalidateDeviceResources(void)
{
	void* p;

	p = *(void**) D3_FONT_PTR;
	if (p != 0) {
		((D3_FONT_LOST_FN) ((int*) *(int*) p)[9])(p);
	}
	p = *(void**) D3_VB_PTR;
	if (p != 0) {
		*(int*) D3_LAST_RELEASE_REF = ((D3_COM_RELEASE_FN) ((int*) *(int*) p)[2])(p);
		*(int*) D3_VB_PTR = 0;
	}
}
