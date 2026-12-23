#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
extern char* g_entity_type_table;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_empty[];
extern int d2_PlayerBarFormId;
extern char d2_PlayerBarEntityFilterMode;

int d2_CreateChildWindow(D2_COORD x, D2_COORD y, D2_COORD cx, D2_COORD cy, int a5, int win);
void d2_CloseWindow(int id);
int d2_AddElementToWindow(D2_COORD x, D2_COORD y, int id, int win);
void d2_SetLabelText(int id, char* text);
void d2_SetElementEnabled(int id, int flag);
void d2_SetForm(int screen, int flag);
void d2_AddDisplayCounter(int key, int amt);
void d3snd_PlayObjectClickSound(char* entity);
int gm_MapEntityToCategorySlot(int key);
void gm_FormatEntityTitleAndName(int id, int a, int b, char* gear_icons);
#include "Develop/DieGildeAddOn/game/he_action.h"

#if defined(REBREW_GOLD)
#define WORKER_SLOTS_BASE 0x75f280
#define WORKER_ENTITY_BASE ((int) gm_EntitySlotTable)
#define WORKER_ACTION_ADDRESS ((int) &d2_DialogButtonAction)
#define WORKER_SELECTION_ADDRESS ((int) &d2_SelectedPerson)
#define WORKER_PERCENT_SCALE ((int) &dbl_100_0)
#else
typedef struct {
	int a;
	int pad4;
	int b;
	int c;
	int d;
	int e;
	int f;
	int g;
	char pad20[8];
} WorkerRow;
extern WorkerRow d2_PlayerBarWorkerSlots[32];
#define WORKER_SLOTS_BASE ((int) d2_PlayerBarWorkerSlots)
#define WORKER_ENTITY_BASE ((int) gm_EntitySlotTable)
#define WORKER_ENTITY_END (WORKER_ENTITY_BASE + 0x65565)
#define WORKER_ACTION_ADDRESS ((int) &d2_DialogButtonAction)
#define WORKER_SELECTION_ADDRESS ((int) &d2_SelectedPerson)
#if defined(REBREW_GOLDDETL)
#define WORKER_PERCENT_SCALE ((int) &dbl_100_0)
#else
#define WORKER_PERCENT_SCALE ((int) &dbl_100_0)
#endif
#endif
#define ADDR_7E30D0 (WORKER_SLOTS_BASE + 0x10)
int* gm_GetEquippedCombatGear(char*);
#include "Develop/client_types.h"
extern s_7e2ac0 he_ActionJobNames[48];

/* ADDRESS: GOLD 0x00524940 */
/* ADDRESS: GOLDTL 0x00529800 */
/* ADDRESS: GOLDDETL 0x00512a10 */
/* ADDRESS: GOLDDE 0x00524900 */
int d2_GetEntityGearIcons(char* entity, int* out)
{
	int n;
	int i;
	unsigned char* s;
	int* p;

	n = 0;
	s = *(unsigned char**) (entity + 0x17c);
	if (s != 0 && *s != 0) {
		for (i = 0; i < 48; i++) {
			if (he_ActionJobNames[i].key == *s) {
				out[n++] = he_ActionJobNames[i].v;
				if (he_ActionJobNames[i].w != -1) {
					out[n++] = *(unsigned short*) (s + he_ActionJobNames[i].w) + 0xdf;
					break;
				}
			}
		}
	}
	p = gm_GetEquippedCombatGear(entity);
	if (p != 0 && *p != 0) {
		out[n++] = *p + 0xdf;
	}
	return n;
}

