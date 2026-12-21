/* Sums the price of the entities resolved from a building's three linked
 * entries and books the result on the player's record. */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */
extern unsigned short* cut_CombatAttackerEntity;
extern char* cut_CombatDefenderEntity;
extern unsigned char gm_ActiveTownIndex;

char* gm_QueryEntities(int, ...);
short* gm_ResolveParentEntity(short*);
void* gm_NextEntityQueryMatch(void);
short* gm_GetEntityTableEntry(char*);
float gm_GetSeasonPrice(int, unsigned char);
void cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void cm_RequestMoveCredits(int, int, char, int);

/* ADDRESS: GOLD 0x004d3ea0 */
/* ADDRESS: GOLDTL 0x004d52a0 */
/* ADDRESS: GOLDDETL 0x004c21f0 */
/* ADDRESS: GOLDDE 0x004d3ea0 */
int cut_PlunderBuildingCarts(int* cutscene, char* building, int* attacker, int unusedDefender, float scale)
{
	int total;
	int i;
	int soldQty;
	float v;
	char* rec;
	char* ent;
	int* p;

	total = 0;
	if (cut_CombatDefenderEntity == 0 || cut_CombatAttackerEntity == 0) {
		return 0;
	}
	rec = gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x116);
	p = (int*) ((char*) cutscene + 0x100);
	for (i = 3; i != 0; i--) {
		if (*p != -1) {
			ent = gm_QueryEntities(0, 2, 7, 1, *p);
			ent = gm_QueryEntities(*(int*) (ent + 0x14), 1, 0, 0x1dd);
			ent = gm_QueryEntities(*(int*) (ent + 0x14), 1, 5);
			while (ent != 0) {
				gm_ResolveParentEntity((short*) ent);
				v = (float) *(int*) (ent + 0xe) * scale;
				if (1.0f > v) {
					v = 1.0f;
				}
				soldQty = v;
				if (rec != 0) {
					cm_SendSellObjekt(
						((OBJECT_INSTANCE*) rec)->entity_id.s32,
						*(int*) (ent + 6),
						*(unsigned short*) ent,
						soldQty,
						gm_ActiveTownIndex,
						0
					);
				}
				else {
					cm_SendSellObjekt(-1, *(int*) (ent + 6), *(unsigned short*) ent, soldQty, gm_ActiveTownIndex, 0);
				}
				total =
					(gm_GetSeasonPrice(*(unsigned short*) ent, gm_ActiveTownIndex) * (float) soldQty + (float) total);
				ent = gm_NextEntityQueryMatch();
			}
			if (rec == 0) {
				total = ((double) total * 0.5);
				cm_RequestMoveCredits(attacker[1], -1, gm_ActiveTownIndex, total);
			}
			ent = gm_GetEntityTableEntry(cut_CombatDefenderEntity);
			if (ent != 0) {
				*(int*) (ent + 0x1c) += total;
			}
		}
		p++;
	}
	return total;
}
