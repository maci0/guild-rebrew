#if defined(REBREW_GOLDDE)
#define RELEASE_RESULT_ADDR 0x1473628
#else
#define RELEASE_RESULT_ADDR 0x14ce728
#endif


typedef int (__stdcall* D3_TEX_RELEASE_FN)(void*);

/* ADDRESS: GOLDDE 0x00451030 */
void __cdecl d3_ReleaseTextureInterface(char* p)
{
	void* q;

	if (p[0] == 0x2a) {
		q = *(void**) (p + 0x50);
		if (q != 0) {
			*(int*) RELEASE_RESULT_ADDR = ((D3_TEX_RELEASE_FN) ((int*) *(int*) q)[2])(q);
			*(int*) (p + 0x50) = 0;
		}
		return;
	}
	q = *(void**) (p + 0x50);
	if (q != 0) {
		*(int*) RELEASE_RESULT_ADDR = ((D3_TEX_RELEASE_FN) ((int*) *(int*) q)[2])(q);
		*(int*) (p + 0x50) = 0;
	}
}
