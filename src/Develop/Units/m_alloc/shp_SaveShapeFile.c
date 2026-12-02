void* __cdecl _wfopen(const char*, const char*);
int __cdecl fseek(void*, int, int);
int __cdecl fwrite(const void*, int, int, void*);
int __cdecl fclose(void*);

#include "Develop/DieGildeAddOn/game/game_data.h"


/* ADDRESS: GOLDTL 0x00479ff0 */
int __cdecl shp_SaveShapeFile(const char* name, char* data)
{
	void* f;

	f = _wfopen(name, g_6790b0);
	if (f == 0)
		return 0;
	fseek(f, 0, 0);
	fwrite(data, *(int*) (data + 0x30), 1, f);
	fclose(f);
	return 1;
}
