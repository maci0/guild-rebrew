#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern void *__cdecl gm_LookupEntityRecordById(int);
extern void *__cdecl ch_SpawnEntityCharacter(void *, void *, int, int, int, unsigned long);
extern void __cdecl cm_RequestChrMoveToUniverse(void *, int, int, unsigned long);
extern void __cdecl d2_ClearStatusTextSlots(void);
extern int __cdecl main_RunFrameLoop(unsigned long, int);
extern void *__cdecl RegisterStatusText(unsigned long, long, int);
extern void __cdecl d2_StartEntfuehrungDialog(long);
extern void __cdecl d2_RunLoesegeldDialog(long);
extern void __cdecl d2_AttemptThiefRescue(long);
extern void __cdecl ch_DestroyCharacter(void *);
extern int d3_CurrentContextIndex, sv_ClickedObjekt, d2_SelectedEntityUiFlags;
extern char gm_EntityIdField[];
extern unsigned short gm_LocalPlayerSlot;
/* ADDRESS: GOLDTL 0x005af140 */
void __cdecl d2_RunKerkerZelleMenu(void *a0, void *a1)
{
    void *esi, *edi, *ebx, *ebp;
    long made, cur;
    int v, w;

    esi = 0;
    edi = 0;
    ebx = 0;
    ebp = 0;
    made = 0;

    v = *(int *)((char *)a0 + 0x65);
    if (v != -1) {
        esi = gm_LookupEntityRecordById(v);
        if (esi != 0) {
            if (((ENTITY_SLOT*) esi)->f_184.vp == 0) {
                if ((unsigned char)*((char *)esi + 2) != 6 &&
                    (unsigned char)*((char *)esi + 2) != 7) {
                    made = (long)ch_SpawnEntityCharacter(esi, (void*)d3_CurrentContextIndex,
                                             0, 0, 0, 0x6a69a8);
                }
            }
            if (((ENTITY_SLOT*) esi)->f_184.vp != 0) {
                v = *(int *)((char *)a1 + 2);
                w = *(int *)(((ENTITY_SLOT*) esi)->f_184.p + 0x30);
                if (w != v) {
                    cm_RequestChrMoveToUniverse(((ENTITY_SLOT*) esi)->entity_id.vp,
                                *(int *)((char *)a0 + 1), v, 0x6a69a8);
                }
            }
        }
    }

    d2_ClearStatusTextSlots();
    while (main_RunFrameLoop(0x5af140, 0x67fff)) {
        if (d2_SelectedEntityUiFlags & 0x200) {
            edi = RegisterStatusText(0x6ab334, *(long *)0x14ab9fc, 0x16);
            ebx = RegisterStatusText(0x6ab320, *(long *)0x14aba2c, 0x16);
        }
        if (esi != 0) {
            if (*(int *)(gm_EntityIdField +
                         (unsigned long)(gm_LocalPlayerSlot) * 540) ==
                ((ENTITY_SLOT*) esi)->entity_id.s32) {
                if ((unsigned char)*((char *)esi + 0x1b1) > 0) {
                    ebp = RegisterStatusText(0x6ab30c, *(long *)0x14b52dc, 0x16);
                }
            }
        }
        cur = sv_ClickedObjekt;
        if (cur != 0) {
            if (cur == (long)edi)
                d2_StartEntfuehrungDialog(made);
            else if (cur == (long)ebx)
                d2_RunLoesegeldDialog(made);
            else if (cur == (long)ebp)
                d2_AttemptThiefRescue(made);
        }
    }

    if (made != 0 && esi != 0) {
        ch_DestroyCharacter((void *)made);
        ((ENTITY_SLOT*) esi)->f_184.vp = 0;
    }
    return;
}