/* ADDRESS: GOLD 0x005249d0 */
/* ADDRESS: GOLDTL 0x00529890 */
/* ADDRESS: GOLDDETL 0x00512aa0 */
/* ADDRESS: GOLDDE 0x00524990 */
void d2_UpdateBuildingWorkerSlots(char* building)
{
	/* One row of the player bar. */
	typedef struct {
		int item;
		int frame;
		int gear1;
		int gear2;
		int entity;
		int label;
		int window;
		int value;
		int selected;
		int pad24;
	} PlayerBarRow;
	/* SIZE 0x21c: the entity table's record, as far as the player bar uses it. */
	typedef struct {
		char pad000[0x8];
		char active; /* 0x008 */
		char pad009[0x30 - 0x9];
		char name[0x164 - 0x30]; /* 0x030 */
		unsigned char busy;      /* 0x164 */
		unsigned char job;       /* 0x165 */
		char pad166[0x16c - 0x166];
		char* building; /* 0x16c */
		char pad170[0x180 - 0x170];
		char state; /* 0x180 */
		char pad181[0x184 - 0x181];
		char* home;    /* 0x184 */
		char selected; /* 0x188 */
		char pad189[0x18c - 0x189];
		int image; /* 0x18c */
		char pad190[0x1c8 - 0x190];
		int flags; /* 0x1c8 */
		char pad1cc[0x21c - 0x1cc];
	} WorkerEntity;
#if defined(REBREW_GOLD)
	extern PlayerBarRow d2_PlayerBarWorkerSlots[32];
#define WORKER_ROWS d2_PlayerBarWorkerSlots
#else
#define WORKER_ROWS ((PlayerBarRow*) d2_PlayerBarWorkerSlots)
#endif
#define WORKER_ENTITIES ((WorkerEntity*) gm_EntitySlotTable)
#define WORKER_CONTROLS ((D2_GUI_CONTROL*) d2_Controls)
	int i;
	int j;
	int n;
	int first;
	int second;
	int is_selected;
	unsigned char* prototype;
	int pct;
	int gear_icons[8];
	char worker_health_text[128];
	char worker_title_and_name[256];

	if (d2_PlayerBarFormId != -1) {
		prototype = lpGebaeudePROT + *(unsigned char*) building * 0x24d;
		d2_SetForm(d2_PlayerBarFormId, 1);
		ResetDisplayCounters();
		for (i = 0; i < 32; i++) {
			if (WORKER_ROWS[i].entity != 0xffff &&
				(WORKER_ENTITIES[WORKER_ROWS[i].entity].home == 0 ||
				 WORKER_ENTITIES[WORKER_ROWS[i].entity].active == 0)) {
				if (WORKER_ROWS[i].gear1 != -1) {
					d2_DestroyElement(WORKER_ROWS[i].gear1);
					WORKER_ROWS[i].gear1 = -1;
				}
				if (WORKER_ROWS[i].gear2 != -1) {
					d2_DestroyElement(WORKER_ROWS[i].gear2);
					WORKER_ROWS[i].gear2 = -1;
				}
				d2_DestroyElement(WORKER_ROWS[i].item);
				WORKER_ROWS[i].item = -1;
				d2_DestroyElement(WORKER_ROWS[i].label);
				WORKER_ROWS[i].label = -1;
				d2_DestroyElement(WORKER_ROWS[i].frame);
				WORKER_ROWS[i].frame = -1;
				if (WORKER_ROWS[i].window != -1) {
					d2_CloseWindow(WORKER_ROWS[i].window);
				}
				WORKER_ROWS[i].window = -1;
				WORKER_ROWS[i].entity = 0xffff;
			}
		}
		for (i = 0; i < 768; i++) {
			if (WORKER_ENTITIES[i].building == building && WORKER_ENTITIES[i].home != 0 &&
				WORKER_ENTITIES[i].active != 0) {
				if (d2_PlayerBarEntityFilterMode == 0) {
					if ((WORKER_ENTITIES[i].job != prototype[0x22f] && WORKER_ENTITIES[i].job != prototype[0x230]) ||
						WORKER_ENTITIES[i].busy != 0) {
						continue;
					}
				}
				else if (d2_PlayerBarEntityFilterMode == 1) {
					n = gm_MapEntityToCategorySlot(WORKER_ENTITIES[i].job);
					if (WORKER_ENTITIES[i].busy != 0 || (n != 10 && n != 11 && n != 12)) {
						continue;
					}
				}
				for (j = 0; j < 32; j++) {
					if (WORKER_ROWS[j].entity == i) {
						break;
					}
				}
				if (j < 32) {
					continue;
				}
				for (j = 0; j < 32; j++) {
					if (WORKER_ROWS[j].entity == 0xffff) {
						break;
					}
				}
				if (j > 32) {
					break;
				}
				gm_FormatEntityTitleAndName(i, 1, 1, worker_title_and_name);
				d2_SetForm(d2_PlayerBarFormId, 1);
				WORKER_ROWS[j].frame = d2_AddElementToWindow(6, j * 0x4e, 0x5dc, d2_CurrentWindowId);
				WORKER_ROWS[j].item =
					d2_AddElementToWindow(8, j * 0x4e + 0x11, WORKER_ENTITIES[i].image, d2_CurrentWindowId);
				WORKER_ROWS[j].label = d2_ShowTxt(0, j * 0x4e + 4, str_empty, d2_CurrentWindowId);
				WORKER_CONTROLS[WORKER_ROWS[j].label].value_06c = 1;
				WORKER_CONTROLS[WORKER_ROWS[j].label].width = 0x5f;
				WORKER_CONTROLS[WORKER_ROWS[j].item].value_058 = 1;
				WORKER_CONTROLS[WORKER_ROWS[j].item].associated_object = &WORKER_ENTITIES[i];
				if (WORKER_ROWS[j].window != -1) {
					d2_CloseWindow(WORKER_ROWS[j].window);
					WORKER_ROWS[j].window = -1;
				}
				WORKER_ROWS[j].entity = i;
				WORKER_ROWS[j].value = 0;
				if (*prototype == 0x10 || *prototype == 0x13 || *prototype == 4) {
					d2_SetForm(d2_PlayerBarFormId, 1);
					WORKER_ROWS[j].window =
						d2_CreateChildWindow(6, j * 0x4e + 0x3f, 0x50, 0xf, 0, d2_CurrentWindowId);
					d2_AddElementToWindow(4, 1, 0x5df, d2_CurrentWindowId);
					d2_DrawSkillBar(
						0x10,
						4,
						(char*) &WORKER_ENTITIES[WORKER_ROWS[j].entity],
						2,
						0x4f1
					);
					d2_AddElementToWindow(0x28, 1, 0x5e0, d2_CurrentWindowId);
					d2_DrawSkillBar(
						0x34,
						4,
						(char*) &WORKER_ENTITIES[WORKER_ROWS[j].entity],
						3,
						0x4f1
					);
				}
				if (WORKER_ENTITIES[i].selected != 0) {
					d2_SetElementValue(WORKER_ROWS[j].item, 1);
				}
				else {
					d2_SetElementValue(WORKER_ROWS[j].item, 0);
				}
			}
		}
		for (i = 0; i < 32; i++) {
			if (d2_DialogButtonAction != -1 && WORKER_ROWS[i].entity != 0xffff &&
				d2_CurrentElementId == WORKER_ROWS[i].item) {
				if (WORKER_CONTROLS[WORKER_ROWS[i].item].value_038 != 0) {
					WORKER_ENTITIES[WORKER_ROWS[i].entity].selected = 1;
					d3snd_PlayObjectClickSound((char*) &WORKER_ENTITIES[WORKER_ROWS[i].entity]);
				}
				else {
					WORKER_ENTITIES[WORKER_ROWS[i].entity].selected = 0;
				}
			}
			if (WORKER_ROWS[i].entity != 0xffff &&
				*(int*) (WORKER_ENTITIES[WORKER_ROWS[i].entity].home + 0x2c) == *(int*) (building + 1) &&
				!(WORKER_ENTITIES[WORKER_ROWS[i].entity].flags & 0x800) &&
				WORKER_ENTITIES[WORKER_ROWS[i].entity].state != 0x14) {
				d2_SetElementEnabled(WORKER_ROWS[i].item, 1);
			}
			else {
				d2_SetElementEnabled(WORKER_ROWS[i].item, 0);
			}
		}
		for (i = 0; i < 32; i++) {
			if (WORKER_ROWS[i].entity != 0xffff) {
				if (WORKER_ENTITIES[WORKER_ROWS[i].entity].selected != 0) {
					d2_AddDisplayCounter(WORKER_CONTROLS[WORKER_ROWS[i].item].value_008, 1);
					d2_SetElementValue(WORKER_ROWS[i].item, 1);
				}
				else {
					d2_SetElementValue(WORKER_ROWS[i].item, 0);
				}
				second = -1;
				if (WORKER_ROWS[i].gear1 != -1) {
					d2_DestroyElement(WORKER_ROWS[i].gear1);
					WORKER_ROWS[i].gear1 = -1;
				}
				if (WORKER_ROWS[i].gear2 != -1) {
					d2_DestroyElement(WORKER_ROWS[i].gear2);
					WORKER_ROWS[i].gear2 = -1;
				}
				d2_SetForm(d2_PlayerBarFormId, 1);
				if (WORKER_ROWS[i].label != -1) {
					pct = gm_GetEntityHealthRatio((char*) &WORKER_ENTITIES[WORKER_ROWS[i].entity]) *
						  dbl_100_0;
					sprintf(
						worker_health_text,
						"%s %i%%",
						WORKER_ENTITIES[WORKER_ROWS[i].entity].name,
						pct
					);
					d2_SetLabelText(WORKER_ROWS[i].label, worker_health_text);
					WORKER_CONTROLS[WORKER_ROWS[i].label].width = 0x5f;
				}
				n = d2_GetEntityGearIcons(
					(char*) &WORKER_ENTITIES[WORKER_ROWS[i].entity],
					gear_icons
				);
				if (n != 0) {
					if (n > 1) {
						second = gear_icons[1];
					}
					first = gear_icons[0];
					if (first != -1) {
						if (WORKER_ROWS[i].gear1 == -1) {
							if (first >= 0xdf && first <= 0x3bb) {
								WORKER_ROWS[i].gear1 =
									d2_AddWindowImage(0x38, i * 0x4e + 0x10, first, d2_CurrentWindowId, -2);
							}
							else {
								WORKER_ROWS[i].gear1 =
									d2_AddElementToWindow(0x38, i * 0x4e + 0x10, first, d2_CurrentWindowId);
							}
						}
						else if (first != WORKER_CONTROLS[WORKER_ROWS[i].gear1].value_008) {
							d2_DestroyElement(WORKER_ROWS[i].gear1);
							WORKER_ROWS[i].gear1 = -1;
							if (first >= 0xdf && first <= 0x3bb) {
								WORKER_ROWS[i].gear1 =
									d2_AddWindowImage(0x38, i * 0x4e + 0x10, first, d2_CurrentWindowId, -2);
							}
							else {
								WORKER_ROWS[i].gear1 =
									d2_AddElementToWindow(0x38, i * 0x4e + 0x10, first, d2_CurrentWindowId);
							}
						}
					}
					if (second != -1) {
						if (WORKER_ROWS[i].gear2 == -1) {
							if (second >= 0xdf && second <= 0x3bb) {
								WORKER_ROWS[i].gear2 =
									d2_AddWindowImage(0x38, i * 0x4e + 0x28, second, d2_CurrentWindowId, -2);
							}
							else {
								WORKER_ROWS[i].gear2 =
									d2_AddElementToWindow(0x38, i * 0x4e + 0x28, second, d2_CurrentWindowId);
							}
						}
						else if (second != WORKER_CONTROLS[WORKER_ROWS[i].gear2].value_008) {
							d2_DestroyElement(WORKER_ROWS[i].gear2);
							WORKER_ROWS[i].gear2 = -1;
							if (second != 0) {
								WORKER_ROWS[i].gear2 =
									d2_AddWindowImage(0x38, i * 0x4e + 0x28, second, d2_CurrentWindowId, -2);
							}
							else {
								WORKER_ROWS[i].gear2 =
									d2_AddElementToWindow(0x38, i * 0x4e + 0x28, second, d2_CurrentWindowId);
							}
						}
					}
				}
			}
		}
		for (i = 0; i < 32; i++) {
			if (WORKER_ROWS[i].entity != 0xffff) {
				is_selected = WORKER_ENTITIES[WORKER_ROWS[i].entity].selected != 0;
				WORKER_ROWS[i].selected = is_selected;
				WORKER_CONTROLS[WORKER_ROWS[i].item].value_038 = is_selected;
				WORKER_CONTROLS[WORKER_ROWS[i].item].value_03c = is_selected;
			}
		}
		if (d2_DialogButtonAction == 0x51d) {
			for (i = 0; i < 32; i++) {
				if (WORKER_ROWS[i].selected != 0) {
					he_AssignActionSlot((struct BUILDING_RECORD*) building, 0, WORKER_ROWS[i].entity, 0);
				}
			}
			sv_ClearObjectSelection();
		}
		if (d2_SelectedPerson != 0 && *(char*) (d2_SelectedPerson + 0x188) == 0) {
			d2_SelectedPerson = 0;
		}
	}
	return;
}
