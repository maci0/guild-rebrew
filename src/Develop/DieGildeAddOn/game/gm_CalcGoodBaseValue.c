#pragma pack(push, 1)
typedef struct Rec {
	char type;
	char pad1[0x21];
	unsigned int cap;
	unsigned short weight[4];
	char pad2e[8];
	unsigned short div;
	char pad38[9];
} Rec;
#pragma pack(pop)
/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h"
extern char gm_RelationDeltaMatrix[0x300][0x300];
/* clang-format on */
extern char* lpObjektePROT;
extern char* g_entity_type_table;

#define ADDR_99E0A0 ((int) gm_RelationDeltaMatrix + 0x90000)
/* ADDRESS: GOLDTL 0x0050b840 */
/* ADDRESS: GOLDDETL 0x004f6880 */
/* ADDRESS: GOLDDE 0x005086b0 */
float gm_CalcGoodBaseValue(int goodId)
{
	float acc;
	int i;
	int buildingType;

	buildingType = ((int*) ADDR_99E0A0)[goodId];
	acc = 0.0f;
	for (i = 0; i < 2; i++) {
		acc +=
			((unsigned char*) g_entity_type_table)[buildingType * 0x24d + 0x233 + i] * 896.0f * 0.0013888888888888887;
	}
	return acc * ((OBJECT_PROTOTYPE*) lpObjektePROT)[goodId].value_022 /
		   ((OBJECT_PROTOTYPE*) lpObjektePROT)[goodId].value_036;
}
