#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_scene_loader.h"

#include <string.h>

/* SIZE 0xcc */
struct query_40f4b0 {
	char name[0x40];
	char found[0x80];
	int count;
	int result;
	char flag;
};

extern char str_empty[];

void d3_VisitSceneObjects(
	char* scene,
	int node,
	int flags,
	char (*callback)(void*, void*),
	struct query_40f4b0* context
);

/* ADDRESS: GOLDTL 0x0040f4b0 */
/* ADDRESS: GOLDDETL 0x0040e2b0 */
/* ADDRESS: GOLDDE 0x0040e5a0 */
/* ADDRESS: GOLD 0x0040e5a0 */
int SelectAllTextureSets(char** args, char* pflag)
{
	struct query_40f4b0 q;

	strcpy(q.name, *args);
	q.found[0] = (*str_empty);
	q.count = 0;
	q.result = 0;
	q.flag = *pflag;
	if (q.name[0] != 0) {
		d3_VisitSceneObjects(((char*) d3_ActiveScene), 0, 0xc0, d3_SelectMatchingTextureSet, &q);
	}
	return 0;
}
