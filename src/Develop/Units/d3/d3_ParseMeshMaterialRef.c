typedef struct D3_MATERIAL_REFERENCE_RECORD {
	char pad0[0x24];
	int a;
	int materialReferenceIndex;
	char pad2c[0xc];
} D3_MATERIAL_REFERENCE_RECORD;
/* SIZE 0x38 */

#include "Develop/DieGildeAddOn/game/game_data.h"
extern const char str_space[];

char* strtok(char* s, const char* delim);
int atoi(const char* s);

/* ADDRESS: GOLD 0x0044ec70 */
/* ADDRESS: GOLDTL 0x0044d500 */
/* ADDRESS: GOLDDETL 0x00443290 */
/* ADDRESS: GOLDDE 0x0044ec60 */
void d3_ParseMeshMaterialRef(int unused, char* ctx)
{
	char* tok;

	tok = strtok(0, str_space);
	(*(D3_MATERIAL_REFERENCE_RECORD**) (ctx + 0x20))[*(int*) (ctx + 0x18)].a = -1;
	(*(D3_MATERIAL_REFERENCE_RECORD**) (ctx + 0x20))[*(int*) (ctx + 0x18)].materialReferenceIndex = atoi(tok);
	*(int*) (ctx + 0x18) += 1;
}
