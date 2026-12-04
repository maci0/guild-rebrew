#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
typedef unsigned char u8;
typedef unsigned short u16;
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_empty[];
extern char str_locations_zirkuszelt_theaterauffuehrung_esc[];

int __cdecl cm_GetCommandStatus(int);
BUILDING_RECORD* __cdecl gm_SearchTable67(int);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, int);
int __cdecl gm_AddTime(char*, int, int, int);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_MessageBoxQuickjump(int, int, char*, int, int, int, int, char*,
                          char*);
int __cdecl init_EnsureObjektSceneContext(int);
void __cdecl d3_SelectSceneContext(int, int);
EVT_SCRIPT_RECORD* __cdecl evt_LoadGfxScript(char*);
void __cdecl evt_CallScriptFunction(void*, int, int);
void __cdecl he_FreeAction(char*);
int __cdecl cm_SendSetHE(int, char*);

/* ADDRESS: GOLDTL 0x0057cbc0 */
/* ADDRESS: GOLDDE 0x005629f0 */
void __cdecl he_UpdateEvent0a0(char* p)
{
    char buf[0x400];
    BUILDING_RECORD* s;
    OBJECT_INSTANCE* wnd;
    EVT_SCRIPT_RECORD* e;
    ENTITY_SLOT* tbl;
    int w;
    int r;
    int gfx;

    if (((HE_ACTION_RECORD*) p)->f_84 != -1 && cm_GetCommandStatus(((HE_ACTION_RECORD*) p)->f_84) == 0)
        return;
    if (((HE_ACTION_RECORD*) p)->f_70 == -1 || ((HE_ACTION_RECORD*) p)->f_70 == -2) {
        he_FreeAction(p);
        return;
    }
    if (((HE_ACTION_RECORD*) p)->f_70 == 0) {
        wnd = 0;
        s = gm_SearchTable67(((HE_ACTION_RECORD*) p)->f_10);
        if (s != 0)
            wnd = gm_QueryEntities(s->f_5d.s32, 1, 0, 0x27f);
        gm_AddTime(p + 0x52, 2, 0, 0);
        if (wnd != 0) {
            w = s->slot_index.u16;
            tbl = ((ENTITY_SLOT*) &((ENTITY_RECORD*)gm_EntitySlotTable)[w]);
            io_FormatTextBuffer(buf, 0x4205, s);
            he_MessageBoxQuickjump(tbl->entity_id.s32, tbl->entity_id.s32, buf, 0, 0x5fc,
                         s->entity_id.s32, wnd->entity_id.s32, str_empty,
                         str_empty);
            gfx = d3_CurrentContextIndex;
            r = init_EnsureObjektSceneContext((int) wnd);
            d3_SelectSceneContext(r, 1);
            e = evt_LoadGfxScript(str_locations_zirkuszelt_theaterauffuehrung_esc);
            if (e != 0) {
                e->f_104 = wnd->entity_id.s32;
                e->f_c8c = 1;
                evt_CallScriptFunction(e, 1, ((HE_ACTION_RECORD*) p)->f_ac.s32);
            }
            d3_SelectSceneContext(gfx, 1);
        }
        ((HE_ACTION_RECORD*) p)->f_58 = 0;
        ((HE_ACTION_RECORD*) p)->f_70 = 1;
        return;
    }
    if (((HE_ACTION_RECORD*) p)->f_70 == 1 && (((HE_ACTION_RECORD*) p)->flags.u8 & 4) == 0) {
        he_AwardEvent0a0Bonus(p);
        ((HE_ACTION_RECORD*) p)->f_84 = cm_SendSetHE(-1, p);
    }
}
