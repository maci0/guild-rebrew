#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>

extern char s_67a464[];

void d3_CleanupObjectResources(char* o);
int d3_LoadModel(char* a, char* b);
void d3_AttachCachedModelParts(char* o, int a, char* name);
void d3_InvalidateSubTreeFlags(char* o, int a);

/* ADDRESS: GOLDTL 0x0043aad0 */
/* ADDRESS: GOLDDETL 0x00433890 */
char d3_ReloadObjectResourcesCallback(char* o, SCENE_PROGRESS_CONTEXT* cb)
{
	char* ext;
	int len;
	int n;
	char buf[0x100];

	if (*(char**) (o + 0x1ec) == 0 || *(char**) (*(char**) (o + 0x1ec) + 0x40c) == 0 ||
		((D3_OBJECT*) o)->scene_kind != cb->id) {
		return 1;
	}
	if (cb->skip) {
		cb->total++;
		return 1;
	}
	if (cb->fn != 0) {
		n = cb->count;
		cb->count = n + 1;
		cb->fn(0, n, cb->total);
	}
	strcpy(buf, *(char**) (*(char**) (o + 0x1ec) + 0x40c));
	len = strlen(buf);
	if (len > 2) {
		ext = buf + len - 2;
		if (!strcmp(ext, "_0") || !strcmp(ext, "_1") || strcmpi(ext, s_67a464) == 0) {
			*ext = 0;
		}
	}
	d3_CleanupObjectResources(o);
	if (d3_LoadModel(buf, buf)) {
		d3_AttachCachedModelParts(o, 0, buf);
	}
	d3_InvalidateSubTreeFlags(o, 1);
	return 1;
}
