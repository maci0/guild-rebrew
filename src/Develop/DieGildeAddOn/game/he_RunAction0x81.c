#include <math.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;
extern char gm_EntitySlotTable[];


int __cdecl gm_RandomMod(int);
void __cdecl he_FreeAction(char*);
void __cdecl cm_BeginPacketFieldDelta(char*, int);
void __cdecl cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl cm_SendSetHE(char, char*);

/* ADDRESS: GOLDTL 0x0055a920 */
/* ADDRESS: GOLDDE 0x00540bd0 */
void __cdecl he_RunAction0x81(char* rec)
{
	int cnt;
	int flag;
	double d;
	int n;
	int r;
	int want;
	char* slot;
	unsigned short si;
	int left;

	cnt = 0;
	flag = 1 - ((HE_ACTION_RECORD*) rec)->f_b4.s32;
	if (((HE_ACTION_RECORD*) rec)->f_70 < 0 || ((HE_ACTION_RECORD*) rec)->f_b0 <= 0 ||
	    ((HE_ACTION_RECORD*) rec)->f_ac.s32 <= 0) {
		he_FreeAction(rec);
		return;
	}
	if ((((HE_ACTION_RECORD*) rec)->flags.u8 & 4) != 0) {
		return;
	}
	n = ((HE_ACTION_RECORD*) rec)->f_b0;
	r = ((HE_ACTION_RECORD*) rec)->f_ac.s32;
	d = r;
	if (d < ceil((r + n))) {
		d = ((HE_ACTION_RECORD*) rec)->f_ac.s32;
	} else {
		d = ceil((((HE_ACTION_RECORD*) rec)->f_b0 + ((HE_ACTION_RECORD*) rec)->f_ac.s32));
	}
	want = d;
	si = gm_RandomMod(0x300);
	left = 0x300;
	do {
		if (cnt >= want) {
			break;
		}
		slot = ((char *)&((ENTITY_RECORD_VIEW *)gm_EntitySlotTable)[si]);
		if (((ENTITY_SLOT*) slot)->entity_index.u16 != 0xffff &&
		    *&((ENTITY_RECORD_VIEW*)slot)->entity_type <= 4 &&
		    *&((ENTITY_RECORD_VIEW*)slot)->side == ((HE_ACTION_RECORD*) rec)->f_b4.s32) {
			cm_BeginPacketFieldDelta(slot, *&((ENTITY_RECORD_VIEW*)slot)->entity_id);
			cm_AppendPacketFieldDelta(1, 1, 0xc, (char*) &flag);
			cm_RequestChangeAttribute();
			cnt++;
		}
		si = ((si + 1) % 0x300);
	} while (--left);
	if (cnt < want) {
		*(pos14_7f4c00*) (rec + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (rec + 0x52), 0, 5, 0);
		((HE_ACTION_RECORD*) rec)->f_84 = cm_SendSetHE(-1, rec);
	} else {
		((HE_ACTION_RECORD*) rec)->f_b0 = ((HE_ACTION_RECORD*) rec)->f_b0 - 1;
		((HE_ACTION_RECORD*) rec)->f_ac.s32 = ((HE_ACTION_RECORD*) rec)->f_ac.s32 - want;
		*(pos14_7f4c00*) (rec + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (rec + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) rec)->f_84 = cm_SendSetHE(0, rec);
	}
}
