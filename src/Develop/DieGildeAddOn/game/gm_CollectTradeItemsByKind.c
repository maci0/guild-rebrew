/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
#pragma pack(push, 1)
typedef GM_RECIPE_ENTRY Rec15;
/* SIZE 0x15 */
#pragma pack(pop)

extern char* lpObjektePROT;
extern GM_RECIPE_ENTRY gm_RecipeTable[37];
extern unsigned short gm_CollectedTradeItemCount;
extern int gm_CollectedTradeItemIds[];

/* ADDRESS: GOLDDETL 0x004eed60 */
/* ADDRESS: GOLDDE 0x00500b90 */
int gm_CollectTradeItemsByKind(unsigned char* p)
{
	Rec15* r;
	int i;
	int j;

	if (((void*) lpObjektePROT) == 0) {
		return 1;
	}
	r = 0;
	for (i = 0; i < 37; i++) {
		if (gm_RecipeTable[i].k == *p) {
			r = &gm_RecipeTable[i];
			break;
		}
	}
	if (r == 0) {
		return 1;
	}
	gm_CollectedTradeItemCount = 0;
	for (j = 0; j < 10; j++) {
		if (r->ids[j] != 0) {
			gm_CollectedTradeItemIds[gm_CollectedTradeItemCount++] = r->ids[j];
		}
	}
	return 0;
}
