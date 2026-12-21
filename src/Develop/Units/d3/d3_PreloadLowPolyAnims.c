#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/vfs/vfs.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
/* ADDRESS: GOLDTL 0x00404b60 */
/* ADDRESS: GOLDDETL 0x00404090 */
/* ADDRESS: GOLDDE 0x00404360 */
void d3_PreloadLowPolyAnims(char* obj, int n, ...)
{
	D3_ANIMATION_OPTIONS opt;
	int i;
	va_list ap;
	char low[0x100];
	char path[0x100];

	va_start(ap, n);
	for (i = n; i > 0; i--) {
		char* name;
		char* animation;
		name = va_arg(ap, char*);
		if (*name == 0) {
			continue;
		}
		sprintf(path, "lowpolycharacter/%s/%s_%s_LOW.baf", obj + 0x230, name, obj + 0x230);
		sprintf(low, "%s_%s_LOW.baf", name, obj + 0x230);
		vfs_ToSlashes(low);
		animation = d3_FindAnimByName(low);
		memset(&opt, 0, sizeof(opt));
		opt.queue = 1;
		opt.reverse = 0;
		opt.loop = 0;
		*(int*) &opt = 0;
		opt.layer = 8;
		opt.mode = 0;
		if (animation == 0) {
			animation = d3_LoadAnimStream(path, low, 1);
		}
		if (animation != 0) {
			d3_AttachAnimationToContext(*(char**) (*(char**) (obj + 0x22c) + 0x1ec) + 0xf4, low, opt);
			d3_RemoveObjectAnimation(*(char**) (*(char**) (obj + 0x22c) + 0x1ec) + 0xf4, low);
		}
	}
	va_end(ap);
}
