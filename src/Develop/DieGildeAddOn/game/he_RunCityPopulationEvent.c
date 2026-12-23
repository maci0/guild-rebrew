#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"

#include <math.h>
extern char gm_EntitySlotTable[];
#if defined(REBREW_GOLDDETL)
#define CITY_EVENT_SLOT_008 ((int) gm_EntitySlotTable + 0x8)
#define CITY_EVENT_SLOT_16C ((int) gm_EntitySlotTable + 0x16c)
#define CITY_EVENT_SLOT_170 ((int) gm_EntitySlotTable + 0x170)
#else
#define CITY_EVENT_SLOT_008 ((int) gm_EntitySlotTable + 0x8)
#define CITY_EVENT_SLOT_16C ((int) gm_EntitySlotTable + 0x16c)
#define CITY_EVENT_SLOT_170 ((int) gm_EntitySlotTable + 0x170)
#endif
extern int lpGebaeudeINST;
extern int lpGebaeudePROT;
extern unsigned char gm_ActiveTownIndex;
extern char gm_GameTime[];

void he_FreeAction(char*);
int gm_AddTime(char*, int, int, int);
int cm_SendSetHE(int, char*);
float gm_GetCityStatsSummary(char*);
double gm_RandomFloat01(void);
unsigned short gm_RandomMod(int);
int cm_RequestAllocSpieler(unsigned char, int, int, short, int, char, char, char);
int cm_GetCommandStatus(int);
char* cm_GetCommandResult(int);
void cm_RequestSetWohnsitz(int, int);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_RequestChangeAttribute(void);
int gm_GetBuildingSlotLimits(int, int*);
float gm_ApplyEntityHealthDelta(unsigned short, int);

#pragma pack(push, 1)
typedef struct {
	int a;
	int b;
	int c;
	short d;
} UIPos;
#pragma pack(pop)
extern char gm_EntityIdField[];
extern char gm_EntitySlotTable[];
extern int gm_SlotTableKindView[768];

#define COPY_UI(q) *(UIPos*) ((q) + 0x52) = *(UIPos*) ((char*) gm_GameTime)

