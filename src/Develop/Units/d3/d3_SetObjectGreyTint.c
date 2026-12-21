#include "Develop/Units/d3/d3_object.h"

#if defined(REBREW_GOLD)
char d3_UpdateObjectLighting(char*);

/* ADDRESS: GOLD 0x004134a0 */
/* ADDRESS: GOLDDE 0x004134a0 */
void d3_SetObjectGreyTint(int object_address, int enabled)
{
	char* object;
	char* mesh;
	char* triangle;
	int i;
	int j;

	object = (char*) object_address;
	if (object == 0) {
		return;
	}
	mesh = *(char**) (object + 0x1cc);
	if (mesh == 0) {
		return;
	}
	if (enabled != 0) {
		triangle = *(char**) (mesh + 4);
		for (i = 0; i < *(int*) (*(char**) (object + 0x1cc) + 0xc); triangle += 0x28, i++) {
			for (j = 0; j < 3; j++) {
				((char**) triangle)[j][0x46] = 0x80;
				((char**) triangle)[j][0x45] = 0x80;
				((char**) triangle)[j][0x44] = 0x80;
			}
		}
		*(unsigned char*) (object + 0x212) |= 2;
		*(unsigned char*) (object + 0x210) |= 4;
	}
	else {
		*(unsigned char*) (object + 0x212) &= ~2;
		d3_UpdateObjectLighting(object);
		*(unsigned char*) (object + 0x210) |= 4;
	}
}
#else
/* ADDRESS: GOLDDETL 0x004131e0 */
void d3_SetObjectGreyTint(int object_address, int enabled)
{
	if (enabled != 0) {
		d3_SetObjectColorRgb((char*) object_address, 0x80, 0x80, 0x80);
	}
	else {
		d3_SetObjectColorRgb((char*) object_address, 0, 0, 0);
	}
}

#endif
