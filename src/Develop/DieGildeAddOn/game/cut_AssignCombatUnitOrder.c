#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d3/d3_object.h"
extern char* d3_ActiveScene;
extern float flt_500_0;

char* gm_GetEquippedCombatGear(char*);
unsigned short* gm_FindEntityActiveItem(char*);
char d3sm_3D2SuperMap(char*, float*, int*, int*, float*);
unsigned char* cut_FindCombatTarget(char*);
int gm_FindBestCombatCell(char*, int, int, int, unsigned int*, unsigned int*);
int cut_AssignTargetOrder(char*, char*, char*, int, int);
char* d3_FindNearestEnemyWare(char*);
int he_QueueTradeWareCommand(char*, char*, char*);
int cut_AssignConquerTarget(char*, char*, char*);
void cut_SendExitSlotCommand(char*, char*);
int cut_AssignGuardOrder(char*, char*);
char* d3_FindNearestEscapeNode(char*);
int gm_IssueEscapeOrder(char*, char*, char*);

/* ADDRESS: GOLD 0x004d3120 */
/* ADDRESS: GOLDTL 0x004d4250 */
/* ADDRESS: GOLDDETL 0x004c1470 */
/* ADDRESS: GOLDDE 0x004d3120 */
void cut_AssignCombatUnitOrder(char* rec, char* e)
{
	char* obj;
	char* map;
	unsigned int grid_x;
	float sampled_height;
	unsigned int grid_z;
	if (!e || !((ENTITY_SLOT*) e)->character_instance.p ||
		(e[8] && *(int*) (*(char**) (((ENTITY_SLOT*) e)->character_instance.p + 0x34) + 0x218) != 1)) {
		switch (((ENTITY_SLOT*) e)->f_1c4) {
		case 0:
			obj = gm_GetEquippedCombatGear(e);
			if (*(int*) (obj + 0x58) == 1 || *(int*) (obj + 0x58) == 2) {
				if (*(int*) ((char*) gm_FindEntityActiveItem(e) + 0x20) <= 0) {
					break;
				}
			}
			if (*(int*) (obj + 0x58) == 2) {
				map = *(char**) (d3_ActiveScene + 0xb0);
				if (d3sm_3D2SuperMap(
						map,
						(float*) (*(char**) (((ENTITY_SLOT*) e)->character_instance.p + 0x34) + 0x4c),
						(int*) &grid_x,
						(int*) &grid_z,
						&sampled_height
					)) {
					obj = (char*) gm_FindBestCombatCell(
						e,
						grid_x,
						grid_z,
						(flt_500_0 / *(float*) (map + 0x10)),
						&grid_x,
						&grid_z
					);
					if (obj != 0) {
						cut_AssignTargetOrder(rec, e, 0, grid_x, grid_z);
						return;
					}
				}
			}
			else {
				obj = (char*) cut_FindCombatTarget(e);
				if (obj != 0) {
					cut_AssignTargetOrder(rec, e, obj, 0, 0);
					return;
				}
			}
			break;
		case 5:
			obj = d3_FindNearestEscapeNode(e);
			if (obj != 0) {
				gm_IssueEscapeOrder(rec, e, obj);
				return;
			}
			break;
		case 1:
			obj = d3_FindNearestEnemyWare(e);
			if (obj != 0) {
				he_QueueTradeWareCommand(rec, e, obj);
				return;
			}
			break;
		case 2:
			obj = d3_FindNearestConquerNode(e);
			if (obj != 0) {
				cut_AssignConquerTarget(rec, e, obj);
				return;
			}
			break;
		case 4:
			cut_AssignGuardOrder(rec, e);
			return;
		case 3:
			cut_SendExitSlotCommand(rec, e);
			break;
		}
	}
}
