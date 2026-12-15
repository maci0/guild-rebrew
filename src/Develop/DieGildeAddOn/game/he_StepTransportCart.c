#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char d3_Universes[];

/* Transport event step: on the first call starts the transport (flag */
/* +0xd0); afterwards, once the carrier arrived (within 100 units of +0xd8) */
/* or +0xd4 ran past 6, files the arrival message and schedules the next */
/* step (+0x84). */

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
extern int d3_CurrentContextIndex;
extern Slot21c gm_EntitySlotTable[];
extern int main_FrameHandlerStack[];
extern int main_FrameLoopDepth;
extern char* d2_VisitedBuilding;
extern unsigned short* sv_SelectedBuilding;

char* gm_StartFilteredEntitySearch(int, ...);
char* gm_FindRecordById(int);
void he_ApplyTransportSpeedModifiers(char* e, char* r);
void cm_SendCancelCharacterActions(int);
int ch_StartMovement(int who, int key, int target, char* name, int mode, char* text);
int cm_RequestMoveObjekt(int, int, int);
#include "Develop/Units/d3/client_scene_transform.h"
int gm_IsWarehouse(char*);
void cm_SendCreateAction0x38(int, int);
int cm_RequestChangeBits(int, int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
char* gm_FindBuildingPrimarySlot(char*);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
int cm_SendSetHE(int, char*);
void d3_SelectSceneContext(int, int);
void d2_RunTradeInventoryPanel(void*, int);

/* ADDRESS: GOLDDE 0x00543980 */
/* ADDRESS: GOLD 0x005555a0 */
void he_StepTransportCart(char* e)
{
	BUILDING_RECORD* s44;
	Level* lv;
	int saved;
	char buf[0x400];
	BUILDING_RECORD* b;
	char* c;
	OBJECT_INSTANCE* r;
	char* o;
	char* h;
	unsigned char k;
	unsigned short w;

	s44 = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x44);
	gm_StartFilteredEntitySearch(1, 0, 0x45);
	b = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
	lv = (Level*) (lpGebaeudePROT + b->type.u8 * sizeof(Level));
	c = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b4.s32);
	saved = d3_CurrentContextIndex;
	r = (OBJECT_INSTANCE*) gm_FindRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
	if (r == 0) {
		return;
	}
	he_ApplyTransportSpeedModifiers(e, (char*) r);
	if (e[0xd0] == 0) {
		cm_SendCancelCharacterActions(r->entity_id.s32);
		ch_StartMovement(r->entity_id.s32, ((BUILDING_RECORD*) c)->entity_id.s32, -1, 0, 1, "Trans");
		((HE_ACTION_RECORD*) e)->f_ec = cm_RequestMoveObjekt(s44->entity_id.s32, b->entity_id.s32, r->entity_id.s32);
		e[0xd0] = 1;
	}
	else {
		o = r->f_3b;
		if (o != 0 && *(int*) (o + 0x128) == 0 &&
			((*(int*) (o + 0x88) == (int) &d3_Universes &&
			  CompareVector3WithinTolerance((float*) (*(char**) (o + 0x34) + 0x4c), (float*) (e + 0xd8), 100.0f)) ||
			 ((HE_ACTION_RECORD*) e)->f_d4 > 6)) {
			if (!gm_IsWarehouse(c)) {
				((HE_ACTION_RECORD*) e)->f_ec =
					cm_RequestMoveObjekt(((BUILDING_RECORD*) c)->entity_id.s32, s44->entity_id.s32, r->entity_id.s32);
				cm_SendCreateAction0x38(r->entity_id.s32, 0);
			}
			cm_RequestChangeBits(r->entity_id.s32, 0x13, 1, 0, 0x40);
			if (gm_IsWarehouse(c)) { /* NOLINT(bugprone-branch-clone): Preserve the two warehouse checks. */
				io_FormatTextBuffer(buf, 0x1c43);
			}
			else if (lv->kind != 0x1d && lv->kind != 0x1f) {
				io_FormatTextBuffer(buf, 0x1c41, 1, 0x1c39, b, ((BUILDING_RECORD*) c)->slot_index.u16, c);
			}
			else if (gm_IsWarehouse(c)) {
				io_FormatTextBuffer(buf, 0x1c43);
			}
			else {
				io_FormatTextBuffer(buf, 0x1c44, c);
			}
			k = gm_EntitySlotTable[((HE_ACTION_RECORD*) e)->house].kind;
			if (k == 6 || k == 7) {
				if (((Handler*) main_FrameHandlerStack)[main_FrameLoopDepth].fn == d2_RunTradeInventoryPanel) {
					if (d2_VisitedBuilding == c) {
						goto done;
					}
					if (gm_IsWarehouse(c) && sv_SelectedBuilding != 0) {
						w = *sv_SelectedBuilding;
						if ((w >= 0x92 && w <= 0x97) || w == 0x2db) {
							goto done;
						}
					}
				}
				if (!(r->f_20.c & 1) && e[0xf2] == 0) {
					h = gm_FindBuildingPrimarySlot(c);
					if (h != 0) {
						he_MessageBoxQuickjump(
							gm_EntitySlotTable[((HE_ACTION_RECORD*) e)->house].id,
							r->entity_id.s32,
							buf,
							0,
							0x608,
							((BUILDING_RECORD*) c)->entity_id.s32,
							((OBJECT_INSTANCE*) h)->entity_id.s32,
							0,
							0
						);
					}
					else {
						he_MessageBoxQuickjump(
							gm_EntitySlotTable[((HE_ACTION_RECORD*) e)->house].id,
							r->entity_id.s32,
							buf,
							0,
							0x608,
							((BUILDING_RECORD*) c)->entity_id.s32,
							-1,
							0,
							0
						);
					}
				}
			}
		done:
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(3, e);
		}
	}
	d3_SelectSceneContext(saved, 1);
}
