#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "spiel.h"

#include <string.h>
#include "Develop/Units/vfs/txt_text_ids.h"

int d2_RunCityScrollMapDialog(int a, int* b, void* c, int d, int e);
int gm_QueryEntities(int container_id, int arg_count, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
double gm_RandomFloat01(void);
int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);
void io_FormatTextBuffer(char* buf, int id, ...);
void he_PostEntityMessage(int a, int b, char* buf, int c, int d, int e);

/* ADDRESS: GOLDTL 0x005de420 */
/* ADDRESS: GOLDDETL 0x005bf9c0 */
/* ADDRESS: GOLD 0x005d1ef0 */
/* ADDRESS: GOLDDE 0x005d1da0 */
int gm_ObjForceSellBuildingStock(char* actor, char* action)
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
		recordAddr = d2_RunCityScrollMapDialog(one, request, txt_TextEntries[TXT_TARGET_BUILDING_PROMPT], 0, 0);
		if (recordAddr == 0) {
			return 0;
		}
	}
	else {
		gm_ResolveEntityById((void**) &recordAddr, 0, 0, *(int*) (action + 4));
		if (recordAddr == 0) {
			return 0;
		}
	}

	rec = (int*) recordAddr;
	base = (char*) ((int*) &gm_EntitySlotTable + (int) ((BUILDING_RECORD*) recordAddr)->slot_index.u16 * 135);
	e = (OBJECT_INSTANCE*) gm_QueryEntities(((BUILDING_RECORD*) rec)->object_list_head.s32, 2, 6, 0, 0x2a);
	if (e != 0) {
		gm_QueryEntities(e->children, one, 5); /* result unused */
		f = (OBJECT_INSTANCE*) gm_QueryEntities(e->children, one, 5);
		while (f != 0) {
			if (f->quantity > one) {
				quantity = (((int) (((float) gm_RandomFloat01() * 0.2f + 0.1f) * f->quantity)) < one)
							   ? one
							   : (int) (((float) gm_RandomFloat01() * 0.2f + 0.1f) * f->quantity);
				cm_SendSellObjekt(-1, e->entity_id.s32, f->type.u16, quantity, gm_ActiveTownIndex, 0);
			}
			f = gm_NextEntityQueryMatch();
		}
	}

	if (base[2] == 6 || base[2] == 7) {
		io_FormatTextBuffer(text, 0x100c, recordAddr);
		he_PostEntityMessage(*(int*) (base + 4), -1, text, 0, 0x5fb, 0);
	}
	if (actor[2] == 6) {
		io_FormatTextBuffer(detail, 0x109d, ((BUILDING_RECORD*) recordAddr)->slot_index.u16, recordAddr);
		io_FormatTextBuffer(text, 0xfe8, detail);
		d2_ShowUseObjDialog(text);
	}
	*(int*) (action + 0x10) = one;
	return one;
}
