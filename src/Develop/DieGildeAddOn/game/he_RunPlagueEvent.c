#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern char s_6a5b84[];
extern char s_6a5b8c[];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_0_8;
extern float g_6640b4;
extern char* lpGebaeudePROT;
extern char* lpGebaeudeINST;
extern unsigned char g_slot_table[];
#include "Develop/DieGildeAddOn/game/building_prototype.h"
unsigned short gm_RandomMod(int n);
float gm_RandomFloat01Squared(void);
int cm_GetCommandStatus(unsigned int id);
void* cm_GetCommandResult(unsigned int id);
unsigned int cm_SendSetHE(int state, void* ev);
void cm_RequestKillSpieler(unsigned int h, int flag);
void cm_SendCancelCharacterActions(unsigned int h);
void ch_StartMovement(unsigned int h, unsigned int id, int target, int name, int mode, char* tag);
void gm_AddTime(void* q, int hours_to_add, int minutes_to_add, int seconds_to_add);
void* gm_LookupEntityRecordById(unsigned int slot_id);
void gm_ResolveEntityById(char** out, int existing, int static_ptr, int id);
void io_FormatTextBuffer(char* buf, char* fmt, ...);
int gm_IsEntityAtBuilding(char* a, char* b);
void he_FreeAction(void* ev);
void he_RunPlagueSpread(void* ev);
void he_NotifyPlagueInfection(char* a1, char* a2);
typedef struct {
	unsigned char kind;
	char unknown[0x24c];
} BUILDING_PROT_5522;
/* ADDRESS: GOLD 0x0054a270 */
/* ADDRESS: GOLDTL 0x005522d0 */
/* ADDRESS: GOLDDETL 0x00538680 */
void he_RunPlagueEvent(char* ev)
{
	char buf[512];
	int picks[16];
	float scores[16];
	char* ent;
	char* slot;
	BUILDING_RECORD* rec;
	void* found;
	void* p;
	int nent;
	int slot_no;
	int bit_lo;
	int bit_hi;
	unsigned char* sel;
	int left;
	int i;
	int n;
	int count;
	int state;
	float best;
	float f;

	if (((HE_ACTION_RECORD*) ev)->action_state == -1 || ((HE_ACTION_RECORD*) ev)->action_state == -2) {
		if (((HE_ACTION_RECORD*) ev)->flags.u8 & 2) {
			for (i = 0; i < 4; i++) {
				p = gm_LookupEntityRecordById(*(unsigned int*) (ev + 0xbc + i * 4));
				if (p) {
					cm_SendCancelCharacterActions(*(unsigned int*) ((char*) p + 4));
					cm_RequestKillSpieler(*(unsigned int*) ((char*) p + 4), 1);
				}
			}
		}
		he_FreeAction(ev);
		return;
	}
	if (((HE_ACTION_RECORD*) ev)->flags.u8 & 4) {
		return;
	}
	if (((HE_ACTION_RECORD*) ev)->pending_command_id != -1 && !cm_GetCommandStatus(*(unsigned int*) (ev + 0x84))) {
		return;
	}
	if (((HE_ACTION_RECORD*) ev)->action_state == 5) {
		he_RunPlagueSpread(ev);
	}
	switch (*(unsigned int*) (ev + 0x70)) {
	case 0:
		for (i = 0; i < 4; i++) {
			p = 0;
			if (cm_GetCommandStatus(*(unsigned int*) (ev + 0xbc + i * 4)) == 1) {
				p = cm_GetCommandResult(*(unsigned int*) (ev + 0xbc + i * 4));
			}
			if (p != 0) {
				*(unsigned int*) (ev + 0xbc + i * 4) = *(unsigned int*) ((char*) p + 4);
			}
			else {
				*(unsigned int*) (ev + 0xbc + i * 4) = 0xffffffff;
			}
		}
		gm_AddTime(ev + 0x52, 0, 1, 0);
		*(unsigned int*) (ev + 0x84) = cm_SendSetHE(1, ev);
		break;
	case 1:
		slot_no = *(unsigned int*) (ev + 0xb0);
		n = 0x100;
		do {
			bit_hi = 0;
			rec = (BUILDING_RECORD*) (lpGebaeudeINST + slot_no * 0xa9);
			sel = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[rec->type.u8].category;
			bit_lo = 0;
			if (*sel > 0x1f) {
				bit_hi = 1 << (*sel - 0x20);
			}
			else {
				bit_lo = 1 << *sel;
			}
			if (rec->slot_index.u16 != 0xffff && ((bit_lo & 0x807c4110) || (bit_hi & 1))) {
				break;
			}
			rec = 0;
			n--;
			slot_no = (slot_no + ((HE_ACTION_RECORD*) ev)->f_b4.s32) % 256;
		} while (n);
		slot_no = (slot_no + ((HE_ACTION_RECORD*) ev)->f_b4.s32) % 256;
		*(unsigned int*) (ev + 0xb0) = slot_no;
		if (!rec) {
			gm_AddTime(ev + 0x52, 0, 1, 0);
			*(unsigned int*) (ev + 0x84) = cm_SendSetHE(-1, ev);
			return;
		}
		io_FormatTextBuffer(buf, s_6a5b8c, rec);
		count = 0;
		for (i = 0; i < 4; i++) {
			p = gm_LookupEntityRecordById(*(unsigned int*) (ev + 0xbc + i * 4));
			if (p) {
				cm_SendCancelCharacterActions(*(unsigned int*) ((char*) p + 4));
				ch_StartMovement(*(unsigned int*) ((char*) p + 4), rec->entity_id.u32, -1, 0, 1, s_6a5b84);
				count++;
			}
		}
		gm_AddTime(ev + 0x52, 0, count > 0 ? 5 : 0x14, 0);
		((HE_ACTION_RECORD*) ev)->f_cc.u32 = rec->entity_id.u32;
		*(unsigned int*) (ev + 0x84) = cm_SendSetHE(2, ev);
		break;
	case 2:
		gm_ResolveEntityById((char**) &rec, 0, 0, ((HE_ACTION_RECORD*) ev)->f_cc.u32);
		gm_AddTime(ev + 0x52, 0, 5, 0);
		if (!rec) {
			*(unsigned int*) (ev + 0x84) = cm_SendSetHE(-1, ev);
			return;
		}
		for (i = 0; i < 4; i++) {
			p = gm_LookupEntityRecordById(*(unsigned int*) (ev + 0xbc + i * 4));
			if (p && !gm_IsEntityAtBuilding(p, (char*) rec)) {
				*(unsigned int*) (ev + 0x70) = 2;
				gm_AddTime(ev + 0x52, 0, 5, 0);
				*(unsigned int*) (ev + 0x84) = cm_SendSetHE(2, ev);
				return;
			}
		}
		if (rec->slot_index.u16 != 0xffff) {
			slot = (char*) gm_EntitySlotTable + rec->slot_index.u16 * 0x21c;
			i = 0;
			left = 0;
			found = 0;
			best = 1000.0f;
			for (n = 0; n < 16; n++) {
				picks[n] = -1;
			}
			nent = 0;
			ent = (char*) gm_EntitySlotTable + 0x16c;
			do {
				if (nent >= 16) {
					break;
				}
				if (*(unsigned char*) (ent - 0x16a) == 0 && *(void**) ent == rec) {
					scores[nent] = 1000.0f;
					picks[nent] = i;
					nent++;
				}
				else if (*(unsigned char*) (ent - 0x16a) == 1 && *(void**) ent == rec) {
					found = ent - 0x16c;
				}
				ent += 0x21c;
				i++;
			} while ((int) ent < (int) ((char*) gm_EntitySlotTable + 0x6556c));
			if (nent == 0) {
				goto after_scan;
			}
			f = gm_RandomFloat01Squared();
			if (f > flt_0_8) {
				f = 1.0f;
			}
			f = f * nent;
			if (f > 1.0f) {
			}
			else {
				f = 1.0f;
			}
			count = f;
			for (n = 0; n < count; n++) {
				left = 1;
				scores[n] = gm_ApplyPlagueInfection((char*) gm_EntitySlotTable + picks[n] * 0x21c);
			}
			p = found;
			if (found && !gm_RandomMod(8)) {
				best = gm_ApplyPlagueInfection(found);
				left = 1;
			}
			if (!gm_RandomMod(0x100)) {
				gm_ApplyPlagueInfection(slot);
			}
			if (left) {
				he_NotifyPlagueInfection(slot, (char*) rec);
			}
			for (n = 0; n < count; n++) {
				if (scores[n] < g_6640b4) {
					he_ResolveAccidentOutcome(
						ev,
						(char*) gm_EntitySlotTable + picks[n] * 0x21c,
						slot,
						(char*) rec,
						1,
						scores[n]
					);
				}
			}
			if (best < g_6640b4) {
				he_ResolveAccidentOutcome(ev, found, slot, (char*) rec, 1, best);
			}
		}
	after_scan:
		state = --((HE_ACTION_RECORD*) ev)->f_ac.s32;
		if (state <= 0) {
			gm_ResolveEntityById((char**) &rec, 0, 0, ((HE_ACTION_RECORD*) ev)->f_d0.u32);
			if (!rec) {
				*(unsigned int*) (ev + 0x84) = cm_SendSetHE(-1, ev);
				return;
			}
			count = 0;
			for (i = 0; i < 4; i++) {
				p = gm_LookupEntityRecordById(*(unsigned int*) (ev + 0xbc + i * 4));
				if (p) {
					cm_SendCancelCharacterActions(*(unsigned int*) ((char*) p + 4));
					ch_StartMovement(*(unsigned int*) ((char*) p + 4), rec->entity_id.u32, -1, 0, 1, s_6a5b84);
					count++;
				}
			}
			gm_AddTime(ev + 0x52, 0, count > 0 ? 1 : 10, 0);
			*(unsigned int*) (ev + 0x84) = cm_SendSetHE(3, ev);
			return;
		}
		*(unsigned int*) (ev + 0x84) = cm_SendSetHE(1, ev);
		break;
	case 3: /* wait at target */
		gm_AddTime(ev + 0x52, 0, 5, 0);
		gm_ResolveEntityById((char**) &rec, 0, 0, ((HE_ACTION_RECORD*) ev)->f_d0.u32);
		if (!rec) {
			*(unsigned int*) (ev + 0x84) = cm_SendSetHE(-1, ev);
			return;
		}
		for (i = 0; i < 4; i++) {
			p = gm_LookupEntityRecordById(*(unsigned int*) (ev + 0xbc + i * 4));
			if (p && !gm_IsEntityAtBuilding(p, (char*) rec)) {
				*(unsigned int*) (ev + 0x70) = 3;
				gm_AddTime(ev + 0x52, 0, 5, 0);
				*(unsigned int*) (ev + 0x84) = cm_SendSetHE(3, ev);
				return;
			}
		}
		*(unsigned int*) (ev + 0x84) = cm_SendSetHE(-1, ev);
		return;
	}
}