/* ADDRESS: GOLDTL 0x00556170 */
/* ADDRESS: GOLDDETL 0x0053c520 */
/* ADDRESS: GOLDDE 0x0054dec0 */
/* ADDRESS: GOLD 0x0054e110 */
void he_RunCityPopulationEvent(char* p)
{
	float ts[0xa];
	int limits[2];
	int initial_side;
	int initial_entity_state;
	char* obj;
	int state;
	float f;

	state = ((HE_ACTION_RECORD*) p)->action_state;
	if (state == -1 || state == -2) {
		he_FreeAction(p);
		return;
	}
	if (((HE_ACTION_RECORD*) p)->flags.u8 & 4) {
		return;
	}
	switch (state) {
	case 0:
		((HE_ACTION_RECORD*) p)->f_b4.s32 = 0;
		((HE_ACTION_RECORD*) p)->f_ac.s32 = 0;
		*(float*) (p + 0xb0) = *(float*) (p + 0xb0) * 0.0f;
		gm_AddTime(p + 0x52, 0, 0, 5);
		((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(1, p);
		break;
	case 1:
		gm_GetCityStatsSummary((char*) ts);
		f = (float) (((int*) ts)[8] - ((int*) ts)[4]) / (float) ((int*) ts)[8];
		*(float*) (p + 0xb0) = 1.0f - f;
		((HE_ACTION_RECORD*) p)->f_b4.f32 = f / (float) (((HE_ACTION_RECORD*) p)->f_ac.s32 + 2);
		gm_AddTime(p + 0x52, 1, 0, 0);
		if (ts[3] < 0.1) {
			*(float*) (p + 0xb0) = (2.0f - ts[9]) * *(float*) (p + 0xb0);
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(2, p);
			return;
		}
		else if (0.3 < ts[3]) {
			*(float*) (p + 0xb0) = fabs((ts[9] + 1.0f) * *(float*) (p + 0xb0));
			((HE_ACTION_RECORD*) p)->f_b4.f32 = fabs(((HE_ACTION_RECORD*) p)->f_b4.f32);
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(6, p);
			return;
		}
		COPY_UI(p);
		((HE_ACTION_RECORD*) p)->f_56.s16 = 0xf;
		((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(7, p);
		break;
	case 2:
		if (*(unsigned short*) (gm_GameTime + 4) >= 0x14) {
			COPY_UI(p);
			((HE_ACTION_RECORD*) p)->f_58 += 1;
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(7, p);
			return;
		}
		f = gm_RandomFloat01();
		if (f > *(float*) (p + 0xb0)) {
			((HE_ACTION_RECORD*) p)->f_b8 = -1;
			((HE_ACTION_RECORD*) p)->f_b8 = cm_RequestAllocSpieler(0xff, -1, -1, gm_RandomMod(0xc) + 0xf, -1, 0, 0, 2);
			COPY_UI(p);
			gm_AddTime(p + 0x52, 0, 0, 1);
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(3, p);
			return;
		}
		*(float*) (p + 0xb0) -= ((HE_ACTION_RECORD*) p)->f_b4.f32;
		COPY_UI(p);
		gm_AddTime(p + 0x52, 1, 0, 0);
		((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(2, p);
		break;
	case 3: {
		int n;
		int found;
		int v;
		int i;
		BUILDING_RECORD* ent;
		int type;
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) p)->f_b8) == 0) {
			COPY_UI(p);
			gm_AddTime(p + 0x52, 0, 0, 1);
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(3, p);
			return;
		}
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) p)->f_b8) == 2) {
			gm_AddTime(p + 0x52, 1, 0, 0);
			((HE_ACTION_RECORD*) p)->f_b8 = -1;
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(6, p);
			return;
		}
		obj = cm_GetCommandResult(((HE_ACTION_RECORD*) p)->f_b8);
		ent = 0;
		initial_side = gm_RandomMod(2);
		initial_entity_state = 0;
		if (obj == 0) {
			gm_AddTime(p + 0x52, 1, 0, 0);
			((HE_ACTION_RECORD*) p)->f_b8 = -1;
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(6, p);
			return;
		}
		found = 0;
		n = 0x100;
		v = gm_RandomMod(0x100);
		while (!found && n) {
			ent = (BUILDING_RECORD*) (lpGebaeudeINST + v * 0xa9);
			type = ent->type.u8;
			if ((char) ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[type].category == 1 &&
				gm_GetBuildingSlotLimits(type, limits) != 0 && ent->f_65.u8 < (unsigned short) limits[0]) {
				found = 1;
			}
			n--;
			v = (v + 1) % 0x100;
		}
		if (found) {
			cm_RequestSetWohnsitz(*(int*) (obj + 4), ent->entity_id.s32);
		}
		i = gm_RandomMod(0x32);
		cm_RequestTransferCurrencyNoKill(*(int*) (obj + 4), -1, gm_ActiveTownIndex, (i + 0x33) * 0x20);
		cm_BeginPacketFieldDelta(obj, *(int*) (obj + 4));
		cm_AppendPacketFieldDelta(1, 1, 2, &initial_entity_state);
		cm_AppendPacketFieldDelta(1, 1, 0xc, &initial_side);
		cm_RequestChangeAttribute();
		COPY_UI(p);
		gm_AddTime(p + 0x52, 1, 0, 0);
		((HE_ACTION_RECORD*) p)->f_ac.s32 += 1;
		((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(1, p);
		break;
	}
	case 6: {
		int v;
		int n;
		int key;
		if (*(unsigned short*) (gm_GameTime + 4) >= 0x14) {
			COPY_UI(p);
			((HE_ACTION_RECORD*) p)->f_58 += 1;
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(7, p);
			return;
		}
		f = gm_RandomFloat01();
		if (f > *(float*) (p + 0xb0)) {
			v = gm_RandomMod(0x300);
			n = 0x300;
			do {
				key = v * 0x21c;
				if (*(unsigned short*) (key + gm_EntitySlotTable) != 0xffff &&
					*(char*) (key + CITY_EVENT_SLOT_008) != 0 && *(key + (char*) gm_SlotTableKindView) == 0 &&
					*(int*) (key + CITY_EVENT_SLOT_16C) == 0) {
					gm_ApplyEntityHealthDelta(v, -2000);
					((HE_ACTION_RECORD*) p)->f_ac.s32 += 1;
					break;
				}
				n--;
				v = (v + 1) % 0x300;
			} while (n != 0);
			((HE_ACTION_RECORD*) p)->f_b8 = -1;
			COPY_UI(p);
			gm_AddTime(p + 0x52, 0, 0x1e, 0);
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(1, p);
			return;
		}
		*(float*) (p + 0xb0) -= ((HE_ACTION_RECORD*) p)->f_b4.f32;
		COPY_UI(p);
		gm_AddTime(p + 0x52, 1, 0, 0);
		((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(6, p);
		break;
	}
	case 7: {
		int i;
		BUILDING_RECORD* ent;
		int found;
		int v;
		int n;
		int idx;
		int type;
		int key;
		ent = 0;
		v = gm_RandomMod(0x300);
		n = 0x300;
		do {
			key = v * 0x21c;
			if (*(unsigned short*) (key + gm_EntitySlotTable) != 0xffff && *(char*) (key + CITY_EVENT_SLOT_008) != 0 &&
				((*(key + (char*) gm_SlotTableKindView) == 0 && *(int*) (key + CITY_EVENT_SLOT_170) == 0) ||
				 (*(key + (char*) gm_SlotTableKindView) == 1 && *(int*) (key + CITY_EVENT_SLOT_170) == 0))) {
				found = 0;
				i = 0x100;
				idx = gm_RandomMod(0x100);
				while (!found && i) {
					ent = (BUILDING_RECORD*) (lpGebaeudeINST + idx * 0xa9);
					type = ent->type.u8;
					if ((char) ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[type].category == 1 &&
						gm_GetBuildingSlotLimits(type, limits) != 0 && ent->f_65.u8 < (unsigned short) limits[0]) {
						found = 1;
					}
					i--;
					idx = (idx + 1) % 0x100;
				}
				if (found != 0) {
					cm_RequestSetWohnsitz(*(int*) (v * 0x21c + gm_EntityIdField), ent->entity_id.s32);
				}
				break;
			}
			n--;
			v = (v + 1) % 0x300;
		} while (n != 0);
		gm_AddTime(p + 0x52, 0, 10, 0);
		if (((HE_ACTION_RECORD*) p)->f_56.u16 >= 0x16) {
			COPY_UI(p);
			((HE_ACTION_RECORD*) p)->f_58 = 0;
			((HE_ACTION_RECORD*) p)->f_52 += 1;
			((HE_ACTION_RECORD*) p)->f_56.s16 = 6;
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(0, p);
			return;
		}
		if (((HE_ACTION_RECORD*) p)->f_56.u16 < 0xf) {
			COPY_UI(p);
			((HE_ACTION_RECORD*) p)->f_58 += 1;
			((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(0, p);
			return;
		}
		((HE_ACTION_RECORD*) p)->pending_command_id = cm_SendSetHE(7, p);
		break;
	}
	}
}

static int filler_556170(char* e)
{
	return *(int*) (e + 4);
}
