/* ADDRESS: GOLD 0x004550d0 */
int d3_RenderMirroredObject(void)
{
	void* local14;
	char local10;
	unsigned int local8;
	unsigned char* local4;
	unsigned char* local0;
	void* lpMemCpyDest;
	void* lpMemCpySrc;
	unsigned long cbMemCpy;
	unsigned long cbMemCpy2;
	void** v0;
	void* v1;
	void* v2;
	unsigned int v3;
	unsigned int v4;
	unsigned int v5;
	float fval;
	unsigned short fstat;
	void* p1;
	void* p2;
	void* p3;
	unsigned int i;
	int* pInt;
	char* pChar;

	local4 = ((unsigned char**) local0)[0x1cc / 4];
	local14 = local4;
	if (local4) {
		if (local0 != ((void**) 0x633448)[0]) {
			((void(__cdecl*)(void*, unsigned int)) 0x454f60)(local0, *((unsigned int*) local8 + 3));
			local14 = ((unsigned char**) local0)[0x1cc / 4];
			local8 = (unsigned int) local8;
		}
	}
	local8 = (unsigned int) local0;
	p1 = local14;
L_3c6:
	return 1;
}
