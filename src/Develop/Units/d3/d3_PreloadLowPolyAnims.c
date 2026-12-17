/* clang-format off */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00404b60 */
/* ADDRESS: GOLDDETL 0x00404090 */
void d3_PreloadLowPolyAnims(char* obj, int n, ...)
{
	int zero = 0;
	D3_ANIMATION_OPTIONS opt;
	int i;
	va_list ap;
	char low[0x100];
	char path[0x100];
	char* name;
	char* animation;

	va_start(ap, n);
	for (i = n; i > 0; i--) {
		name = va_arg(ap, char*);
		if (*name == zero) {
			continue;
		}
		sprintf(path, "lowpolycharacter/%s/%s_%s_LOW.baf", obj + 0x230, name, obj + 0x230);
		sprintf(low, "%s_%s_LOW.baf", name, obj + 0x230);
		vfs_ToSlashes(low);
		animation = d3_FindAnimByName(low);
		memset(&opt, 0, sizeof(opt));
		opt.layer = 8;
		opt.loop = zero;
		opt.queue = 1;
		opt.reverse = zero;
		*(int*) &opt = zero;
		opt.mode = zero;
		if (zero == animation && zero == d3_LoadAnimStream(path, low, 1)) {
			continue;
		}
		d3_AttachAnimationToContext(*(char**) (*(char**) (obj + 0x22c) + 0x1ec) + 0xf4, low, opt);
		d3_RemoveObjectAnimation(*(char**) (*(char**) (obj + 0x22c) + 0x1ec) + 0xf4, low);
	}
	va_end(ap);
}
