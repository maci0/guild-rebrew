#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/client_types.h"
/* Dark corner dialog ("Dunkle Ecke"). Resolves the current target, offers
 * the neighbouring entities as the next target and books the skill checks
 * that decide whether the corner stays dark. */

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern const int ai_SlotSearchStepTable[];
extern char* cm_PacketDeltaBase;
extern char str_empty[];
typedef struct BuildingRow557460 {
	unsigned char kind;
	char fields[0x24c];
} BuildingRow557460;

int cm_GetCommandStatus(int h);
int* cm_GetCommandResult(int h);
int cm_SendSetHE(int a, char* dlg);
void cm_SendCancelCharacterActions(int a);
void ch_StartMovement(int a, int b, int c, int d, int e, char* s);
void he_FreeAction(char* dlg);
void gm_ResolveEntityById(int* out, int existing, int static_ptr, int entity_id);
int gm_IsEntityAtBuilding(char* e, char* h);
char* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
int gm_CompareGameTime(char* first_time, char* second_time);
void gm_AddTime(int* r, int a, int b, int c);
float gm_GetEntitySkill(char* e, int i);
float gm_RandomFloat01(void);
unsigned short gm_RandomMod(int n);
void cm_RequestLinkEvidence(int a, int b);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* ADDRESS: GOLDTL 0x00557460 */
/* ADDRESS: GOLDDETL 0x0053d7c0 */
/* ADDRESS: GOLDDE 0x0054f160 */
/* ADDRESS: GOLD 0x0054f3b0 */
void he_RunDunkleEcke(char* dlg)
{
	char* dlg_local = dlg;
	BUILDING_RECORD* hit;
	char text[0x400];

	if (((HE_ACTION_RECORD*) dlg_local)->action_state == -1 || ((HE_ACTION_RECORD*) dlg_local)->action_state == -2) {
		if (((HE_ACTION_RECORD*) dlg_local)->flags.u8 & 2) {
			ENTITY_SLOT* e;

			e = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) dlg_local)->f_ac.s32);
			if (e != 0) {
				cm_SendCancelCharacterActions(e->entity_id.s32);
				cm_RequestKillSpieler(e->entity_id.s32, 1);
			}
		}
		he_FreeAction(dlg_local);
		return;
	}
	if (((HE_ACTION_RECORD*) dlg_local)->flags.u8 & 4) {
		return;
	}
	if (((HE_ACTION_RECORD*) dlg_local)->pending_command_id != -1) {
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) dlg_local)->pending_command_id) == 0) {
			return;
		}
	}
	switch (((HE_ACTION_RECORD*) dlg_local)->action_state) {
	case 0: {
		int* p;
		int v;

		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) dlg_local)->f_ac.s32) == 1) {
			p = cm_GetCommandResult(((HE_ACTION_RECORD*) dlg_local)->f_ac.s32);
			v = *(int*) ((char*) p + 4);
			((HE_ACTION_RECORD*) dlg_local)->f_ac.s32 = v;
			gm_AddTime((int*) (dlg_local + 0x52), 0, 1, 0);
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(1, dlg_local);
			return;
		}
		gm_AddTime((int*) (dlg_local + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(4, dlg_local);
		return;
	}
	case 1: {
		int scan;
		int tries;
		BUILDING_PROTOTYPE* proto;
		unsigned int mask;
		unsigned int mask2;
		ENTITY_SLOT* e;

		scan = ((HE_ACTION_RECORD*) dlg_local)->f_c4.s32;
		tries = 0x100;
		do {
			mask = 0;
			hit = (BUILDING_RECORD*) (lpGebaeudeINST + scan * 0xa9);
			proto = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[hit->type.u8];
			mask2 = 0;
			if (proto->category > 0x1f) {
				mask2 = 1 << (proto->category - 0x20);
			}
			else {
				mask = 1 << proto->category;
			}
			if ((mask & 0xa7fcc3a6) || (mask2 & 1)) {
				if (hit->entity_id.s32 != ((HE_ACTION_RECORD*) dlg_local)->f_b0) {
					break;
				}
			}
			hit = 0;
			tries--;
			scan = (scan + ((HE_ACTION_RECORD*) dlg_local)->f_c8.s32) % 0x100;
		} while (tries != 0);
		scan = (scan + ((HE_ACTION_RECORD*) dlg_local)->f_c8.s32) % 0x100;
		((HE_ACTION_RECORD*) dlg_local)->f_c4.s32 = scan;
		if (hit == 0) {
			gm_AddTime((int*) (dlg_local + 0x52), 0, 1, 0);
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(-1, dlg_local);
			return;
		}
		io_FormatTextBuffer(text, (int) "Dunkle Ecke: next target = %G", (void*) hit);
		e = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) dlg_local)->f_ac.s32);
		if (e != 0) {
			cm_SendCancelCharacterActions(e->entity_id.s32);
			ch_StartMovement(e->entity_id.s32, hit->entity_id.s32, -1, 0, 1, "Dunkle Ecke");
			gm_AddTime((int*) (dlg_local + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) dlg_local)->f_b8 = hit->entity_id.s32;
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(2, dlg_local);
			return;
		}
		gm_AddTime((int*) (dlg_local + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(-1, dlg_local);
		return;
	}
	case 2: {
		char* e;
		float f;

		gm_ResolveEntityById((int*) &hit, 0, 0, ((HE_ACTION_RECORD*) dlg_local)->f_b8);
		gm_AddTime((int*) (dlg_local + 0x52), 0, 5, 0);
		if (hit == 0) {
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(-1, dlg_local);
			return;
		}
		e = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) dlg_local)->f_ac.s32);
		if (e == 0) {
			gm_AddTime((int*) (dlg_local + 0x52), 0, 1, 0);
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(-1, dlg_local);
			return;
		}
		if (gm_IsEntityAtBuilding(e, (char*) hit) == 0) {
			((HE_ACTION_RECORD*) dlg_local)->action_state = 2;
			gm_AddTime((int*) (dlg_local + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(2, dlg_local);
			return;
		}
		((HE_ACTION_RECORD*) dlg_local)->f_bc = ((HE_ACTION_RECORD*) dlg_local)->f_bc - 1;
		f = gm_GetEntitySkill(gm_EntitySlotTable + hit->slot_index.u16 * 0x21c, 2);
		if (((HE_ACTION_RECORD*) dlg_local)->f_c0 < 1) {
			((HE_ACTION_RECORD*) dlg_local)->f_c0 = ((HE_ACTION_RECORD*) dlg_local)->f_c0 + 1;
		}
		else {
			((HE_ACTION_RECORD*) dlg_local)->f_c0 += (gm_RandomFloat01() * 0.5f < f);
		}
		if (((HE_ACTION_RECORD*) dlg_local)->f_c0 > 2) {
			((HE_ACTION_RECORD*) dlg_local)->f_bc = 0;
		}
		gm_ResolveEntityById((int*) &hit, 0, 0, ((HE_ACTION_RECORD*) dlg_local)->f_b0);
		if (hit == 0 || hit->slot_index.u16 == 0xffff) {
			goto fail;
		}
		if (((HE_ACTION_RECORD*) dlg_local)->f_bc <= 0) {
			cm_SendCancelCharacterActions(((ENTITY_SLOT*) e)->entity_id.s32);
			ch_StartMovement(
				((ENTITY_SLOT*) e)->entity_id.s32,
				hit->entity_id.s32,
				((HE_ACTION_RECORD*) dlg_local)->f_b4.s32,
				0,
				0,
				"Dunkle Ecke"
			);
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(3, dlg_local);
			return;
		}
		((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(1, dlg_local);
		return;
	}
	case 3: {
		char* e;
		char* rec;
		int found[3];
		int idx;
		int step;
		int tries;
		int i;
		int j;

		gm_AddTime((int*) (dlg_local + 0x52), 0, 5, 0);
		gm_ResolveEntityById((int*) &hit, 0, 0, ((HE_ACTION_RECORD*) dlg_local)->f_b0);
		if (hit != 0 && hit->slot_index.u16 != 0xffff) {
			e = (char*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) dlg_local)->f_ac.s32);
			if (e != 0 && gm_IsEntityAtBuilding(e, (char*) hit) == 0) {
				((HE_ACTION_RECORD*) dlg_local)->action_state = 3;
				gm_AddTime((int*) (dlg_local + 0x52), 0, 5, 0);
				((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(3, dlg_local);
				return;
			}
			((HE_ACTION_RECORD*) dlg_local)->f_c0 = MAX(MIN(((HE_ACTION_RECORD*) dlg_local)->f_c0, 3), 0);
			if (((HE_ACTION_RECORD*) dlg_local)->f_c0 != 0) {
				found[0] = -1;
				found[1] = -1;
				found[2] = -1;
				idx = (unsigned short) gm_RandomMod(0x200);
				step = ai_SlotSearchStepTable[gm_RandomMod(8) & 0xffff];
				tries = 0x200;
				i = 0;
				do {
					if (i >= ((HE_ACTION_RECORD*) dlg_local)->f_c0) {
						break;
					}
					if (cm_CrimeRecords[idx].id != -1 && cm_CrimeRecords[idx].state == 1 &&
						cm_CrimeRecords[idx].target_id !=
							*(int*) (gm_EntitySlotTable + hit->slot_index.u16 * 0x21c + 4) &&
						gm_CompareGameTime(dlg_local + 0x44, cm_CrimeRecords[idx].timestamp) != 1) {
						found[i] = cm_CrimeRecords[idx].id;
						i++;
					}
					tries--;
					idx = (idx + step) % 0x200;
				} while (tries != 0);
				((HE_ACTION_RECORD*) dlg_local)->f_c0 = i;
				j = 0;
				while (j < i) {
					cm_RequestLinkEvidence(found[j], *(int*) (gm_EntitySlotTable + hit->slot_index.u16 * 0x21c + 4));
					j++;
				}
				rec = gm_QueryEntities(hit->object_list_head.s32, 2, 6, 0, 0x12c);
				if (rec != 0) {
					cm_BeginPacketFieldDelta(rec, *(int*) (rec + 2));
					j = 0;
					do {
						((void (*)(int, int, unsigned short, void*)) cm_AppendPacketFieldDelta)(
							4,
							1,
							(unsigned short) (rec + 0x1c + j * 4 - cm_PacketDeltaBase),
							&found[j]
						);
						j++;
					} while (j < 3);
					cm_RequestChangeAttribute();
				}
			}
			if (((HE_ACTION_RECORD*) dlg_local)->f_c0 != 0) {
				io_FormatTextBuffer(text, 0x18a9);
				((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)(
					*(int*) (gm_EntitySlotTable + hit->slot_index.u16 * 0x21c + 4),
					-1,
					text,
					0,
					0x5ec,
					hit->entity_id.s32,
					((HE_ACTION_RECORD*) dlg_local)->f_b4.s32,
					0,
					str_empty
				);
			}
			else {
				io_FormatTextBuffer(text, 0x18aa);
				((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)(
					*(int*) (gm_EntitySlotTable + hit->slot_index.u16 * 0x21c + 4),
					-1,
					text,
					0,
					0x5ec,
					hit->entity_id.s32,
					((HE_ACTION_RECORD*) dlg_local)->f_b4.s32,
					0,
					str_empty
				);
			}
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(-1, dlg_local);
			break;
		}
	fail:
		((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(-1, dlg_local);
		return;
	}
	case 4: {
		char* rec;
		int found[3];
		int idx;
		int step;
		int tries;
		int i;
		int j;
		int k;
		float f;

		gm_ResolveEntityById((int*) &hit, 0, 0, ((HE_ACTION_RECORD*) dlg_local)->f_b0);
		if (hit != 0 && hit->slot_index.u16 != 0xffff) {
			((HE_ACTION_RECORD*) dlg_local)->f_c0 = 0;
			k = 3;
			do {
				f = gm_GetEntitySkill(gm_EntitySlotTable + hit->slot_index.u16 * 0x21c, 2);
				((HE_ACTION_RECORD*) dlg_local)->f_c0 =
					((HE_ACTION_RECORD*) dlg_local)->f_c0 + (gm_RandomFloat01() * 0.66f < f);
				k--;
			} while (k != 0);
			if (((HE_ACTION_RECORD*) dlg_local)->f_c0 != 0) {
				found[0] = -1;
				found[1] = -1;
				found[2] = -1;
				idx = (unsigned short) gm_RandomMod(0x200);
				step = ai_SlotSearchStepTable[gm_RandomMod(8) & 0xffff];
				tries = 0x200;
				i = 0;
				do {
					if (i >= ((HE_ACTION_RECORD*) dlg_local)->f_c0) {
						break;
					}
					if (cm_CrimeRecords[idx].id != -1 && cm_CrimeRecords[idx].state == 1 &&
						cm_CrimeRecords[idx].target_id !=
							*(int*) (gm_EntitySlotTable + hit->slot_index.u16 * 0x21c + 4) &&
						gm_CompareGameTime(dlg_local + 0x44, cm_CrimeRecords[idx].timestamp) != 1) {
						found[i] = cm_CrimeRecords[idx].id;
						i++;
					}
					tries--;
					idx = (idx + step) % 0x200;
				} while (tries != 0);
				((HE_ACTION_RECORD*) dlg_local)->f_c0 = i;
				j = 0;
				while (j < i) {
					cm_RequestLinkEvidence(found[j], *(int*) (gm_EntitySlotTable + hit->slot_index.u16 * 0x21c + 4));
					j++;
				}
				rec = gm_QueryEntities(hit->object_list_head.s32, 2, 6, 0, 0x12c);
				if (rec != 0) {
					cm_BeginPacketFieldDelta(rec, *(int*) (rec + 2));
					j = 0;
					do {
						((void (*)(int, int, unsigned short, void*)) cm_AppendPacketFieldDelta)(
							4,
							1,
							(unsigned short) (rec + 0x1c + j * 4 - cm_PacketDeltaBase),
							&found[j]
						);
						j++;
					} while (j < 3);
					cm_RequestChangeAttribute();
				}
			}
			if (((HE_ACTION_RECORD*) dlg_local)->f_c0 != 0) {
				io_FormatTextBuffer(text, 0x18a9);
				((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)(
					*(int*) (gm_EntitySlotTable + hit->slot_index.u16 * 0x21c + 4),
					-1,
					text,
					0,
					0x5ec,
					hit->entity_id.s32,
					((HE_ACTION_RECORD*) dlg_local)->f_b4.s32,
					0,
					str_empty
				);
				*(pos14_7f4c00*) (dlg_local + 0x52) = gm_GameTime;
			}
			else {
				io_FormatTextBuffer(text, 0x18aa);
				((void (*)(int, int, char*, int, int, int, int, int, char*)) he_MessageBoxQuickjump)(
					*(int*) (gm_EntitySlotTable + hit->slot_index.u16 * 0x21c + 4),
					-1,
					text,
					0,
					0x5ec,
					hit->entity_id.s32,
					((HE_ACTION_RECORD*) dlg_local)->f_b4.s32,
					0,
					str_empty
				);
				*(pos14_7f4c00*) (dlg_local + 0x52) = gm_GameTime;
			}
			((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(-1, dlg_local);
			return;
		}
		((HE_ACTION_RECORD*) dlg_local)->pending_command_id = cm_SendSetHE(-1, dlg_local);
		return;
	}
	}
}
