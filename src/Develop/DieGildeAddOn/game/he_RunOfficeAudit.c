#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
typedef struct EvRec EvRec;
struct EvRec {
	unsigned char f00;
	char pad0[3];
	int id;
	unsigned char kind;
	char pad1[15];
};
#include "Develop/DieGildeAddOn/game/client_actions.h"
extern unsigned char g_entity_base[];
extern char gm_EntityIdField[];
extern char gm_SlotTableKindView[];
extern char str_empty[];
extern char gm_CityDisplayNames[];
int amt_GetRoleTemplate(int, int*);
int amt_FindOfficeSlotsByKind(int, int, EvRec*);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
unsigned short gm_RandomMod(unsigned short);
int amt_SendOfficeCommand(unsigned char, unsigned char*, unsigned char*, int, int);
void cm_RequestCopyEntityData(int, int, int, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);
void io_FormatTextBuffer(void*, int, ...);
void gm_AddTime(void*, int, int, int);
void he_FreeAction(void*);

/* ADDRESS: GOLDTL 0x0055a0b0 */
/* ADDRESS: GOLDDETL 0x005403f0 */
/* ADDRESS: GOLDDE 0x00551d70 */
void he_RunOfficeAudit(char* action)
{
	int cnt;
	int i;
	unsigned short b;
	int idx;
	int n;
	int office_id;
	int tmp[6];
	EvRec arr[6];
	char buf[0x800];
	unsigned char* p;
	unsigned char* r;
	ENTITY_SLOT* office_holder;

	idx = ((HE_ACTION_RECORD*) action)->action_state;
	if (idx == 0xc) {
		if (((HE_ACTION_RECORD*) action)->f_ac.s32 == 0) {
			io_FormatTextBuffer(buf, 0x10bc, (unsigned char*) gm_CityDisplayNames + gm_ActiveTownIndex * 0x2f4);
		}
		else {
			io_FormatTextBuffer(buf, 0x10be, (unsigned char*) gm_CityDisplayNames + gm_ActiveTownIndex * 0x2f4);
		}
		p = (unsigned char*) gm_SlotTableKindView;
		do {
			if (*p == 6 || *p == 7) {
				he_PostEntityMessage(*(unsigned int*) (p + 2), -1, buf, 0x20, 0x600, str_empty);
			}
			p += 0x21c;
		} while ((int) p < ((int) g_entity_base + 0x2));
		((HE_ACTION_RECORD*) action)->action_state = 0;
		gm_AddTime((unsigned char*) action + 0x52, 1, 0, 0);
		return;
	}
	else {
		if (idx >= 0 && idx < 6) {
			cnt = amt_FindOfficeSlotsByKind(*(int*) (action + 0xb0 + idx * 4), 6, arr);
			for (i = 0, r = (unsigned char*) arr; i < cnt; i++) {
				office_id = *(int*) (r + 4);
				office_holder = gm_LookupEntityRecordById(office_id);
				if (office_holder != 0 && amt_GetRoleTemplate(r[8], tmp)) {
					if (((HE_ACTION_RECORD*) action)->f_ac.s32 == 1 &&
						((unsigned char) *(tmp + 2) == 9 || ((*(2 + tmp)) & 0xFF) == 6)) {
						if ((short) gm_RandomMod(3) != 0) {
							amt_SendOfficeCommand(*r, 0, 0, 4, 0xff);
						}
					}
					if (office_holder->entity_state.u8 != 3) {
						n = 0;
						p = (unsigned char*) gm_EntityIdField;
						do {
							if (*(unsigned int*) (p + 0x168) != 0 &&
								*(unsigned int*) p != office_holder->entity_id.u32 &&
								*(unsigned short*) (*(unsigned int*) (p + 0x168) + 0x27) ==
									office_holder->entity_index.u16) {
								++n;
								b = (unsigned char) tmp[2] * 3;
								cm_RequestCopyEntityData(
									office_holder->entity_id.s32,
									*(int*) p,
									-(gm_RandomMod(b) + (tmp[2] & 0xff) * 3),
									1
								);
							}
							p += 0x21c;
						} while ((int) p < ((int) g_entity_base + 0x4));
						if (n != 0) {
							if ((office_holder->entity_state.u8 == 6 || office_holder->entity_state.u8 == 7)) {
								if (!(((HE_ACTION_RECORD*) action)->f_ac.s32 != 0)) {
									io_FormatTextBuffer(buf, 0x10bd, office_holder->entity_index.u16);
									he_PostEntityMessage(office_holder->entity_id.s32, -1, buf, 1, 0x5fd, str_empty);
								}
								else {
									io_FormatTextBuffer(buf, 0x10bf, office_holder->entity_index.u16);
									he_PostEntityMessage(office_holder->entity_id.s32, -1, (buf), 1, 0x5fd, str_empty);
								}
							}
						}
					}
				}
				r = r + 0x18;
			}
			(((HE_ACTION_RECORD*) action)->action_state)++;
			gm_AddTime((unsigned char*) action + 0x52, 1, 0, 0);
			return;
		}
		he_FreeAction((unsigned char*) action);
	}
}
