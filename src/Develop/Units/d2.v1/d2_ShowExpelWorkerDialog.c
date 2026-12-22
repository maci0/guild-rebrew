/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char str_NACHRICHTEN_HS_20[];
extern char str_privillegien_arbeiter_ausweisen[];
/* clang-format off */
#include <string.h>
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
/* clang-format on */

typedef struct {
	int a;
	int size;
	int cd_lo;
	int cd_hi;
	int kind;
	int pad14[15];
} ExpelWorkerReq;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern unsigned int d2_ShowExpelWorkerDialog(char* entity, int* action);
/* clang-format on */

#ifdef REBREW_GOLD
#define VA_5D81F0 ((int) d2_ShowExpelWorkerDialog)
#else
#define VA_5D81F0 ((int) d2_ShowExpelWorkerDialog)
#endif

extern const int gm_TargetPersonTypeMask;
extern int gm_TargetPersonFilter;
extern int io_RightButtonReleased;

extern char* gm_LookupEntityRecordById(int);
extern char* gm_StartFilteredEntitySearch(int, int, int);
extern int cm_RequestChangeBits(int, int, int, int, int);
extern void io_FormatTextBuffer(char*, int, ...);
extern void he_PostEntityMessage(int, int, char*, int, int, char*);
extern void gm_TransferEntityBuildings(void* fromEntity, void* toEntity);
extern char* d2_RunCityScrollMapDialog(int, int*, char*, int, int);
extern int d2_LoadForm(int, int, char*);
extern void d2_SetOverlayAnimation(int, int);
extern void d2_CenterDialogWindows(int);
extern void d2_SetForm(int, int);
int io_AppendText(char*, ...);
extern int d2_GetWindowListItem(int, int, int);
extern int d2_CheckActionBlocker(char*, int);
extern void cm_StepCommandQueue(void);
extern void d2_ShowModalMessageBox(char*, int);
extern int gm_RandomMod(int);
extern int main_RunFrameLoop(int, int);
extern void d2_DestroyForm(int);

/* Validates the current entity action against its target and executes the
 * action's announce/notify path; returns one of the 0x10/0x20/0x60/0x81 codes. */
/* ADDRESS: GOLD 0x005cbf50 */
/* ADDRESS: GOLDTL 0x005d81f0 */
/* ADDRESS: GOLDDETL 0x005b9a50 */
/* ADDRESS: GOLDDE 0x005cbe00 */
unsigned int d2_ShowExpelWorkerDialog(char* entity, int* action)
{
	ExpelWorkerReq found;
	char text[512];
	char name[256];
	ENTITY_SLOT* ent;
	char* other;
	char* rec;
	ENTITY_SLOT* state_ptr;
	int i;
	int j;
	int count;
	int kid;
	int ret;
	int thr;
	int r;

	if (*(unsigned char*) (entity + 2) != 6) {
		if (*(int*) (entity + 0x194) < 5) {
			return 0x20;
		}
		if (*action == 3 && (*(int*) (entity + 0x1c8) & 0x80) == 0) {
			other = entity;
		}
		else {
			if (*action != 4) {
				goto fail60;
			}
			other = (char*) action[0x87];
			if (other == 0) {
				goto fail60;
			}
			if ((*(int*) (other + 0x1c8) & 0x80) != 0) {
				goto fail60;
			}
		}
		ent = (ENTITY_SLOT*) gm_LookupEntityRecordById(action[0x85]);
		if (ent == 0) {
			goto fail60;
		}
		rec = gm_StartFilteredEntitySearch(1, 1, action[0x86]);
		if (rec == 0) {
			goto fail60;
		}
		cm_RequestModifyHealth(*(int*) (entity + 4), -5);
		cm_RequestChangeBits(*(int*) (other + 4), 0x1c8, 4, 0x80, 0);
		if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (rec + 0x27)].entity_type == 6 ||
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (rec + 0x27)].entity_type == 7) {
			io_FormatTextBuffer(text, 0x1ddf, *(unsigned short*) entity, rec, ent->entity_index.u16);
			he_PostEntityMessage(
				*(unsigned short*) (rec + 0x27),
				*(unsigned short*) (rec + 0x27),
				text,
				0,
				0x5fb,
				(char*) &str_NACHRICHTEN_HS_20
			);
		}
		gm_TransferEntityBuildings((char*) ent, (void*) gm_CityEntity);
		cm_RequestKillSpieler(ent->entity_id.s32, 1);
		return 0x10;
	}
	memset(&found, 0, sizeof(found));
	if (*action == 3) {
		other = entity;
	}
	else {
		if (*action != 4 || action[0x87] == 0) {
			goto fail60;
		}
		other = (char*) action[0x87];
	}
	if ((*(unsigned char*) (other + 0x1c8) & 0x80) != 0) {
		io_FormatTextBuffer(name, 0x1ce0);
		d2_ShowModalMessageBox(name, 0);
		return 0x81;
	}
	ret = 0;
	found.size = 0x410;
	found.kind = 6;
	found.cd_lo = gm_TargetPersonTypeMask;
	found.cd_hi = gm_TargetPersonFilter;
	found.a = 0;
