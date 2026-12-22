/* Float block used by the reward calculation. */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
typedef struct Gfx {
	float f[10];
} Gfx;
/* SIZE 0x28 */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* lpGebaeudePROT;
extern unsigned char gm_ActiveTownIndex;
extern int he_ActivePromptActorId;
extern int gm_GameTime;
extern double dbl_1_5;
extern float flt_0_01;
extern char gm_EntityIdField[];
extern char gm_EntitySlotTable[];
extern int gm_SlotTableKindView[768];

ENTITY_SLOT* gm_LookupEntityRecordById(int id);
BUILDING_RECORD* gm_SearchTable67(int id);
void he_FreeAction(char* e);
void d2_CreateActionPopupSlot(char* e, int a, int b, char* tag, int c);
void d2_SetForm(int dlg, int page);
int io_AppendText(char*, ...);
int gm_CompareGameTime(int* first_time, int second_time);
int gm_CalculateGebaeudeValue(char* e, int n);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int a, int b, int id, int c, int d);
int gm_FindNextFilteredEntity(void);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
void io_FormatTextBuffer(char* buf, int id, ...);
void he_MessageBoxQuickjump(int a, int b, char* text, int c, int d, int e, int f, int g, int h);
void cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask);
void cm_RequestTransferCurrencyNoKill(
	int destination_entity_id,
	int source_entity_id,
	unsigned char slot_kind,
	int amount
);
void cm_SendSetGebBesitzer(int a, int b, int c);

