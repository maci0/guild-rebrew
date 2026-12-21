/* clang-format off */
#include <stdio.h>
#include <string.h>
/* clang-format on */

/* SIZE 0x4c */
/* clang-format off */
#include "Develop/Units/d3/d3_building_anim_slot.h"
/* clang-format on */
struct kind_404150 {
	char pad[5];
	char name[0x47];
};

/* clang-format off */
#include "../../Units/d3/d3_animation.h"

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */
extern int ch_AttachFrameValue;

int d3_GetContextIndex(int);

/* Attaches the named motion of a character kind to an object. */
/* ADDRESS: GOLD 0x00403950 */
/* ADDRESS: GOLDTL 0x00404150 */
/* ADDRESS: GOLDDETL 0x00403680 */
/* ADDRESS: GOLDDE 0x00403950 */
char* ch_AttachMotion(char* obj, int kind)
{
	D3_ANIMATION_OPTIONS opt;
	char* anim;
	char ani[0x110];
	char path[0x110];
	char msg[0x200];

	sprintf(
		path,
		"character/%s/%s_%s.baf",
		obj + 0x130,
		((struct kind_404150*) ch_ActionDefinitions)[kind].name,
		obj + 0x130
	);
	sprintf(ani, "%s_%s", ((struct kind_404150*) ch_ActionDefinitions)[kind].name, obj + 0x130);
	vfs_ToSlashes(ani);
	if (path[0] != 0) {
		memset(&opt, 0, sizeof(opt));
		opt.queue = 1;
		opt.reverse = 0;
		opt.loop = 1;
		*(int*) &opt = 0;
		opt.layer = 0x18;
		opt.mode = 0;
		if (d3_FindAnimByName(ani) == 0) {
			d3_LoadAnimStream(path, ani, 1);
		}
		anim = d3_AttachAnimationToContext(*(char**) (*(char**) (obj + 0x34) + 0x1ec) + 0xf4, ani, opt);
		if (anim == 0) {
			sprintf(msg, "ch_AttachMotion(): Could not attach ani: %s", path);
			return 0;
		}
	}
	if (d3_GetContextIndex(*(int*) (obj + 0x88)) == 0) {
		((D3_BUILDING_ANIM_SLOT*) anim)->f_3c.s32 = -1;
	}
	else {
		((D3_BUILDING_ANIM_SLOT*) anim)->f_3c.s32 = ch_AttachFrameValue;
	}
	return anim;
}
