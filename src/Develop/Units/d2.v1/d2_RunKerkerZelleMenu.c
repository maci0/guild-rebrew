#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern void* gm_LookupEntityRecordById(int);
extern void* ch_SpawnEntityCharacter(void*, void*, int, int, int, unsigned long);
extern void cm_RequestChrMoveToUniverse(void*, int, int, unsigned long);
extern int main_RunFrameLoop(unsigned long, int);
extern void* RegisterStatusText(unsigned long, long, int);
extern void d2_StartEntfuehrungDialog(long);
extern void d2_RunLoesegeldDialog(long);
extern void d2_AttemptThiefRescue(long);
extern void ch_DestroyCharacter(void*);
extern int sv_ClickedObjekt, d2_SelectedEntityUiFlags;
/* ADDRESS: GOLDTL 0x005af140 */
void d2_RunKerkerZelleMenu(void* buildingEntity, void* visitMessage)
{
	register void* esi;
	register void* edi;
	register void* ebx;
	register void* ebp;
	long made;
	register int v;
	register int w;

	v = *(int*) ((char*) buildingEntity + 0x65);
	esi = 0;
	edi = 0;
	ebp = 0;
	ebx = 0;
	made = 0;
	if (v != -1) {
		esi = gm_LookupEntityRecordById(v);
		if (esi != 0) {
			if (((ENTITY_SLOT*) esi)->character_instance.vp == 0) {
				if ((unsigned char) *((char*) esi + 2) != 6 && (unsigned char) *((char*) esi + 2) != 7) {
					w = d3_CurrentContextIndex;
					made = (long) ch_SpawnEntityCharacter(esi, (void*) w, 0, 0, 0, 0x6a69a8);
				}
			}
			if (((ENTITY_SLOT*) esi)->character_instance.vp != 0) {
				w = *(int*) (((ENTITY_SLOT*) esi)->character_instance.p + 0x30);
				v = *(int*) ((char*) visitMessage + 2);
				if (w != v) {
					cm_RequestChrMoveToUniverse(
						((ENTITY_SLOT*) esi)->entity_id.vp,
						*(int*) ((char*) buildingEntity + 1),
						v,
						0x6a69a8
					);
				}
			}
		}
	}

	d2_ClearStatusTextSlots();
	if (main_RunFrameLoop(0x5af140, 0x67fff)) {
		do {
			v = d2_SelectedEntityUiFlags;
			if (v & 0x200) {
				edi = RegisterStatusText(0x6ab334, *(long*) 0x14ab9fc, 0x16);
				ebp = RegisterStatusText(0x6ab320, *(long*) 0x14aba2c, 0x16);
			}
			if (esi != 0) {
				w = ((ENTITY_SLOT*) esi)->entity_id.s32;
				v = gm_LocalPlayerSlot;
				if (((int (*)[135]) gm_EntityIdField)[v][0] == w) {
					if ((unsigned char) *((char*) esi + 0x1b1) > 0) {
						ebx = RegisterStatusText(0x6ab30c, *(long*) 0x14b52dc, 0x16);
					}
				}
			}
			if (sv_ClickedObjekt != 0) {
				if (sv_ClickedObjekt == (long) edi) {
					d2_StartEntfuehrungDialog(made);
				}
				else if (sv_ClickedObjekt == (long) ebx) {
					d2_RunLoesegeldDialog(made);
				}
				else if (sv_ClickedObjekt == (long) ebp) {
					d2_AttemptThiefRescue(made);
				}
			}
		} while (main_RunFrameLoop(0x5af140, 0x67fff));
	}

	if (made != 0 && esi != 0) {
		ch_DestroyCharacter((void*) made);
		((ENTITY_SLOT*) esi)->character_instance.vp = 0;
	}
	return;
}
