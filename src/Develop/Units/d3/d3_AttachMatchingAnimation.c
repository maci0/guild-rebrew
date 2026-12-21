#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/d3_building_anim_slot.h"
#include "Develop/Units/vfs/vfs.h"

#include <stdlib.h>
#include <string.h>
/* ADDRESS: GOLD 0x0040e2b0 */
/* ADDRESS: GOLDTL 0x0040f1c0 */
/* ADDRESS: GOLDDETL 0x0040dfc0 */
/* ADDRESS: GOLDDE 0x0040e2b0 */
char d3_AttachMatchingAnimation(char* scene_object, char* motion_record)
{
	D3_ANIMATION_OPTIONS options;
	char path[256];
	char name[256];
	char resolved[256];
	char* short_name;
	char* anim;
	char* object;
	char* motion;
	int frame;
	int i;
	char copied;

	object = scene_object;
	motion = motion_record;
	if (strstr(object, motion) == 0) {
		return 1;
	}
	strcpy(path, motion + 0x40);
	strcat(path, ".baf");
	i = 0;
	do {
		copied = path[i];
		name[i] = copied;
		i++;
	} while (copied != 0);
	short_name = StripPathAndExt(name);
	if (short_name != 0) {
		strcpy(resolved, short_name);
	}
	if (path[0] != 0 && object != 0 && *(char**) (object + 0x1cc) != 0) {
		if (d3_FindAnimByName(name) == 0) {
			d3_LoadAnimStream(path, name, 0);
		}
		memset(&options, 0, sizeof(options));
		*(int*) &options = 0;
		options.queue = 1;
		options.layer = *(int*) (motion + 0xc0) == 1 ? 0x10 : 0;
		options.mode = *(int*) (motion + 0xc0);
		options.reverse = 0;
		options.loop = 1;
		anim = d3_AttachAnimationToContext(*(char**) (object + 0x1cc), name, options);
		if (anim != 0 && *(int*) (motion + 0xc4) != 0) {
			frame = rand() % (*(int*) (((D3_BUILDING_ANIM_SLOT*) anim)->f_68.s32 + 0x148) - 1);
			((D3_BUILDING_ANIM_SLOT*) anim)->f_0 = frame;
			((D3_BUILDING_ANIM_SLOT*) anim)->f_4 = frame + 1;
		}
	}
	return 1;
}
