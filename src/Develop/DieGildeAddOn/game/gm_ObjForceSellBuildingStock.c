#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
extern char gm_EntitySlotTable[];
#include <string.h>
#include "spiel.h"

extern float g_6629d0;

extern unsigned char gm_ActiveTownIndex;
extern void* txt_TargetBuildingPrompt;

int __cdecl d2_RunCityScrollMapDialog(int a, int* b, void* c, int d, int e);
int __cdecl gm_QueryEntities(int a, int b, ...);
OBJECT_INSTANCE* __cdecl gm_NextEntityQueryMatch(void);
double __cdecl gm_RandomFloat01(void);
void __cdecl cm_SendSellObjekt(int a, int b, int c, int d, unsigned char e, int f);
void __cdecl io_FormatTextBuffer(char* buf, int id, ...);
void __cdecl he_PostEntityMessage(int a, int b, char* buf, int c, int d, int e);
void __cdecl d2_ShowUseObjDialog(char* buf);

/* ADDRESS: GOLDTL 0x005de420 */
/* ADDRESS: GOLDDE 0x005bf9c0 */
/* ADDRESS: GOLD 0x005d1ef0 */
int __cdecl gm_ObjForceSellBuildingStock(char* actor, char* action)
{
	int one;
	int recordAddr;
	int request[0x14];
	char detail[0x200];
	char text[0x800];
	char* base;
	int* rec;
	OBJECT_INSTANCE* e;
	OBJECT_INSTANCE* f;
	int quantity;

	one = 1;
	if (actor[2] == 6) {
		memset(request, 0, 0x50);
		memset(&request[7], -1, 0x20);
		request[0] = one;
		request[1] = -1;
		request[4] = 6;
		request[2] = 0xa0744300;
		request[3] = one;
		recordAddr = d2_RunCityScrollMapDialog(one, request, txt_TargetBuildingPrompt, 0, 0);
		if (recordAddr == 0)
			return 0;
	} else {
		gm_ResolveEntityById((void**) &recordAddr, 0, 0, *(int*) (action + 4));
		if (recordAddr == 0)
			return 0;
	}

	rec = (int*) recordAddr;
	base = (char*) ((int*) &gm_EntitySlotTable
	    + (int) ((BUILDING_RECORD*) recordAddr)->slot_index.u16 * 135);
	e = (OBJECT_INSTANCE*) gm_QueryEntities(((BUILDING_RECORD*) rec)->f_5d.s32, 2, 6, 0, 0x2a);
	if (e != 0) {
		gm_QueryEntities(e->children, one, 5);	/* result unused */
		f = (OBJECT_INSTANCE*) gm_QueryEntities(e->children, one, 5);
		while (f != 0) {
			if (f->f_e > one) {
				quantity = (((int) (((float) gm_RandomFloat01() * g_6629d0 + 0.1f)
				    * f->f_e)) < one) ? one
				    : (int) (((float) gm_RandomFloat01() * g_6629d0 + 0.1f)
				    * f->f_e);
				cm_SendSellObjekt(-1, e->entity_id.s32,
				    f->type.u16, quantity, gm_ActiveTownIndex, 0);
			}
			f = gm_NextEntityQueryMatch();
		}
	}

	if (base[2] == 6 || base[2] == 7) {
		io_FormatTextBuffer(text, 0x100c, recordAddr);
		he_PostEntityMessage(*(int*) (base + 4), -1, text, 0, 0x5fb, 0);
	}
	if (actor[2] == 6) {
		io_FormatTextBuffer(detail, 0x109d,
		    ((BUILDING_RECORD*) recordAddr)->slot_index.u16, recordAddr);
		io_FormatTextBuffer(text, 0xfe8, detail);
		d2_ShowUseObjDialog(text);
	}
	*(int*) (action + 0x10) = one;
	return one;
}
