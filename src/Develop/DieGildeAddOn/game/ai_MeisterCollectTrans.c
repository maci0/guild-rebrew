#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h" /* NOLINT(readability-duplicate-include): declares OBJECT_PROTOTYPE for the native build. */

#include <string.h>
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int g_7f4c06;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern char gm_SlotTableKindView[];
extern char gm_EntityIdField[];
extern unsigned char gm_ActiveTownIndex;
extern char* lpGebaeudePROT;
extern unsigned short* lpObjekteINST;
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern char str_ai_MeisterCollectTrans_Check_um_li_li_Uhr[47];
extern char str_ai_MeisterCollectTrans_Transporter_fuer_s_gekauf[53];
extern char str_ai_MeisterCollectTrans_Um_li_li_Uhr_zusaetzliche[81];
extern char str_ai_MeisterCollectTrans_Verlorener_Transporter_wi[79];
typedef struct BuildingRow489250 {
	unsigned char kind;
	char fields[0x246];
	unsigned char capacity;
	char tail[5];
} BuildingRow489250;

int gm_RandomMod(unsigned short);
int gm_ResolveEntityById(void**, void**, int, int);
float eval_ObjektPreis2Credits(int, int);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
void cm_RequestMoveCredits(int, int, char, int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void cm_SendCopyEntityData(void*);
int sprintf(char*, char*, ...);

/* Master AI: counts the transports the master already runs, then reports a
   free transporter (job 0x135/0x136) to the server. */
/* ADDRESS: GOLDTL 0x00489250 */
/* ADDRESS: GOLDDETL 0x00478120 */
/* ADDRESS: GOLD 0x00489ca0 */
/* ADDRESS: GOLDDE 0x00489cb0 */
void ai_MeisterCollectTrans(ENTITY_SLOT* e)
{
	BUILDING_RECORD* found;
	int n136;
	char* slot;
	int count;
	int iter;
	OBJECT_INSTANCE* out2;
	unsigned char pkt[0xf8];
	char buf[0x400];
	BUILDING_PROTOTYPE* row;
	HE_ACTION_RECORD* u;
	int type;
	int id;
	int t;
	unsigned short object_type_id;
	int flags;
	unsigned short tailWord;
	int missing;

	if (((unsigned short) gm_GameTimeHour % 2) != 0) {
		flags = e->f_1b4.s32;
		if (flags & 0x80) {
			return;
		}
		e->f_1b4.s32 = flags | 0x80;
		sprintf(buf, str_ai_MeisterCollectTrans_Check_um_li_li_Uhr, *(unsigned short*) &gm_GameTimeHour, g_7f4c06);
		count = 0;
		n136 = 0;
		slot = (char*) lpObjekteINST;
		iter = 0x5008;
		do {
			object_type_id = *(unsigned short*) slot;
			if (object_type_id != 0 &&
				*(((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(unsigned int) object_type_id])) == 0x1d &&
				*(int*) (slot + 0x1c) == *(int*) (e->home_building.p + 1)) {
				count++;
				if (object_type_id == 0x136) {
					n136++;
				}
				u = he_StartHandlungSearch(2, 0, 0xb, 3, *(int*) (e->home_building.p + 1));
				while (u != 0) {
					if (u->f_ac.s32 == *(int*) (slot + 2)) {
						goto next;
					}
					u = he_fn_Handlung();
				}
				u = he_StartHandlungSearch(2, 0, 0xf, 2, *(unsigned short*) (e->home_building.p + 0x27));
				while (u != 0) {
					if (u->f_ac.s32 == *(int*) (slot + 2)) {
						goto next;
					}
					u = he_fn_Handlung();
				}
				id = *(int*) (slot + 6);
				found = 0;
				while (found == 0 && id != -1) {
					if (!gm_ResolveEntityById((void**) &found, (void**) &out2, 0, id)) {
						id = -1;
					}
					else if (out2 != 0) {
						id = out2->parent_entity_id.s32;
					}
				}
				if (found != 0) {
					if (found != e->home_building.p) {
						memset(pkt, 0, 0xf8);
						pkt[4] = 0xf;
						type = *(int*) (gm_EntityIdField + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c);
						pkt[0x36] = 2;
						((HE_MESSAGE_HEADER*) pkt)->game_time = gm_GameTime;
						((HE_MESSAGE_HEADER*) pkt)->game_time_hour.s32 = gm_GameTimeHour;
						((HE_MESSAGE_HEADER*) pkt)->game_time_slice = gm_GameTimeSliceDword;
						memcpy(&tailWord, &gm_GameTimeTailWord, sizeof(tailWord));
						((HE_MESSAGE_HEADER*) pkt)->f_8.s32 = type;
						((HE_MESSAGE_HEADER*) pkt)->game_time_tail.u16 = tailWord;
						memset(&missing, -1, sizeof(missing));
						id = *(int*) (slot + 2);
						((HE_MESSAGE_HEADER*) pkt)->f_c.s32 = missing;
						*(int*) (pkt + 0x58) = id;
						*(int*) (pkt + 0x5c) = found->entity_id.s32;
						*(int*) (pkt + 0x60) = *(int*) (e->home_building.p + 1);
						*(int*) (pkt + 0xa0) = missing;
						cm_SendCopyEntityData(pkt);
						sprintf(
							buf,
							str_ai_MeisterCollectTrans_Verlorener_Transporter_wi,
							(char*) found + 5,
							e->home_building.p + 5
						);
					}
				}
			}
		next:
			slot += 0x43;
			iter--;
		} while (iter != 0);
		type = *e->home_building.up;
		row = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[type];
		if (row->category == 9) {
			if (count - n136 == 0) {
				t = eval_ObjektPreis2Credits(0x134, 100);
				cm_RequestMoveCredits(
					-1,
					*(int*) (gm_EntityIdField + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c),
					gm_ActiveTownIndex,
					t
				);
				cm_SendSellObjekt(*(int*) (e->home_building.p + 1), -1, 0x134, 1, gm_ActiveTownIndex, 0);
				sprintf(buf, str_ai_MeisterCollectTrans_Transporter_fuer_s_gekauf, e->home_building.p + 5);
				return;
			}
			if (n136 == 0) {
				if (e->f_1c8.s32 & 8) {
					return;
				}
				if (count >= row->level) {
					return;
				}
				if ((unsigned short) gm_RandomMod(0x2ee) >= 2) {
					return;
				}
				t = eval_ObjektPreis2Credits(0x136, 100);
				if (e->ai_spending_budget <= t * 2) {
					return;
				}
				t = eval_ObjektPreis2Credits(0x136, 100);
				cm_RequestMoveCredits(
					-1,
					*(int*) (gm_EntityIdField + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c),
					gm_ActiveTownIndex,
					t
				);
				cm_SendSellObjekt(*(int*) (e->home_building.p + 1), -1, 0x136, 1, gm_ActiveTownIndex, 0);
				sprintf(
					buf,
					str_ai_MeisterCollectTrans_Um_li_li_Uhr_zusaetzliche,
					*(unsigned short*) &gm_GameTimeHour,
					g_7f4c06,
					e->home_building.p + 5
				);
				e->f_1c8.s32 |= 8;
				return;
			}
			else {
				if (e->f_1c8.s32 & 8) {
					return;
				}
				if (count >= row->level) {
					return;
				}
				if ((unsigned short) gm_RandomMod(0x2ee) >= 2) {
					return;
				}
				id = ((unsigned short) gm_RandomMod(8) < 4) ? 0x135 : 0x136;
				t = eval_ObjektPreis2Credits(id, 100);
				if (e->ai_spending_budget <= t * 2) {
					return;
				}
				t = eval_ObjektPreis2Credits(id, 100);
				cm_RequestMoveCredits(
					-1,
					*(int*) (gm_EntityIdField + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c),
					gm_ActiveTownIndex,
					t
				);
				cm_SendSellObjekt(*(int*) (e->home_building.p + 1), -1, id, 1, gm_ActiveTownIndex, 0);
				sprintf(
					buf,
					str_ai_MeisterCollectTrans_Um_li_li_Uhr_zusaetzliche,
					*(unsigned short*) &gm_GameTimeHour,
					g_7f4c06,
					e->home_building.p + 5
				);
				e->f_1c8.s32 |= 8;
				return;
			}
		}
		if (count == 0) {
			if (*(gm_SlotTableKindView + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c) == 6 ||
				*(gm_SlotTableKindView + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c) == 7) {
				if (!(e->f_1b4.s32 & 4)) {
					return;
				}
			}
			t = eval_ObjektPreis2Credits(0x134, 100);
			cm_RequestMoveCredits(
				-1,
				*(int*) (gm_EntityIdField + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c),
				gm_ActiveTownIndex,
				t
			);
			cm_SendSellObjekt(*(int*) (e->home_building.p + 1), -1, 0x134, 1, gm_ActiveTownIndex, 0);
			sprintf(buf, str_ai_MeisterCollectTrans_Transporter_fuer_s_gekauf, e->home_building.p + 5);
			return;
		}
		if (*(gm_SlotTableKindView + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c) == 6 ||
			*(gm_SlotTableKindView + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c) == 7) {
			if (!(e->f_1b4.s32 & 4)) {
				return;
			}
		}
		if (e->f_1c8.s32 & 8) {
			return;
		}
		if (count >= row->level) {
			return;
		}
		if ((unsigned short) gm_RandomMod(0x2ee) >= 2) {
			return;
		}
		t = eval_ObjektPreis2Credits(0x135, 100);
		if (e->ai_spending_budget <= t * 2) {
			return;
		}
		t = eval_ObjektPreis2Credits(0x135, 100);
		cm_RequestMoveCredits(
			-1,
			*(int*) (gm_EntityIdField + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c),
			gm_ActiveTownIndex,
			t
		);
		cm_SendSellObjekt(*(int*) (e->home_building.p + 1), -1, 0x135, 1, gm_ActiveTownIndex, 0);
		sprintf(
			buf,
			str_ai_MeisterCollectTrans_Um_li_li_Uhr_zusaetzliche,
			*(unsigned short*) &gm_GameTimeHour,
			g_7f4c06,
			e->home_building.p + 5
		);
		e->f_1c8.s32 |= 8;
	}
	else {
		e->f_1b4.s32 &= ~0x80;
	}
}