#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLDDE)
	io_FormatTextBuffer(name, 0x1ddc); /* the German v2.06 client has its own text id here */
#else
	io_FormatTextBuffer(name, 0x9b);
#endif
	rec = d2_RunCityScrollMapDialog(1, (int*) &found, name, 0, 0);
	if (rec == 0) {
		return 0;
	}
	if (*(unsigned short*) (rec + 0x27) == 0xffff) {
		return 0;
	}
	state_ptr =
		(ENTITY_SLOT*) ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (rec + 0x27)]);
	j = d2_LoadForm(0, 0, (char*) &str_privillegien_arbeiter_ausweisen);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(j);
	d2_SetForm(j, 1);
	i = io_AppendText((char*) (0x1ddd), 5, state_ptr->entity_index.u16, rec);
	kid = d2_GetWindowListItem(j, 1, i);
	i = d2_GetWindowListItem(j, 1, i + 1);
	d2_DialogButtonAction = -1;
	do {
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == kid) {
				if (d2_CheckActionBlocker(entity, 5) != 0) {
					cm_RequestModifyHealth(*(int*) (entity + 4), -5);
					thr = cm_RequestChangeBits(*(int*) (other + 4), 0x1c8, 4, 0x80, 0);
					while (cm_GetCommandStatus(thr) == 0) {
						cm_StepCommandQueue();
					}
					io_FormatTextBuffer(text, 0x1dde);
					d2_ShowModalMessageBox(text, 0);
					r = gm_RandomMod(0x300) & 0xffff;
					ent = 0;
					count = 0x300;
					do {
						if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[r].entity_index != 0xffff &&
							(*(char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[r].ptr_16c) == rec &&
							((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[r].entity_type == 0) {
							ent = (ENTITY_SLOT*) ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[r]);
							break;
						}
						count -= 1;
						r = (r + 1) % 0x300;
					} while (count != 0);
					if (ent != 0) {
						if (state_ptr->entity_state.u8 == 6 || state_ptr->entity_state.u8 == 7) {
							io_FormatTextBuffer(text, 0x1ddf, *(unsigned short*) entity, rec, ent->entity_index.u16);
							he_PostEntityMessage(
								state_ptr->entity_id.s32,
								state_ptr->entity_id.s32,
								text,
								0,
								0x5fb,
								(char*) &str_NACHRICHTEN_HS_20
							);
						}
						gm_TransferEntityBuildings((char*) ent, (void*) gm_CityEntity);
						cm_RequestKillSpieler(ent->entity_id.s32, 1);
					}
					ret = 0x81;
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == i) {
				d2_DialogCloseRequested = 1;
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_ShowExpelWorkerDialog, 0x657c7) != 0);
	d2_DestroyForm(j);
	return ret;
fail60:
	return 0x60;
}
