int __cdecl sprintf(char* buf, const char* fmt, ...);

int __cdecl d2_DrawShapeFrameDispatch(int x, int y, void* surf, void* bank, unsigned int frameIdx)
{
	int savedPitch;
	int entry;
	char kind;
	char buf[128];

	savedPitch = *(int*) 0x5fed64;
	if (bank == 0) {
		return 0;
	}
	if (*(unsigned short*) ((char*) bank + 0x2a) < (unsigned short) (frameIdx & 0xff)) {
		sprintf(buf, (const char*) 0x5feea8, (char*) bank + 10);
		return 0;
	}
	entry = *(int*) ((char*) bank + (frameIdx & 0xff) * 4 + 0x45) + (int) bank;
	if (*(int*) 0xf8a630 != 0) {
		return 1;
	}
	*(int*) 0x5fed64 = ((int*) surf)[4];
	kind = *(char*) (entry + 0xc);
	if (kind == 0) {
		return 0;
	}
	if (kind == 1) {
		((void (__cdecl*)(int, int, void*, int)) 0x47b8f0)(x, y, surf, entry);
		return 1;
	}
	if (kind == 2) {
		return 1;
	}
	*(int*) 0x5fed64 = savedPitch;
	return 1;
}
