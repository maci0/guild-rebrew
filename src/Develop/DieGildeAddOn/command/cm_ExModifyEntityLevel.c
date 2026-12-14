#include "Develop/DieGildeAddOn/command/cm_modify_entity_level_cmd.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"
#define MINF(a, b) ((a) < (b) ? (a) : (b))
#define MAXF(a, b) ((a) > (b) ? (a) : (b))

/* ADDRESS: GOLD 0x004ccc20 */
/* ADDRESS: GOLDTL 0x004cd7a0 */
/* ADDRESS: GOLDDE 0x004baf80 */
int cm_ExModifyEntityLevel(CM_MODIFY_ENTITY_LEVEL_CMD* o, char* out)
{
	unsigned char* p;
	int i;
	int f;
	char* entity;

	if (out != 0) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	entity = (char*) gm_LookupEntityRecordById(o->f_10);
	p = (unsigned char*) entity;
	if (p == 0) {
		return 1;
	}
	i = o->f_14;
	if (i < 0 || i > 4) {
		return 1;
	}
	f = (p[0x80 + i] + o->f_18);
	p[0x80 + i] = (unsigned char) (int) MAXF(MINF(f, 252.0f), 0.0f);
	if (out != 0) {
		out[0] = 1;
	}
	return 0;
}
