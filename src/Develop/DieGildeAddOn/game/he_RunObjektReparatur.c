#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/client_types.h"
int gm_ResolveEntityById();
int gm_GetElapsedMinutes(void*, void*);
void gm_AddTime(void*, int, int, int);
void* gm_QueryEntities(int, int, int, int, int);
int gm_SearchTable67(int);
int gm_FindBuildingPrimarySlot(unsigned char*);
void io_FormatTextBuffer(void*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
void cm_RequestChangeBits(int, int, int, int, int);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
void cm_RequestChangeAttribute(void);
void he_FreeAction(char*);
extern pos14_7f4c00 gm_GameTime;

/* One stage of the message-box tick; state lives at +0x70 of the caller's record. */
/* ADDRESS: GOLDTL 0x0055f300 */
/* ADDRESS: GOLDDE 0x00556ed0 */
/* ADDRESS: GOLD 0x00557120 */
/* ADDRESS: GOLDDETL 0x00545510 */
void he_RunObjektReparatur(char* e)
{
	void* item;
	char ch;
	char buf[128];
	int* msg;
	int* p;
	int i;

	item = 0;
	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		msg = (int*) (e + 0x60);
		i = gm_GetElapsedMinutes(msg, &gm_GameTime);
		item = gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (item == 0) {
			item = gm_QueryEntities(0, 2, 7, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
			he_FreeAction(e);
			return;
		}
		if ((int) *((unsigned char*) item + 0x12) < ((HE_ACTION_RECORD*) e)->f_b4.s32) {
			gm_ChangeObjektZustand(((HE_ACTION_RECORD*) e)->f_ac.s32, i / ((HE_ACTION_RECORD*) e)->f_b8);
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((e + 0x52), 0, ((HE_ACTION_RECORD*) e)->f_b8 * 2, 0);
		}
		else {
			((HE_ACTION_RECORD*) e)->action_state = ((HE_ACTION_RECORD*) e)->action_state + 1;
		}
		msg[0] = ((int*) &gm_GameTime)[0];
		msg[1] = ((int*) &gm_GameTime)[1];
		msg[2] = ((int*) &gm_GameTime)[2];
		*(unsigned short*) (msg + 3) = *(unsigned short*) ((char*) &gm_GameTime + 0xc);
		return;
	case 1:
		gm_ResolveEntityById(0, &item, 0, ((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (((HE_ACTION_RECORD*) e)->f_d8 != 0) {
			io_FormatTextBuffer(buf, 0x1c49, (((OBJECT_INSTANCE*) item)->type.u16) * 2 + 0x9a8);
			p = (int*) gm_FindBuildingPrimarySlot((unsigned char*) gm_SearchTable67(((HE_ACTION_RECORD*) e)->f_10));
			if (p != 0) {
				he_MessageBoxQuickjump(
					*(int*) (gm_EntitySlotTable + (((HE_ACTION_RECORD*) e)->house) * 0x21c + 4),
					-1,
					buf,
					0,
					0x5ec,
					((HE_ACTION_RECORD*) e)->f_10,
					((OBJECT_INSTANCE*) p)->entity_id.s32,
					0,
					"_NACHRICHTEN_HS_55"
				);
			}
			else {
				he_MessageBoxQuickjump(
					*(int*) (gm_EntitySlotTable + (((HE_ACTION_RECORD*) e)->house) * 0x21c + 4),
					-1,
					buf,
					0,
					0x5ec,
					((HE_ACTION_RECORD*) e)->f_10,
					-1,
					0,
					"_NACHRICHTEN_HS_55"
				);
			}
		}
		cm_RequestChangeBits(((OBJECT_INSTANCE*) item)->entity_id.s32, 0x13, 1, 0, 0x20);
		ch = e[0xb4];
		cm_BeginPacketFieldDelta(item, ((OBJECT_INSTANCE*) item)->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0x12, &ch);
		cm_RequestChangeAttribute();
		he_FreeAction(e);
		return;
	case -2:
	case -1:
		gm_ResolveEntityById(0, &item, 0, ((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (item != 0) {
			cm_RequestChangeBits(((OBJECT_INSTANCE*) item)->entity_id.s32, 0x13, 1, 0, 0x20);
		}
		he_FreeAction(e);
		return;
	default:
		return;
	}
}
