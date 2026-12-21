#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <string.h>
typedef struct Level {
	unsigned char kind;
	char pad1[0x24c];
} Level;
/* SIZE 0x24d */

typedef struct Slot21c {
	char pad0[2];
	unsigned char kind;
	char pad3;
	int id;
	char pad8[0x214];
} Slot21c;
/* SIZE 0x21c */

typedef struct Handler {
	void (*fn)(void*, int);
	int arg;
} Handler;
/* SIZE 8 */

extern unsigned char* lpGebaeudePROT;
extern char gm_TownTable[];
extern Slot21c gm_EntitySlotTable[];
extern int main_FrameHandlerStack[][2];
extern int main_FrameLoopDepth;
extern char* d2_InteriorBuilding;
extern int d3_CurrentContextIndex;

char* gm_StartFilteredEntitySearch(int, int, int);
char* gm_FindRecordById(int);
void he_ApplyTransportSpeedModifiers(char*, char*);
void cm_SendCancelCharacterActions(int);
int ch_StartMovement(int who, int key, int target, char* name, int mode, char* text);
int cm_RequestMoveObjekt(int, int, int);
int gm_IsWarehouse(char*);
void cm_SendCreateAction0x38(int, int);
int ch_IsEntityNearBuildingDoor(char*, char*);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
int cm_SendSetHE(int, char*);
void d3_SelectSceneContext(int, int);
void d2_RunTradeInventoryPanel(void*, int);

/* ADDRESS: GOLD 0x005558e0 */
/* ADDRESS: GOLDTL 0x0055dab0 */
/* ADDRESS: GOLDDETL 0x00543cc0 */
/* ADDRESS: GOLDDE 0x00555690 */
void he_StepTransportCarrier(char* e)
{
	BUILDING_RECORD* s44;
	char* b;
	BUILDING_RECORD* c;
	OBJECT_INSTANCE* r;
	BUILDING_PROTOTYPE* lv;
	int saved;
	int code;
	char text[0x104];
	char msg[0x400];

	s44 = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x44);
	gm_StartFilteredEntitySearch(1, 0, 0x45);
	b = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
	c = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b4.s32);
	saved = d3_CurrentContextIndex;
	r = (OBJECT_INSTANCE*) gm_FindRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
	if (r == 0) {
		return;
	}
	he_ApplyTransportSpeedModifiers(e, (char*) r);
	if (e[0xd0] == 0) {
		cm_SendCancelCharacterActions(r->entity_id.s32);
		if (!gm_IsWarehouse(b)) {
			cm_SendCreateAction0x38(r->entity_id.s32, 1);
		}
		ch_StartMovement(r->entity_id.s32, c->entity_id.s32, -1, 0, 0, "Trans");
		if (!gm_IsWarehouse(b)) {
			((HE_ACTION_RECORD*) e)->f_ec =
				cm_RequestMoveObjekt(s44->entity_id.s32, ((BUILDING_RECORD*) b)->entity_id.s32, r->entity_id.s32);
		}
		e[0xd0] = 1;
	}
	else if (ch_IsEntityNearBuildingDoor((char*) r, (char*) c)) {
		((HE_ACTION_RECORD*) e)->f_ec = cm_RequestMoveObjekt(c->entity_id.s32, s44->entity_id.s32, r->entity_id.s32);
		if (c->type.u8 == 0x47) {
			io_FormatTextBuffer(msg, 0x1c3b, 1, 0x1c39, gm_TownTable + c->f_65.s32 * 0x2f4);
			if ((main_FrameHandlerStack[main_FrameLoopDepth][0] != (int) d2_RunTradeInventoryPanel ||
				 d2_InteriorBuilding != ((char*) c)) &&
				!(r->f_20.c & 1) && e[0xf2] == 0) {
				he_MessageBoxQuickjump(
					gm_EntitySlotTable[((HE_ACTION_RECORD*) e)->house].id,
					r->entity_id.s32,
					msg,
					0,
					0x609,
					c->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_60"
				);
			}
		}
		else if (((BUILDING_RECORD*) b)->type.u8 == 0x47) {
			io_FormatTextBuffer(
				msg,
				0x1c3d,
				1,
				0x1c39,
				gm_TownTable + ((BUILDING_RECORD*) b)->f_65.s32 * 0x2f4,
				c->slot_index.u16,
				c
			);
			if ((main_FrameHandlerStack[main_FrameLoopDepth][0] != (int) d2_RunTradeInventoryPanel ||
				 d2_InteriorBuilding != ((char*) c)) &&
				!(r->f_20.c & 1) && e[0xf2] == 0) {
				he_MessageBoxQuickjump(
					gm_EntitySlotTable[((HE_ACTION_RECORD*) e)->house].id,
					r->entity_id.s32,
					msg,
					0,
					0x609,
					c->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_59"
				);
			}
		}
		else {
			lv = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[c->type.u8];
			code = 0x609;
			if (c->type.u8 == 0x1e) {
				memcpy(text, "_NACHRICHTEN_HS_58", 0x13);
			}
			else if (c->type.u8 == 0x1f) {
				memcpy(text, "_NACHRICHTEN_HS_57", 0x13);
			}
			else if (c->type.u8 == 0x20) {
				memcpy(text, "_NACHRICHTEN_HS_56", 0x13);
			}
			else {
				text[0] = 0;
			}
			if (lv->category != 0x1d && lv->category != 0x1f) {
				io_FormatTextBuffer(msg, 0x1c3f, 1, 0x1c39, c->slot_index.u16, c);
			}
			else {
				code = 0x608;
				if (gm_IsWarehouse((char*) c)) {
					io_FormatTextBuffer(msg, 0x1c43);
				}
				else {
					io_FormatTextBuffer(msg, 0x1c44, c);
				}
			}
			if ((main_FrameHandlerStack[main_FrameLoopDepth][0] != (int) d2_RunTradeInventoryPanel ||
				 d2_InteriorBuilding != ((char*) c)) &&
				!(r->f_20.c & 1) && e[0xf2] == 0) {
				if (text[0] != 0) {
					he_MessageBoxQuickjump(
						gm_EntitySlotTable[((HE_ACTION_RECORD*) e)->house].id,
						r->entity_id.s32,
						msg,
						0,
						code,
						c->entity_id.s32,
						-1,
						0,
						text
					);
				}
				else {
					he_MessageBoxQuickjump(
						gm_EntitySlotTable[((HE_ACTION_RECORD*) e)->house].id,
						r->entity_id.s32,
						msg,
						0,
						code,
						c->entity_id.s32,
						-1,
						0,
						0
					);
				}
			}
		}
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(3, e);
	}
	d3_SelectSceneContext(saved, 1);
}
