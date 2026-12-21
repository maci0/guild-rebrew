/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
/* clang-format on */
extern unsigned char g_slot_table[];
float gm_RandomFloat01(void);
void cm_RequestCopyEntityData(int, int, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void cm_RequestChangeBits(int, int, int, int, int);
void gm_ModifyHealth(int, int);
void io_FormatTextBuffer(char*, int, ...);
int he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
int he_MessageBoxQuickjump(int, int, char*, unsigned char, int, int, int, char*, char*);
int d2_ShowModalMessageBox(char*, int);

/* Inferred name; native Gold guild-uprising command handler. */
/* ADDRESS: GOLD 0x004e9a00 */
/* ADDRESS: GOLDDE 0x004e9a00 */
int gm_ApplyZunftUprising(char* e, int* msg)
{
	BUILDING_RECORD* h;
	int cnt;
	char buf[0x400];
	float f;
	int amount;
	int i;

	if (msg[0] != 2) {
		return 0;
	}
	gm_ResolveEntityById((void**) (&h), 0, 0, msg[1]);
	if (h == 0) {
		return 0;
	}
	if (h->slot_index.u16 == *(unsigned short*) e || h->slot_index.u16 == 0xffff) {
		return 0;
	}
	f = gm_GetEntitySkill(e, 4);
	amount = (((gm_RandomFloat01() + 1.0f) * f * 15.0f + 5.0) * 2.55f);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) (e + 4), (*(char*) &gm_ActiveTownIndex), msg[2]);
	for (i = 0, cnt = 0; i < 0x300; i++) {
		if (((ENTITY_RECORD_VIEW*) ((char*) g_slot_table))[i].entity_index != 0xffff &&
			(*(char**) &((ENTITY_RECORD_VIEW*) ((char*) g_slot_table))[i].ptr_16c) == ((char*) h) &&
			h->slot_index.u16 != i) {
			cm_RequestCopyEntityData(
				((ENTITY_RECORD_VIEW*) ((char*) g_slot_table))[h->slot_index.u16].entity_id,
				((ENTITY_RECORD_VIEW*) ((char*) g_slot_table))[i].entity_id,
				-amount,
				1
			);
			cnt++;
		}
	}
	if (cnt != 0) {
		amount = (int) ((float) msg[2] / cnt) + 0x20;
		for (i = 0; i < 0x300; i++) {
			if (((ENTITY_RECORD_VIEW*) ((char*) g_slot_table))[i].entity_index != 0xffff &&
				(*(char**) &((ENTITY_RECORD_VIEW*) ((char*) g_slot_table))[i].ptr_16c) == ((char*) h) &&
				h->slot_index.u16 != i) {
				cm_RequestTransferCurrencyNoKill(
					((ENTITY_RECORD_VIEW*) ((char*) g_slot_table))[i].entity_id,
					-1,
					(*(char*) &gm_ActiveTownIndex),
					amount
				);
			}
		}
	}
	gm_ModifyHealth(*(int*) (e + 4), -5);
	cm_RequestChangeBits(*(int*) (e + 4), 0x1c8, 4, 0x8000000, 0);
	if (((ENTITY_RECORD_VIEW*) ((char*) g_slot_table))[h->slot_index.u16].entity_type == 7 ||
		((ENTITY_RECORD_VIEW*) ((char*) g_slot_table))[h->slot_index.u16].entity_type == 6) {
		io_FormatTextBuffer(buf, 0x1663, h);
		he_MessageBoxQuickjump(
			((ENTITY_RECORD_VIEW*) ((char*) g_slot_table))[h->slot_index.u16].entity_id,
			-1,
			buf,
			0,
			0x5fb,
			h->entity_id.s32,
			-1,
			0,
			""
		);
	}
	io_FormatTextBuffer(buf, 0x1662, h->slot_index.u16, h);
	for (i = 0; i < 0x300; i++) {
		if ((((ENTITY_RECORD_VIEW*) ((char*) g_slot_table))[i].entity_type == 7 ||
			 ((ENTITY_RECORD_VIEW*) ((char*) g_slot_table))[i].entity_type == 6) &&
			*(int*) (e + 4) != ((ENTITY_RECORD_VIEW*) ((char*) g_slot_table))[i].entity_id &&
			((ENTITY_RECORD_VIEW*) ((char*) g_slot_table))[i].entity_id !=
				((ENTITY_RECORD_VIEW*) ((char*) g_slot_table))[h->slot_index.u16].entity_id) {
			he_PostEntityMessage(((ENTITY_RECORD_VIEW*) ((char*) g_slot_table))[i].entity_id, -1, buf, 0, 0x5fd, "");
		}
	}
	if (e[2] == 6) {
		io_FormatTextBuffer(buf, 0x1661, h->slot_index.u16, h);
		d2_ShowModalMessageBox(buf, 0);
	}
	return 1;
}
