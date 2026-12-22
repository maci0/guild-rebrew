extern char gm_EntitySlotTable[];
#pragma pack(push, 2)
typedef struct {
	int a;
	int b;
	int c;
	short d;
} Cpy14;
#pragma pack(pop)
extern char* lpObjektePROT;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h"
/* clang-format on */
double gm_CalcAvgEntityFavor(int, int, void*);
int gm_SearchTable67(int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action.h"
/* clang-format on */
void gm_AddTime(void*, int, int, int);

/* ADDRESS: GOLDTL 0x00571140 */
/* ADDRESS: GOLDDETL 0x005570f0 */
/* ADDRESS: GOLDDE 0x00568ae0 */
/* ADDRESS: GOLD 0x00568d80 */
void he_StartAbbau(char* obj)
{
	int value;
	int id;
	Cpy14* dst;
	char* p;
	double scaled;
	char* table;
	unsigned int index;

	table = lpObjektePROT;
	index = *(unsigned short*) (obj + 0xac);
	value = *(int*) &((OBJECT_PROTOTYPE*) table)[index].value_022;
	*(int*) (obj + 0xb0) = value;
	dst = (Cpy14*) (obj + 0x52);
	*dst = *(Cpy14*) (obj + 0x44);
	*(Cpy14*) (obj + 0x60) = *(Cpy14*) (obj + 0x44);
	*(float*) (obj + 0xb4) = value;
	scaled = gm_CalcAvgEntityFavor(*(unsigned short*) (obj + 8), 8, obj + 0x8c) - 0.5;
	obj[0xc8] = 0;
	*(float*) (obj + 0xc4) = (scaled * 0.25);
	id = gm_SearchTable67(*(int*) (obj + 0xb8));
	for (p = (char*) &gm_EntitySlotTable; (int) p < ((int) &gm_EntitySlotTable + 0x65400); p += 0x21c) {
		if (*(int*) (p + 0x17c) == (int) obj) {
			((void (*)(int, int, int, void*)) he_AssignActionSlot)(id, 0, *(unsigned short*) p, obj);
		}
	}
	gm_AddTime(dst, 0, 0, 1);
}
