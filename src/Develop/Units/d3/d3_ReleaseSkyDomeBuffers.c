

typedef int (__stdcall* f)(void*);

extern unsigned long d3_LastReleaseRefCount;
/* ADDRESS: GOLDDE 0x0044f250 */
void __cdecl d3_ReleaseSkyDomeBuffers(char* p)
{
	void* q;

	if (p == 0) {
		return;
	}
	q = *(void**) (p + 4);
	if (q != 0) {
		*(int*) &d3_LastReleaseRefCount = ((f) ((int*) *(int*) q)[2])(q);
		*(int*) (p + 4) = 0;
	}
	q = *(void**) p;
	if (q != 0) {
		*(int*) &d3_LastReleaseRefCount = ((f) ((int*) *(int*) q)[2])(q);
		*(int*) p = 0;
	}
	*(int*) (p + 0xc) = -1;
}