#ifdef REBREW_GOLD
#define OFFER_OWNER_BUILDING(i) (((ENTITY_SLOT*) gm_EntitySlotTable)[(i)].current_building.up)
#define OFFER_ACCEPT_ACTION 0
#else
#define OFFER_OWNER_BUILDING(i) (*(unsigned char**) ((i) * 0x21c + ((int) gm_EntitySlotTable + 0x170)))
#define OFFER_ACCEPT_ACTION 2
#endif
/* ADDRESS: GOLD 0x0055c220 */
/* ADDRESS: GOLDTL 0x00564460 */
/* ADDRESS: GOLDDETL 0x0054a610 */
/* ADDRESS: GOLDDE 0x0055bfd0 */
void he_RunGebaeudeKaufangebot(char* e)
{
	float f;
	float favor;
	int n;
	char buf[1024];
	BUILDING_RECORD* p;
	unsigned char* rec;
	ENTITY_SLOT* q;
	unsigned char type;
	int k;

	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		q = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b4.s32);
		p = gm_SearchTable67(((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (q == 0 || p == 0) {
			he_FreeAction(e);
			return;
		}
		type = *(unsigned char*) (p->owner_slot_index.u16 * 0x21c + (char*) gm_SlotTableKindView);
		if (type == 6 || type == 7) {
			d2_CreateActionPopupSlot(e, 0, 0, "misc\\EventMessagebox_NULL", 0x5ec);
			d2_SetForm(*(int*) (*(char**) (e + 0x74) + 8), 0);
			io_AppendText((char*) (0x17e8), q->entity_index.u16, p, ((HE_ACTION_RECORD*) e)->f_b0);
			((HE_ACTION_RECORD*) e)->action_state = ((HE_ACTION_RECORD*) e)->action_state + 1;
			return;
		}
		if (gm_CompareGameTime((int*) (e + 0x52), (int) &gm_GameTime) >= 0) {
			return;
		}
		f = 15.0f;
		q = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b4.s32);
		p = gm_SearchTable67(((HE_ACTION_RECORD*) e)->f_ac.s32);
		rec = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->type.u8];
		n = gm_CalculateGebaeudeValue((unsigned char*) p, (char) p->condition_percent.u8);
		if ((((BUILDING_PROTOTYPE*) rec)->category) == 2) {
			if (OFFER_OWNER_BUILDING(p->owner_slot_index.u16) != 0 &&
				OFFER_OWNER_BUILDING(p->owner_slot_index.u16) == (unsigned char*) p) {
				f = 5.0f;
			}
			else if (
				OFFER_OWNER_BUILDING(p->owner_slot_index.u16) != 0 &&
				*OFFER_OWNER_BUILDING(p->owner_slot_index.u16) < p->type.u8
			) {
				f = 1.2f;
			}
		}
		else {
			k = 0;
			rec = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->type.u8];
			if (gm_StartFilteredEntitySearch(
					2,
					4,
					*(unsigned short*) (p->owner_slot_index.u16 * 0x21c + gm_EntitySlotTable),
					5,
					((BUILDING_PROTOTYPE*) rec)->category
				) != 0) {
				do {
					k++;
				} while (gm_FindNextFilteredEntity());
			}
			if (k <= 1) {
				type = *(unsigned char*) (p->owner_slot_index.u16 * 0x21c + (char*) gm_SlotTableKindView);
				if (type == 6 || type == 7 || type == 5) {
					f = 8.0f;
				}
				else {
					f = 1.6f;
				}
			}
			else {
				f = 1.6f;
			}
		}
		favor = gm_CalcEntityFavor(q->entity_index.u16, p->owner_slot_index.u16, 1) * flt_0_01;
		f = (dbl_1_5 - favor) * f;
		if (((HE_ACTION_RECORD*) e)->f_b0 > f * n) {
			io_FormatTextBuffer(buf, 0x17e9, p->slot_index.u16, p);
			he_MessageBoxQuickjump(q->entity_id.s32, -1, buf, 0, 0x5ec, p->entity_id.s32, -1, 0, 0);
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 2, 0x200);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (p->owner_slot_index.u16 * 0x21c + gm_EntityIdField),
				q->entity_id.s32,
				gm_ActiveTownIndex,
				((HE_ACTION_RECORD*) e)->f_b0
			);
			if (p->slot_index.s16 == p->owner_slot_index.s16) {
				cm_SendSetGebBesitzer(p->entity_id.s32, q->entity_id.s32, q->entity_id.s32);
			}
			else {
				cm_SendSetGebBesitzer(p->entity_id.s32, q->entity_id.s32, -1);
			}
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0, 2);
		}
		else {
			io_FormatTextBuffer(buf, 0x17ea, p->slot_index.u16, p);
			he_MessageBoxQuickjump(q->entity_id.s32, -1, buf, 0, 0x5ec, p->entity_id.s32, -1, 0, 0);
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0, 0x200);
			d2_CloseActionPopup(e);
			he_FreeAction(e);
		}
		he_FreeAction(e);
		return;
	case 1:
		if (he_ActivePromptActorId != *(int*) (*(char**) (e + 0x74) + 8)) {
			return;
		}
		if (d2_DialogButtonAction == -1) {
			return;
		}
		q = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b4.s32);
		p = gm_SearchTable67(((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (d2_DialogButtonAction == OFFER_ACCEPT_ACTION) {
			io_FormatTextBuffer(buf, 0x17e9, p->slot_index.u16, p);
			he_MessageBoxQuickjump(q->entity_id.s32, -1, buf, 0, 0x5ec, p->entity_id.s32, -1, 0, 0);
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 2, 0x200);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (p->owner_slot_index.u16 * 0x21c + gm_EntityIdField),
				q->entity_id.s32,
				gm_ActiveTownIndex,
				((HE_ACTION_RECORD*) e)->f_b0
			);
			if (p->slot_index.s16 == p->owner_slot_index.s16) {
				cm_SendSetGebBesitzer(p->entity_id.s32, q->entity_id.s32, q->entity_id.s32);
			}
			else {
				cm_SendSetGebBesitzer(p->entity_id.s32, q->entity_id.s32, -1);
			}
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0, 2);
			d2_CloseActionPopup(e);
			he_FreeAction(e);
			return;
		}
		if (d2_DialogButtonAction != 1) {
			return;
		}
		io_FormatTextBuffer(buf, 0x17ea, p->slot_index.u16, p);
		he_MessageBoxQuickjump(q->entity_id.s32, -1, buf, 0, 0x5ec, p->entity_id.s32, -1, 0, 0);
		cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0, 0x200);
		break;
	case -2:
	case -1:
		p = gm_SearchTable67(((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (p != 0) {
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0, 0x200);
		}
		break;
	default:
		return;
	}
	d2_CloseActionPopup(e);
	he_FreeAction(e);
}
