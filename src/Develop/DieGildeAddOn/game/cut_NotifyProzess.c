#include <string.h>
#include "Develop/DieGildeAddOn/game/event_callbacks.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct unit;
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
struct unit* __cdecl he_StartHandlungSearch(int, ...);
struct unit* __cdecl he_fn_Handlung(void);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_SendCmdMessage(int*, char*, char*, char*);
int __cdecl he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
void __cdecl cm_RequestUpdateStraftatState(int, int, int, int);
extern char str_empty[];

/* Inferred source placement; registration proves the validator slot. */
/* ADDRESS: GOLDTL 0x004dc7d0 */
/* ADDRESS: GOLDDE 0x004c92a0 */
int __cdecl cut_NotifyProzess(char* cmd)
{
    ENTITY_SLOT* a;
    ENTITY_SLOT* b;
    ENTITY_SLOT* c;
    ENTITY_SLOT* d;
    ENTITY_SLOT* e;
    ENTITY_SLOT* f;
    ENTITY_SLOT* bad;
    HE_ACTION_RECORD* unit;
    char suffix[64];
    char text[512];
    int error;

    bad = 0;
    error = 0;
    a = gm_LookupEntityRecordById(*(int*) (cmd + 0x34));
    if (a != 0 && a->entity_state.c != 15 && a->health.c != 0) {
        if (a->f_1b1.c != 0) {
            bad = a;
            error = 7;
            unit = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x3d);
            while (unit != 0) {
                if (unit->f_ac.s32 == a->entity_id.s32) {
                    error = 6;
                    break;
                }
                unit = (HE_ACTION_RECORD*) he_fn_Handlung();
            }
        }
    } else {
        error = 1;
    }
    b = gm_LookupEntityRecordById(*(int*) (cmd + 0x38));
    if (error == 0) {
        if (b != 0 && b->entity_state.c != 15 && b->health.c != 0) {
            /* Native second-participant validation reuses the first. */
            if (a->f_1b1.c != 0) {
                bad = a;
                error = 7;
                unit = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x3d);
                while (unit != 0) {
                    if (unit->f_ac.s32 == a->entity_id.s32) {
                        error = 6;
                        break;
                    }
                    unit = (HE_ACTION_RECORD*) he_fn_Handlung();
                }
            }
        } else {
            error = 2;
        }
    }
    c = gm_LookupEntityRecordById(*(int*) (cmd + 0x3c));
    if (error == 0) {
        if (c != 0 && c->entity_state.c != 15 && c->health.c != 0) {
            if (c->f_1b1.c != 0) {
                bad = c;
                error = 7;
                unit = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x3d);
                while (unit != 0) {
                    if (unit->f_ac.s32 == c->entity_id.s32) {
                        error = 6;
                        break;
                    }
                    unit = (HE_ACTION_RECORD*) he_fn_Handlung();
                }
            }
        } else {
            error = 3;
        }
    }
    d = gm_LookupEntityRecordById(*(int*) (cmd + 0x40));
    if (error == 0) {
        if (d != 0 && d->entity_state.c != 15 && d->health.c != 0) {
            if (d->f_1b1.c != 0) {
                bad = d;
                error = 7;
                unit = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x3d);
                while (unit != 0) {
                    if (unit->f_ac.s32 == d->entity_id.s32) {
                        error = 6;
                        break;
                    }
                    unit = (HE_ACTION_RECORD*) he_fn_Handlung();
                }
            }
        } else {
            error = 4;
        }
    }
    e = gm_LookupEntityRecordById(*(int*) (cmd + 0x44));
    if (error == 0) {
        if (e != 0 && e->entity_state.c != 15 && e->health.c != 0) {
            if (e->f_1b1.c != 0) {
                bad = e;
                error = 7;
                unit = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x3d);
                while (unit != 0) {
                    if (unit->f_ac.s32 == e->entity_id.s32) {
                        error = 6;
                        break;
                    }
                    unit = (HE_ACTION_RECORD*) he_fn_Handlung();
                }
            }
        } else {
            error = 4;
        }
    }
    f = gm_LookupEntityRecordById(*(int*) (cmd + 0x48));
    if (error == 0 && (unsigned char) cmd[0x30] >= 6) {
        if (f != 0 && f->entity_state.c != 15 && f->health.c != 0) {
            if (f->f_1b1.c != 0) {
                bad = f;
                error = 7;
                unit = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x3d);
                while (unit != 0) {
                    if (unit->f_ac.s32 == f->entity_id.s32) {
                        error = 6;
                        break;
                    }
                    unit = (HE_ACTION_RECORD*) he_fn_Handlung();
                }
            }
        } else {
            error = 5;
        }
    }
    if (error == 0) {
        /* Native formatter treats its second word as an ID below 0x4800, otherwise an address. */
        io_FormatTextBuffer(suffix, (int) "%s", 0x11d7);
        if (a->entity_state.c == 6 || a->entity_state.c == 7) {
            io_FormatTextBuffer(text, 0x11d0, b->entity_index.u16);
            strcat(text, suffix);
            he_SendCmdMessage((int*) a, cmd, text, str_empty);
        }
        if (b->entity_state.c == 6 || b->entity_state.c == 7) {
            io_FormatTextBuffer(text, 0x11d1, a->entity_index.u16);
            strcat(text, suffix);
            he_SendCmdMessage((int*) b, cmd, text, str_empty);
        }
        if (c->entity_state.c == 6 || c->entity_state.c == 7) {
            io_FormatTextBuffer(text, 0x11d2, a->entity_index.u16, b->entity_index.u16);
            strcat(text, suffix);
            he_SendCmdMessage((int*) c, cmd, text, str_empty);
        }
        io_FormatTextBuffer(text, 0x11d3, a->entity_index.u16, b->entity_index.u16);
        strcat(text, suffix);
        if (d->entity_state.c == 6 || d->entity_state.c == 7)
            he_SendCmdMessage((int*) d, cmd, text, str_empty);
        if (e->entity_state.c == 6 || e->entity_state.c == 7)
            he_SendCmdMessage((int*) e, cmd, text, str_empty);
        if (f != 0 && (f->entity_state.c == 6 || f->entity_state.c == 7)) {
            io_FormatTextBuffer(text, 0x11d5, a->entity_index.u16, b->entity_index.u16);
            strcat(text, suffix);
            he_SendCmdMessage((int*) f, cmd, text, str_empty);
        }
        return 1;
    }
    switch (error) {
    case 1:
        io_FormatTextBuffer(text, 0x11d8);
        break;
    case 2:
        io_FormatTextBuffer(text, 0x11d9);
        break;
    case 3:
        io_FormatTextBuffer(text, 0x11da);
        break;
    case 4:
        io_FormatTextBuffer(text, 0x11db);
        break;
    case 5:
        io_FormatTextBuffer(text, 0x11dc);
        break;
    case 6:
        io_FormatTextBuffer(text, 0x11df, bad->entity_index.u16);
        break;
    case 7:
        io_FormatTextBuffer(text, 0x11de, bad->entity_index.u16);
        break;
    }
    if (a != 0 && a != bad && (a->entity_state.c == 6 || a->entity_state.c == 7))
        he_PostEntityMessage(a->entity_id.s32, -1, text, 0, 0x5f5, 0);
    if (b != 0 && b != bad && (b->entity_state.c == 6 || b->entity_state.c == 7))
        he_PostEntityMessage(b->entity_id.s32, -1, text, 0, 0x5f5, 0);
    if (c != 0 && c != bad && (c->entity_state.c == 6 || c->entity_state.c == 7))
        he_PostEntityMessage(c->entity_id.s32, -1, text, 0, 0x5f5, 0);
    if (d != 0 && d != bad && (d->entity_state.c == 6 || d->entity_state.c == 7))
        he_PostEntityMessage(d->entity_id.s32, -1, text, 0, 0x5f5, 0);
    if (e != 0 && e != bad && (e->entity_state.c == 6 || e->entity_state.c == 7))
        he_PostEntityMessage(e->entity_id.s32, -1, text, 0, 0x5f5, 0);
    if (f != 0 && f != bad && (f->entity_state.c == 6 || f->entity_state.c == 7))
        he_PostEntityMessage(f->entity_id.s32, -1, text, 0, 0x5f5, 0);
    cm_RequestUpdateStraftatState(*(int*) (cmd + 0x34), *(int*) (cmd + 0x34), *(int*) (cmd + 0x7c), 0);
    return 0;
}
