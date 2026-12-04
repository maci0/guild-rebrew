#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
extern int he_MaxActiveEventIndex, he_ActiveActionCount;
#include "Develop/Units/m_alloc/m_alloc.h"
extern char str_messagebox[11];
extern char str_f3_alwin_t_d[13];
extern int he_ActionSlots;
extern int he_EventDeals;

/* ADDRESS: GOLDTL 0x00524b50 */
/* ADDRESS: GOLDDE 0x0050de20 */
int __cdecl ls_LoadActionsAndEvents(void *S)
{
    unsigned char *rec, *p;
    int cnt, c2, i, j;

    he_FreeAllActions();
    if (!ls_ReadVfsDataChecked(&cnt, 4, 1, S))
        return 0;
    if (!ls_ReadVfsDataChecked(&c2, 4, 1, S))
        return 0;
    he_LastEventSlot = 0;
    he_MaxActiveEventIndex = 0;
    he_ActiveActionCount = 0;
    i = 0;
    if (cnt > 0) {
        do {
            rec = (unsigned char *) &he_ActionSlots + i * 0x14c;
            if (!ls_ReadVfsDataChecked(rec + 0x00, 1, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x04, 4, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x08, 2, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x0c, 4, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x10, 4, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x14, 0x30, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x44, 0x0e, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x52, 0x0e, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x60, 0x0e, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x70, 4, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x78, 1, 1, S))
                return 0;
            if (ls_SaveVersion >= 0x1002f) {
                for (j = 0; j < 8; j++)
                    if (!ls_ReadVfsDataChecked(rec + 0x8c + 4 * j, 4, 1, S))
                        return 0;
            }
            *(int *)(rec + 0x7c) = 0;
            *(int *)(rec + 0x80) = 0;
            if (!ls_ReadVfsDataChecked(rec + 0x80, 4, 1, S))
                return 0;
            if (*(int *)(rec + 0x80) != 0) {
                p = m_alloc(0x400, str_messagebox);
                *(unsigned char **)(rec + 0x7c) = p;
                if (!ls_ReadVfsDataChecked(p, *(int *)(rec + 0x80), 1, S))
                    return 0;
            }
            if (rec[0x00] == 0x0c) {
                if (!ls_ReadVfsDataChecked(rec + 0xac, c2, 1, S))
                    return 0;
                *(unsigned char **)(rec + 0xbc) =
                    m_alloc(0x58, str_f3_alwin_t_d);
            } else if (rec[0x00] == 0x0d) {
                if (!ls_ReadVfsDataChecked(rec + 0xac, c2, 1, S))
                    return 0;
                *(int *)(rec + 0xbc) = -1;
                if (*(int *)(rec + 0x70) == 6)
                    rec[0xd0] = 0;
            } else {
                if (!ls_ReadVfsDataChecked(rec + 0xac, c2, 1, S))
                    return 0;
            }
            if (rec[0x78] & 8) {
                *(unsigned char **)(0x7d1980 + 4 * he_MaxActiveEventIndex) = rec;
                he_MaxActiveEventIndex += 1;
            }
            i = he_ActiveActionCount + 1;
            he_ActiveActionCount = i;
        } while (i < cnt);
    }
    he_LastEventSlot = i;
    if (!ls_ReadVfsDataChecked(&cnt, 4, 1, S))
        return 0;
    if (cnt > 0) {
        for (i = 0; i < cnt; i++) {
            rec = (unsigned char *) &he_EventDeals + i * 0xa4;
            *(int *)rec = 0;
            if (!ls_ReadVfsDataChecked(rec + 0x00, 4, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x04, 1, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x08, 4, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x0c, 4, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x10, 4, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x14, 0x0e, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x22, 0x80, 1, S))
                return 0;
        }
    }
    if (!ls_ReadVfsDataChecked(&cnt, 4, 1, S))
        return 0;
    if (cnt > 0) {
        for (i = 0; i < cnt; i++) {
            rec = (unsigned char *)0x7dcae4 + i * 0x50;
            if (!ls_ReadVfsDataChecked(rec - 4, 1, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x00, 4, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x04, 4, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x08, 4, 1, S))
                return 0;
            if (!ls_ReadVfsDataChecked(rec + 0x0c, 0x40, 1, S))
                return 0;
        }
    }
    return 1;
}
