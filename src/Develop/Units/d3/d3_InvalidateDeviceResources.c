extern void* d3_LineVertexBuffer;
extern void* d3_OverlayFont;
extern unsigned long d3_LastReleaseRefCount;
#if defined(REBREW_GOLDDETL)
#define D3_FONT_PTR ((int) &d3_OverlayFont)
#define D3_VB_PTR ((int) &d3_LineVertexBuffer)
#else
#define D3_FONT_PTR ((int) &d3_OverlayFont)
#define D3_VB_PTR ((int) &d3_LineVertexBuffer)
#endif

typedef void(__stdcall* D3_FONT_LOST_FN)(void*);
typedef int(__stdcall* D3_COM_RELEASE_FN)(void*);

/* ADDRESS: GOLDDETL 0x00419460 */
void d3_InvalidateDeviceResources(void)
{
	void* p;

	p = *(void**) D3_FONT_PTR;
	if (p != 0) {
		((D3_FONT_LOST_FN) ((int*) *(int*) p)[9])(p);
	}
	p = *(void**) D3_VB_PTR;
	if (p != 0) {
		*(int*) &d3_LastReleaseRefCount = ((D3_COM_RELEASE_FN) ((int*) *(int*) p)[2])(p);
		*(int*) D3_VB_PTR = 0;
	}
}
