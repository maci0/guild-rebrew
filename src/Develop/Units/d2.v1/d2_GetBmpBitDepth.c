void* _wfopen(const char*, const char*);
int fseek(void*, int, int);
int fread(void*, int, int, void*);
int fclose(void*);

#include "Develop/DieGildeAddOn/game/game_data.h"


/* ADDRESS: GOLDTL 0x004757d0 */
int d2_GetBmpBitDepth(const char* name)
{
	unsigned char hdr[40];
	void* f;

	f = _wfopen(name, g_6750e8);
	if (f != 0) {
		fseek(f, 14, 0);
		fread(hdr, 1, 40, f);
		fclose(f);
		return *(unsigned short*) (hdr + 14);
	}
	return -1;
}
