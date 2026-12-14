void* _wfopen(const char*, const char*);
int fseek(void*, int, int);
int fwrite(const void*, int, int, void*);
int fclose(void*);

#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDTL 0x00479ff0 */
int shp_SaveShapeFile(const char* name, char* data)
{
	void* f;

	f = _wfopen(name, str_wb);
	if (f == 0) {
		return 0;
	}
	fseek(f, 0, 0);
	fwrite(data, *(int*) (data + 0x30), 1, f);
	fclose(f);
	return 1;
}
