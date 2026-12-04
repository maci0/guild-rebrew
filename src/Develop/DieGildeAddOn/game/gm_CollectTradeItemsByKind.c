


#include "Develop/client_types.h"
#pragma pack(push, 1)
typedef Rec15_699058 Rec15;
// SIZE 0x15
#pragma pack(pop)

extern char* lpObjektePROT;
extern Rec15_699058 g_699058[37];
extern unsigned short gm_CollectedTradeItemCount;
extern int g_90d520[];

/* ADDRESS: GOLDDE 0x004eed60 */
int __cdecl gm_CollectTradeItemsByKind(unsigned char* p)
{
	Rec15* r;
	int i;
	int j;

	if (((void*)lpObjektePROT) == 0) {
		return 1;
	}
	r = 0;
	for (i = 0; i < 37; i++) {
		if (g_699058[i].k == *p) {
			r = &g_699058[i];
			break;
		}
	}
	if (r == 0) {
		return 1;
	}
	gm_CollectedTradeItemCount = 0;
	for (j = 0; j < 10; j++) {
		if (r->ids[j] != 0) {
			g_90d520[gm_CollectedTradeItemCount++] = r->ids[j];
		}
	}
	return 0;
}
