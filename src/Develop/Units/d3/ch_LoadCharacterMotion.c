#include <stdio.h>

void __cdecl vfs_ToSlashes(char*);
#include "Develop/Units/d3/d3_animation.h"
int __cdecl fcn_0065f220(const char*, const char*);


/* Loads a character's motion into its motion slot and takes a reference. */
/* ADDRESS: GOLD 0x00403b00 */
/* ADDRESS: GOLDTL 0x00404300 */
/* ADDRESS: GOLDDE 0x00403830 */
char* __cdecl ch_LoadCharacterMotion(char* obj, char* name, char slot)
{
	int looped;
	char* ani_obj;
	char ani[0x110];
	char path[0x110];

	looped = 0;
	if (*(char**) (obj + 0x80) != 0) {
		return 0;
	}
	vfs_ToSlashes(name);
	sprintf(path, "character/%s/%s_%s.baf", obj + 0x130, name, obj + 0x130);
	sprintf(ani, "%s_%s", name, obj + 0x130);
	vfs_ToSlashes(ani);
	ani_obj = d3_FindAnimByName(ani);
	if (fcn_0065f220(name, "bewegung/gehen") == 0 || fcn_0065f220(name, "bewegung/karren_ziehen") == 0) {
		looped = 1;
	}
	if (ani_obj == 0) {
		*(char**) (obj + 0x80) = d3_LoadAnimStream(path, ani, looped);
	} else {
		*(char**) (obj + 0x80) = ani_obj;
	}
	if (*(char**) (obj + 0x80) == 0) {
		return 0;
	}
	obj[0x84] = slot;
	(*(int*) (*(char**) (obj + 0x80) + 0x14c))++;
	return *(char**) (obj + 0x80);
}
