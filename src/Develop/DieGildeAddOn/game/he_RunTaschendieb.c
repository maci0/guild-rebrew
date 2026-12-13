#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char str_Taschendieb[12];
extern char str_NACHRICHTEN_HS_19[19];
extern char str_empty[];

extern int gm_GameTime;

typedef struct BuildingRow552 {
	unsigned char kind;
	char fields[0x24c];
} BuildingRow552;

int gm_GetElapsedMinutes(void*, void*);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_StartFilteredEntitySearch(int, int, int);
int gm_FindNextFilteredEntity(void);
int gm_AddTime(void*, int, int, int);
int gm_SetupEntityQuery(int);
int gm_RandomMod(unsigned short);
int ch_StartMovement(int, int, int, int, int, char*);
#include "Develop/DieGildeAddOn/game/he_action.h"
int gm_ConvertUnitsToAmount(int, unsigned char);
int gm_GetBuildingTechEffect(int, int, int);
int cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
int gm_GetEntityTableEntry(int);
int gm_FindBuildingOwner(int);
int io_FormatTextBuffer(char*, ...);
int he_PostEntityMessage(int, int, char*, int, int, char*);
int gm_AccumulateTyped2(int);
int cm_SendCancelCharacterActions(int);
int he_FreeAction(int);

extern int gm_GameTime;
extern char gm_EntitySlotTable[];
extern char gm_SlotTableKindView[];
extern char gm_EntityIdField[];
#define ADDR_7F4C00 ((int) &gm_GameTime)
#define ADDR_7F4CA0 ((int) gm_EntitySlotTable)
#define ADDR_7F4CA2 ((int) gm_SlotTableKindView)
#define ADDR_7F4CA4 ((int) gm_EntityIdField)
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x538e10: paired native operands (D18) */
#define ADDR_7F4CA8 0x79cd48
#define ADDR_7F4E05 0x79cea5
#else
#define ADDR_7F4CA8 0x7f4ca8
#define ADDR_7F4E05 0x7f4e05
#endif
/* ADDRESS: GOLDTL 0x00552a60 */
/* ADDRESS: GOLDDE 0x00538e10 */
void he_RunTaschendieb(int event)
{
	int v4;
	int v5;
	int v7;
	unsigned char* v8;
	int v9;
	int v11;
	char v12[1024];
	int v13[5];
	ENTITY_SLOT* v14;
	int v15;
	int* v16;
	int v17;
	int v6;
	int v18;
	int* t;
	int i;

	v5 = gm_GetElapsedMinutes((char*) event + 0xc4, (char*) ADDR_7F4C00);
	v15 = 0;
	v17 = 0;
	v14 = 0;
	v4 = (int) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_d4);
	v6 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_10);
	v18 = v4;
	if (v6 != 0 && *(unsigned short*) (v6 + 0x27) != 0xffff) {
		v4 = *(unsigned short*) (v6 + 0x27) * 0x21c + ADDR_7F4CA0;
		v18 = v4;
	}
	if (((HE_ACTION_RECORD*) event)->f_70 != -2 && v4 != 0) {
		v14 = 0;
		while (v14 == 0) {
			if (6 <= ((HE_ACTION_RECORD*) event)->f_d0.u8[2]) {
				if (v14 == 0) {
					((HE_ACTION_RECORD*) event)->f_d0.c[2] = 0;
					return;
				}
				break;
			}
			v14 = gm_LookupEntityRecordById(*(int*) (event + 0x8c + ((HE_ACTION_RECORD*) event)->f_d0.u8[2] * 4));
			v17 = ((HE_ACTION_RECORD*) event)->f_d0.u8[2];
			((HE_ACTION_RECORD*) event)->f_d0.u8[2] = ((HE_ACTION_RECORD*) event)->f_d0.u8[2] + 1;
		}
		((HE_ACTION_RECORD*) event)->f_70 = 0x1e0 < v5;
		t = (int*) (event + 0x52);
		*t = *(int*) ADDR_7F4C00;
		t[1] = *(int*) &gm_GameTimeHour;
		t[2] = gm_GameTimeSliceDword;
		*(unsigned short*) (t + 3) = gm_GameTimeTailWord;
		gm_AddTime((void*) (event + 0x52), 0, 6, 0);
		((HE_ACTION_RECORD*) event)->f_d0.u8[2] = (((HE_ACTION_RECORD*) event)->f_d0.u8[2] % 6);
	}
	else {
		((HE_ACTION_RECORD*) event)->f_70 = 1;
	}
	switch (((HE_ACTION_RECORD*) event)->f_70) {
	case 1:
		v9 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_10);
		v14 = 0;
		v15 = 0;
		if (v9 != 0 && v4 != 0) {
			v11 = gm_SetupEntityQuery(v9);
			v16 = (int*) (event + 0x8c);
			v17 = 6;
			do {
				v14 = gm_LookupEntityRecordById(*v16);
				if (v14 != 0) {
					v6 = (v14->slot_name.u8[2] * 0.023809524f + 1.0f);
					v7 = (gm_RandomMod(4) & 0xffff) + 3;
					for (i = 0; i < v7; i++) {
						v15 = v15 + ((gm_RandomMod(((v6 + 1) * v6)) & 0xffff) + v6 * 2) * 2;
					}
					cm_SendCancelCharacterActions(v14->entity_id.s32);
					ch_StartMovement(
						v14->entity_id.s32,
						*(int*) ((char*) v9 + 1),
						*(int*) ((char*) v11 + 2),
						0,
						0,
						str_Taschendieb
					);
					((int (*)(int, int, int, int)) he_AssignActionSlot)(0, 0, v14->entity_index.u16, 0);
				}
				v16 += 1;
				v17 -= 1;
			} while (v17);
			v14 = (ENTITY_SLOT*) gm_ConvertUnitsToAmount(v15, gm_ActiveTownIndex);
			v7 = gm_GetBuildingTechEffect(v9, 1, 1);
			v5 = (((float) v7 * 0.01f + 1.0f) * (int) v14);
			cm_RequestTransferCurrencyNoKill(*(int*) (v18 + 4), -1, gm_ActiveTownIndex, v5);
			*(int*) (v9 + 0x4d) = *(int*) (v9 + 0x4d) + v5;
			if (*(char*) (v18 + 2) == 6) {
				v6 = gm_GetEntityTableEntry(v18);
				if (v6 != 0) {
					*(int*) (v6 + 0x18) = *(int*) (v6 + 0x18) + v5;
				}
				v9 = gm_FindBuildingOwner(v9);
				if (v9 == 0 || (*(unsigned char*) (v9 + 0x1b4) & 1) == 0) {
					io_FormatTextBuffer(v12, 0x19f4, v5);
					he_PostEntityMessage(*(int*) (v18 + 4), *(int*) (v18 + 4), v12, 0, 0x5f0, str_empty);
				}
			}
		}
		he_FreeAction(event);
		return;
	case 0:
		if (v14 != 0 && *(int*) (*(int*) ((char*) v14 + 0x184) + 0x128) == 0) {
			{
				int targetId = *(int*) (event + 0xac + v17 * 4);
				v8 = (unsigned char*) gm_StartFilteredEntitySearch(1, 1, targetId);
			}
			i = 0;
			v13[0] = 10;
			v13[1] = 5;
			v13[2] = 7;
			v13[3] = 0x16;
			v13[4] = 0xf;
			v9 = v13[gm_RandomMod(5) & 0xffff];
			if (v8 != 0) {
				v6 = (v14->slot_name.u8[2] * 0.023809524f + 1.0f);
				v9 = (gm_RandomMod(((v6 + 1) * v6)) & 0xffff) + v6 * 2;
				v9 *= 2;
				v5 = gm_ConvertUnitsToAmount(v9, gm_ActiveTownIndex);
				if (*(char*) (event + 0xd8) != 0) {
					v15 = 0;
					v6 = 0x20;
					do {
						v7 = gm_RandomMod(0x300) & 0xffff;
						v6 -= 1;
						v7 *= 0x21c;
						if (*(unsigned short*) (v7 + ADDR_7F4CA0) != 0xffff &&
							*(unsigned char*) (v7 + ADDR_7F4CA8) > 0 && *(unsigned char*) (v7 + ADDR_7F4CA2) < 10 &&
							*(char*) (v7 + ADDR_7F4E05) != 2 && *(char*) (v7 + ADDR_7F4E05) != 1 &&
							*(int*) (v7 + ADDR_7F4CA4) != *(int*) (v18 + 4) &&
							(v15 = v7 + ADDR_7F4CA0, gm_AccumulateTyped2(v15) < v5)) {
							v15 = 0;
						}
						else if (v15 != 0) {
							break;
						}
					} while (v6);
					*(char*) (event + 0xd8) = *(char*) (event + 0xd8) - 1;
					if (v15 != 0) {
						v11 = *(unsigned char*) (v15 + 0x82) - v14->slot_name.u8[2];
						if (v11 > (gm_RandomMod(0x7e) & 0xffff)) {
							if (*(char*) (v15 + 2) == 6 || *(char*) (v15 + 2) == 7) {
								io_FormatTextBuffer(v12, 0x19f3);
								he_PostEntityMessage(*(int*) (v15 + 4), *(int*) (v15 + 4), v12, 0, 0x5f0, 0);
							}
						}
						else {
							cm_RequestTransferCurrencyNoKill(-1, *(int*) (v15 + 4), gm_ActiveTownIndex, v5);
							if (*(char*) (v15 + 2) == 6 || *(char*) (v15 + 2) == 7) {
								io_FormatTextBuffer(v12, 0x19f2, v5);
								he_PostEntityMessage(
									*(int*) (v15 + 4),
									*(int*) (v15 + 4),
									v12,
									0,
									0x5f0,
									str_NACHRICHTEN_HS_19
								);
							}
						}
					}
				}
				v11 = *v8;
				v8 = (unsigned char*) lpGebaeudePROT + v11 + v11 * 588;
				do {
					v9 = v13[gm_RandomMod(5) & 0xffff];
				} while (*v8 == v9);
			}
			v9 = gm_StartFilteredEntitySearch(1, 5, v9);
			if (v9 == 0) {
				v9 = gm_StartFilteredEntitySearch(1, 5, 10);
			}
			else {
				do {
					if (4 <= i) {
						break;
					}
					v13[i] = v9;
					i += 1;
					v9 = gm_FindNextFilteredEntity();
				} while (v9 != 0);
				v9 = v13[gm_RandomMod(i) & 0xffff];
			}
			((int (*)(int, int, int, int)) he_AssignActionSlot)(v9, 0, v14->entity_index.u16, event);
			cm_SendCancelCharacterActions(v14->entity_id.s32);
			ch_StartMovement(v14->entity_id.s32, *(int*) ((char*) v9 + 1), -1, 0, 1, str_Taschendieb);
			*(int*) (event + 0xac + v17 * 4) = *(int*) ((char*) v9 + 1);
		}
		break;
	}
}
