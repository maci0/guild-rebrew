#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
char* gm_FindCityItemHolder(int id);
char* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2);
int gm_GetMsgField(char* g, char* s);
int gm_GetSeasonTreasury(int a, unsigned char k);
float gm_GetSeasonPrice(int id, unsigned char k);

/* ADDRESS: GOLD 0x0049c780 */
/* ADDRESS: GOLDTL 0x0049c1c0 */
/* ADDRESS: GOLDDETL 0x0048ac00 */
/* ADDRESS: GOLDDE 0x0049c790 */
int ai_StartObjektKaufen(int a1, int a2, int k, char* it, char* out)
{
	char* g;
	char* s;
	int n;

	if (k == 2 && it[0] == 2) {
		g = gm_FindCityItemHolder(*(int*) (it + 4));
		if (g) {
			s = gm_QueryEntities(((OBJECT_INSTANCE*) g)->children, 1, 0, *(int*) (it + 4));
			if (s && gm_GetMsgField(g, s) >= 1) {
				n = gm_GetSeasonTreasury(a2, gm_ActiveTownIndex);
				if (*(float*) (it + 0x14) > 0.0f && *(float*) (it + 0x14) < 1.0f) {
					n = (n * *(float*) (it + 0x14));
				}
				if (n >= (int) gm_GetSeasonPrice(*(int*) (it + 4), gm_ActiveTownIndex)) {
					out[0] = 1;
					*(int*) (out + 4) = ((OBJECT_INSTANCE*) g)->entity_id.s32;
					*(int*) (out + 8) = 1;
					return 0xc;
				}
			}
		}
	}
	return 0;
}
