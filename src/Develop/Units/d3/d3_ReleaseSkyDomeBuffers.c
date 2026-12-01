#if defined(REBREW_GOLDDE)
#define RELEASE_RESULT_ADDR 0x1473628
#else
#define RELEASE_RESULT_ADDR 0x14ce728
#endif


typedef int (__stdcall* f)(void*);

/* ADDRESS: GOLDDE 0x0044f250 */
void __cdecl d3_ReleaseSkyDomeBuffers(char* p)
{
	void* q;

	if (p == 0) {
		return;
	}
	q = *(void**) (p + 4);
	if (q != 0) {
		*(int*) RELEASE_RESULT_ADDR = ((f) ((int*) *(int*) q)[2])(q);
		*(int*) (p + 4) = 0;
	}
	q = *(void**) p;
	if (q != 0) {
		*(int*) RELEASE_RESULT_ADDR = ((f) ((int*) *(int*) q)[2])(q);
		*(int*) p = 0;
	}
	*(int*) (p + 0xc) = -1;
}
