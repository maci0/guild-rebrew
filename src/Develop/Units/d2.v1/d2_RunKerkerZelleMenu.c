#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern void *gm_LookupEntityRecordById(int);
extern void *ch_SpawnEntityCharacter(void *, void *, int, int, int, unsigned long);
extern void cm_RequestChrMoveToUniverse(void *, int, int, unsigned long);
extern int main_RunFrameLoop(unsigned long, int);
extern void *RegisterStatusText(unsigned long, long, int);
extern void d2_StartEntfuehrungDialog(long);
extern void d2_RunLoesegeldDialog(long);
extern void d2_AttemptThiefRescue(long);
extern void ch_DestroyCharacter(void *);
extern int sv_ClickedObjekt, d2_SelectedEntityUiFlags;
/* ADDRESS: GOLDTL 0x005af140 */
void d2_RunKerkerZelleMenu(void* a0, void* a1)
{
	void* esi;
	void* edi;
	void* ebp;
	void* ebx;
	volatile long made;
	int v, w;
	void* p;

	esi = 0;
	edi = 0;
	ebp = 0;
	ebx = 0;
	made = 0;

	v = *(int*) ((char*) a0 + 0x65);
	if (v != -1) {
		esi = gm_LookupEntityRecordById(v);
		if (esi != 0) {
			if (((ENTITY_SLOT*) esi)->f_184.vp == 0) {
				if ((unsigned char) *((char*) esi + 2) != 6 && (unsigned char) *((char*) esi + 2) != 7) {
					made = (long) ch_SpawnEntityCharacter(esi, (void*) d3_CurrentContextIndex, 0, 0, 0, 0x6a69a8);
				}
			}
			if (((ENTITY_SLOT*) esi)->f_184.vp != 0) {
				v = *(int*) ((char*) a1 + 2);
				a1 = 0;
				if (*(int*) ((char*) ((ENTITY_SLOT*) esi)->f_184.p + 0x30) != v) {
					cm_RequestChrMoveToUniverse(
						((ENTITY_SLOT*) esi)->entity_id.vp,
						*(int*) ((char*) a0 + 1),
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
			if ((unsigned char) (v >> 8) & 2) {
				edi = RegisterStatusText(0x6ab334, *(long*) 0x14ab9fc, 0x16);
				ebp = RegisterStatusText(0x6ab320, *(long*) 0x14aba2c, 0x16);
			}
			if (esi != 0) {
				v = ((ENTITY_SLOT*) esi)->entity_id.s32;
				if (((int*) gm_EntityIdField)[(unsigned short) gm_LocalPlayerSlot * 135] == v) {
					if ((unsigned char) *((char*) esi + 0x1b1) > 0) {
						ebx = RegisterStatusText(0x6ab30c, *(long*) 0x14b52dc, 0x16);
					}
				}
			}
			v = sv_ClickedObjekt;
			if (v != 0) {
				if (v == (long) edi) {
					d2_StartEntfuehrungDialog(made);
				}
				else if (v == (long) ebp) {
					d2_RunLoesegeldDialog(made);
				}
				else if (v == (long) ebx) {
					d2_AttemptThiefRescue(made);
				}
			}
		} while (main_RunFrameLoop(0x5af140, 0x67fff));
	}

	if (made != 0 && esi != 0) {
		ch_DestroyCharacter((void*) made);
		((ENTITY_SLOT*) esi)->f_184.vp = 0;
	}
	return;
}
