#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_training_rows.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#define TRAINING_ENTITY_LIST 0x7603a0
#define TRAINING_ENTITY_LIST_END 0x760420
#define TRAINING_HEALTH_FORMAT 0x62d034

extern unsigned char d2_WindowElementIdView[];
extern int d2_TrainingRowCount;

typedef struct D2_CONTROL_TL {
	char pad00[0x28];
	int value_038;
	int value_03c;
	char pad30[0x4c - 0x30];
	int value_05c;
	char pad50[0x1c0 - 0x50];
	int flags_1d0;
	char pad1c4[0x2e8 - 0x1c4];
	void *associated_object;
} D2_CONTROL_TL;

void d2_SetForm(int, int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
int io_AppendText(char*, ...);
int d2_AddWindowField(int, int, int, int, int);
int d2_GetControlValue(int);
void d2_DestroyGuiElement(int);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int d2_AddElementToWindow(int, int, int, int);
int d2_CreateChildWindow(int, int, int, int, int, int);
void d2_AssignElementFont(int, int);
int gm_MapEntityToCategorySlot(int);
void d2_AddDisplayCounter(int key, int amt);
float gm_GetEntityHealthRatio(char*);
void d2_DrawSegmentedBar(int, int, int, int);
void d2_SetElementValue(int, ...);
/* ADDRESS: GOLD 0x005bafa0 */
unsigned int d2_UpdateTrainingRows(unsigned int dialog, unsigned int form)
{
	OBJECT_INSTANCE* item;
	int* list;
	int i;
	int j;
	int k;
	int h;
	int v;
	int built;
	int found;

	built = 0;
	d2_SetForm(dialog, form);
	d2_TrainingRowCount = 0;
	for (i = 0; i < 32; i++) {
		if (!d2_TrainingRows[i].entity) {
			continue;
		}
		d2_TrainingRowCount++;
		found = 0;
		for (list = (int*) TRAINING_ENTITY_LIST; (int) list < TRAINING_ENTITY_LIST_END; list++) {
			if (d2_TrainingRows[i].entity == *list) {
				found = 1;
				break;
			}
		}
		if (!found) {
			d2_TrainingRows[i].entity = 0;
			if (d2_TrainingRows[i].portrait_element != -1) {
				d2_DestroyGuiElement(d2_TrainingRows[i].portrait_element);
				d2_TrainingRows[i].portrait_element = -1;
			}
			if (d2_TrainingRows[i].row_element != -1) {
				d2_DestroyGuiElement(d2_TrainingRows[i].row_element);
				d2_TrainingRows[i].row_element = -1;
			}
			if (d2_TrainingRows[i].window != -1) {
				d2_DestroyGuiElement(d2_TrainingRows[i].window);
				d2_TrainingRows[i].window = -1;
			}
			continue;
		}
		d2_CurrentWindowId = d2_TrainingRows[i].window;
		for (j = 0; j < 6; j++) {
			if (d2_TrainingRows[i].item[j].objekt_id != 0 && !gm_QueryEntities(
																 *(int*) (d2_TrainingRows[i].entity + 0x178),
																 1,
																 0,
																 d2_TrainingRows[i].item[j].objekt_id
															 )) {
				d2_DestroyGuiElement(d2_TrainingRows[i].item[j].button);
				d2_TrainingRows[i].item[j].button = -1;
				d2_TrainingRows[i].item[j].objekt_id = 0;
			}
		}
		d2_CurrentWindowId = d2_TrainingRows[i].window;
		io_AppendText(
			(char*) (TRAINING_HEALTH_FORMAT),
			*(unsigned short*) d2_TrainingRows[i].entity,
			(int) (gm_GetEntityHealthRatio((char*) d2_TrainingRows[i].entity) * 100.0)
		);
		io_AppendText((char*) (0x16ac));
		d2_DrawSegmentedBar(0x50, 0x16, *(unsigned char*) (d2_TrainingRows[i].entity + 0x83), 0x4f1);
		io_AppendText((char*) (0x16ad));
		d2_DrawSegmentedBar(0x50, 0x25, *(unsigned char*) (d2_TrainingRows[i].entity + 0x82), 0x4f1);
		item = gm_QueryEntities(*(int*) (d2_TrainingRows[i].entity + 0x178), 1, 5);
		while (item) {
			if ((char) ((OBJECT_PROTOTYPE*) g_item_def_table)[item->type.u16].kind != '\t') {
				for (j = 0; j < 6; j++) {
					if (d2_TrainingRows[i].item[j].objekt_id == item->type.u16) {
						goto present;
					}
				}
				d2_SetForm(dialog, form);
				for (j = 0; j < 6; j++) {
					if (!d2_TrainingRows[i].item[j].objekt_id) {
						goto found_item_slot;
					}
				}
				goto present;
			found_item_slot:
				d2_TrainingRows[i].item[j].button =
					d2_AddWindowField(j * 0x36 + 0x50, i * 0x78 + 0x28, item->type.u16 + 0xdf, 10, d2_CurrentWindowId);
				d2_TrainingRows[i].item[j].objekt_id = item->type.u16;
			present:
				v = d2_GetControlValue(d2_TrainingRows[i].item[j].button);
				d2_SetElementValue(d2_TrainingRows[i].item[j].button, 0, item->quantity, v);
			}
			item = gm_NextEntityQueryMatch();
		}
	}
	for (list = (int*) TRAINING_ENTITY_LIST; (int) list < TRAINING_ENTITY_LIST_END; list++) {
		if (!*list) {
			continue;
		}
		k = gm_MapEntityToCategorySlot(*(unsigned char*) (*list + 0x165));
		if (k < 10 || k > 12) {
			continue;
		}
		for (i = 0; i < 32; i++) {
			if (d2_TrainingRows[i].entity == *list) {
				goto next_list;
			}
		}
		for (i = 0; i < 32; i++) {
			if (!d2_TrainingRows[i].entity) {
				goto found_row_slot;
			}
		}
		continue;
	found_row_slot:
		d2_SetForm(dialog, form);
		d2_TrainingRows[i].entity = *list;
		h = d2_AddElementToWindow(0, i * 0x78, 0x74c, d2_CurrentWindowId);
		d2_TrainingRows[i].row_element = h;
		*&((D2_CONTROL_TL*) d2_Controls)[h].value_05c = 1;
		d2_TrainingRows[i].portrait_element =
			d2_AddElementToWindow(0x10, i * 0x78 + 5, *(int*) (d2_TrainingRows[i].entity + 0x18c), d2_CurrentWindowId);
		h = d2_CreateChildWindow(0x40, i * 0x78, 0xb4, 0x50, 0x10, d2_CurrentWindowId);
		d2_TrainingRows[i].window = h;
		d2_AssignElementFont(*(int*) (d2_WindowElementIdView + h * 0x3c4), 0x54);
		io_AppendText(
			(char*) (0x16ab),
			*(unsigned short*) d2_TrainingRows[i].entity,
			*(unsigned char*) (d2_TrainingRows[i].entity + 0x83)
		);
	next_list:;
	}
	for (i = 0; i < 32; i++) {
		if (!d2_TrainingRows[i].entity) {
			continue;
		}
		for (j = 0; j < 6; j++) {
			if (d2_TrainingRows[i].item[j].button != -1 && d2_GetControlValue(d2_TrainingRows[i].item[j].button)) {
				((void (*)(int, int)) d2_AddDisplayCounter)(
					d2_TrainingRows[i].item[j].objekt_id + 0xdf,
					d2_GetControlValue(d2_TrainingRows[i].item[j].button)
				);
				built = 1;
			}
		}
	}
	return built;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_7766a0[3584];
unsigned char _dpad_7774a0[7360];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_7766b4[6];
unsigned char _dpad_7766be[70];
unsigned char _dpad_776710[912];
unsigned char _dpad_776ae0[384];
unsigned char _dpad_776c78[24];
unsigned char _dpad_776c98[8];
unsigned char _dpad_7770a0[1024];
unsigned char _dpad_777520[1920];
unsigned char _dpad_777ca8[88];
unsigned char _dpad_777f00[3072];
unsigned char _dpad_778b04[28];
unsigned char _dpad_778b24[508];
unsigned char _dpad_778d28[32];
unsigned char _dpad_778d5c[68];
unsigned char _dpad_778de0[840];
unsigned char _dpad_779130[24];
unsigned char _dpad_779150[16];
#endif
#else
#include "Develop/DieGildeAddOn/game/object_instance.h"
#if defined(REBREW_GOLDDETL)
#define TRAINING_ENTITY_LIST 0x78c560
#define TRAINING_ENTITY_LIST_END 0x78c5e0
#define TRAINING_HEALTH_FORMAT 0x6562ec
#else
#define TRAINING_ENTITY_LIST 0x7e4260
#define TRAINING_ENTITY_LIST_END 0x7e42e0
#define TRAINING_HEALTH_FORMAT 0x6ac790
#endif

#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_training_rows.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern char* lpObjektePROT;
extern unsigned char d2_WindowElementIdView[];
extern int d2_TrainingRowCount;

void d2_SetForm(int, int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
int io_AppendText(char*, ...);
int d2_AddWindowField(int, int, int, int, int);
int d2_GetControlValue(int);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int d2_AddElementToWindow(int, int, int, int);
int d2_CreateChildWindow(int, int, int, int, int, int);
void d2_SetElementFont(int, int);
int gm_MapEntityToCategorySlot(int);
void d2_AddDisplayCounter(int key, int amt);
float gm_GetEntityHealthRatio(char*);

/* ADDRESS: GOLDTL 0x005c6a10 */
/* ADDRESS: GOLDDETL 0x005a8c90 */
unsigned int d2_UpdateTrainingRows(unsigned int dialog, unsigned int form)
{
	OBJECT_INSTANCE* item;
	int* list;
	int i;
	int j;
	int k;
	int h;
	int v;
	int built;
	int found;

	built = 0;
	d2_SetForm(dialog, form);
	d2_TrainingRowCount = 0;
	for (i = 0; i < 32; i++) {
		if (!d2_TrainingRows[i].entity) {
			continue;
		}
		d2_TrainingRowCount++;
		found = 0;
		for (list = (int*) TRAINING_ENTITY_LIST; (int) list < TRAINING_ENTITY_LIST_END; list++) {
			if (d2_TrainingRows[i].entity == *list) {
				found = 1;
				break;
			}
		}
		if (!found) {
			d2_TrainingRows[i].entity = 0;
			if (d2_TrainingRows[i].portrait_element != -1) {
				d2_DestroyElement(d2_TrainingRows[i].portrait_element);
				d2_TrainingRows[i].portrait_element = -1;
			}
			if (d2_TrainingRows[i].row_element != -1) {
				d2_DestroyElement(d2_TrainingRows[i].row_element);
				d2_TrainingRows[i].row_element = -1;
			}
			if (d2_TrainingRows[i].window != -1) {
				d2_DestroyElement(d2_TrainingRows[i].window);
				d2_TrainingRows[i].window = -1;
			}
			continue;
		}
		d2_CurrentWindowId = d2_TrainingRows[i].window;
		for (j = 0; j < 6; j++) {
			if (d2_TrainingRows[i].item[j].objekt_id != 0 && !gm_QueryEntities(
																 *(int*) (d2_TrainingRows[i].entity + 0x178),
																 1,
																 0,
																 d2_TrainingRows[i].item[j].objekt_id
															 )) {
				d2_DestroyElement(d2_TrainingRows[i].item[j].button);
				d2_TrainingRows[i].item[j].button = -1;
				d2_TrainingRows[i].item[j].objekt_id = 0;
			}
		}
		d2_CurrentWindowId = d2_TrainingRows[i].window;
		io_AppendText(
			(char*) (TRAINING_HEALTH_FORMAT),
			*(unsigned short*) d2_TrainingRows[i].entity,
			(int) (gm_GetEntityHealthRatio((char*) d2_TrainingRows[i].entity) * 100.0)
		);
		io_AppendText((char*) (0x16ac));
		d2_DrawSegmentedBar(0x50, 0x16, *(unsigned char*) (d2_TrainingRows[i].entity + 0x83), 0x4f1);
		io_AppendText((char*) (0x16ad));
		d2_DrawSegmentedBar(0x50, 0x25, *(unsigned char*) (d2_TrainingRows[i].entity + 0x82), 0x4f1);
		item = gm_QueryEntities(*(int*) (d2_TrainingRows[i].entity + 0x178), 1, 5);
		while (item) {
			if ((char) ((OBJECT_PROTOTYPE*) lpObjektePROT)[item->type.u16].kind != '\t') {
				for (j = 0; j < 6; j++) {
					if (d2_TrainingRows[i].item[j].objekt_id == item->type.u16) {
						goto present;
					}
				}
				d2_SetForm(dialog, form);
				for (j = 0; j < 6; j++) {
					if (!d2_TrainingRows[i].item[j].objekt_id) {
						goto found_item_slot;
					}
				}
				goto present;
			found_item_slot:
				d2_TrainingRows[i].item[j].button =
					d2_AddWindowField(j * 0x36 + 0x50, i * 0x78 + 0x28, item->type.u16 + 0xdf, 10, d2_CurrentWindowId);
				d2_TrainingRows[i].item[j].objekt_id = item->type.u16;
			present:
				v = d2_GetControlValue(d2_TrainingRows[i].item[j].button);
				d2_SetElementValue(d2_TrainingRows[i].item[j].button, 0, item->quantity, v);
			}
			item = gm_NextEntityQueryMatch();
		}
	}
	for (list = (int*) TRAINING_ENTITY_LIST; (int) list < TRAINING_ENTITY_LIST_END; list++) {
		if (!*list) {
			continue;
		}
		k = gm_MapEntityToCategorySlot(*(unsigned char*) (*list + 0x165));
		if (k < 10 || k > 12) {
			continue;
		}
		for (i = 0; i < 32; i++) {
			if (d2_TrainingRows[i].entity == *list) {
				goto next_list;
			}
		}
		for (i = 0; i < 32; i++) {
			if (!d2_TrainingRows[i].entity) {
				goto found_row_slot;
			}
		}
		continue;
	found_row_slot:
		d2_SetForm(dialog, form);
		d2_TrainingRows[i].entity = *list;
		h = d2_AddElementToWindow(0, i * 0x78, 0x74c, d2_CurrentWindowId);
		d2_TrainingRows[i].row_element = h;
		*&((D2_CONTROL_TL*) d2_Controls)[h].value_05c = 1;
		d2_TrainingRows[i].portrait_element =
			d2_AddElementToWindow(0x10, i * 0x78 + 5, *(int*) (d2_TrainingRows[i].entity + 0x18c), d2_CurrentWindowId);
		h = d2_CreateChildWindow(0x40, i * 0x78, 0xb4, 0x50, 0x10, d2_CurrentWindowId);
		d2_TrainingRows[i].window = h;
		d2_SetElementFont(*(int*) (d2_WindowElementIdView + h * 0x3cc), 0x54);
		io_AppendText(
			(char*) (0x16ab),
			*(unsigned short*) d2_TrainingRows[i].entity,
			*(unsigned char*) (d2_TrainingRows[i].entity + 0x83)
		);
	next_list:;
	}
	for (i = 0; i < 32; i++) {
		if (!d2_TrainingRows[i].entity) {
			continue;
		}
		for (j = 0; j < 6; j++) {
			if (d2_TrainingRows[i].item[j].button != -1 && d2_GetControlValue(d2_TrainingRows[i].item[j].button)) {
				((void (*)(int, int)) d2_AddDisplayCounter)(
					d2_TrainingRows[i].item[j].objekt_id + 0xdf,
					d2_GetControlValue(d2_TrainingRows[i].item[j].button)
				);
				built = 1;
			}
		}
	}
	return built;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_7766a0[3584];
unsigned char _dpad_7774a0[7360];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_7766b4[6];
unsigned char _dpad_7766be[70];
unsigned char _dpad_776710[912];
unsigned char _dpad_776ae0[384];
unsigned char _dpad_776c78[24];
unsigned char _dpad_776c98[8];
unsigned char _dpad_7770a0[1024];
unsigned char _dpad_777520[1920];
unsigned char _dpad_777ca8[88];
unsigned char _dpad_777f00[3072];
unsigned char _dpad_778b04[28];
unsigned char _dpad_778b24[508];
unsigned char _dpad_778d28[32];
unsigned char _dpad_778d5c[68];
unsigned char _dpad_778de0[840];
unsigned char _dpad_779130[24];
unsigned char _dpad_779150[16];
#endif
#endif
