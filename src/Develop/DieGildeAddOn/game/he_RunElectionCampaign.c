#include "Develop/client_types.h"
#pragma pack(push, 2)
/* SIZE 0xe */
#include "Develop/DieGildeAddOn/game/entity_record.h"


#pragma pack(pop)


extern pos14_7f4c00 gm_GameTime;
extern int gm_CityEntity;
extern char str_stammtisch_clear_HE[];

void he_FreeAction(char*);
int cm_GetCommandStatus(int);
void gm_ResolveEntityById(char**, int, int, int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int cm_SendSetHE(int, char*);
char* gm_QueryEntities(int, int, int, int, int);
int gm_GetElapsedMinutes(pos14_7f4c00*, pos14_7f4c00*);
void gm_HandleAllianceCommand(int, char*, char*, int);
int gm_RandomMod(int);
void cm_SendLogAction(char*);
void cm_RequestJoinLeaveElection(int*);
void cm_SendTraceEnd(char*);

/* ADDRESS: GOLDTL 0x0054a210 */
/* ADDRESS: GOLDDE 0x005306f0 */
void he_RunElectionCampaign(char* action)
{
    char* o;
    char* sel;
    char* rec;
    int ev;
    int none;
    int loc[3];

    o = action;
    none = -1;
    if (*(int*) (o + 0x70) == none || *(int*) (o + 0x70) == -2) {
        he_FreeAction(o);
        return;
    }
    if (!(*(unsigned char*) (o + 0x78) & 4)) {
        ev = *(int*) (o + 0x84);
        if (ev != none && cm_GetCommandStatus(ev) == 0) {
            return;
        }
        *(int*) (o + 0x84) = none;
        gm_ResolveEntityById(&action, 0, 0, *(int*) (o + 0xac));
        if (action == 0) {
            gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 5, 0);
            cm_SendSetHE(none, o);
            return;
        }
        sel = gm_QueryEntities(*(int*) (action + 0x5d), 2, 6, 0, 0x12d);
        if (sel == 0) {
            gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 5, 0);
            cm_SendSetHE(none, o);
            return;
        }
        if (*(unsigned short*) (action + 0x27) != 0xffff) {
            rec = ((char *)&((ENTITY_RECORD_VIEW *)gm_EntitySlotTable)[*(unsigned short*) (action + 0x27)]);
            if (rec != 0 && rec != (char*) gm_CityEntity && *(char*)&((ENTITY_RECORD_VIEW*)rec)->health != 0 && *(char*)&((ENTITY_RECORD_VIEW*)rec)->entity_type != 0xf) {
                if (*(int*) (o + 0xc0) == 1) {
                    gm_HandleAllianceCommand(0x6e657720, action, sel, -1);
                    *(int*) (o + 0xc0) = *(int*) (o + 0xc0) - 1;
                    *(pos14_7f4c00*) (o + 0x52) = gm_GameTime;


                    gm_AddTime((pos14_7f4c00*) (o + 0x52), 1, 0, 0);
                    *(pos14_7f4c00*) (o + 0xb0) = gm_GameTime;
                    gm_AddTime((pos14_7f4c00*) (o + 0xb0), 0x18, 0, 0);
                    *(int*) (o + 0xb6) = 0;
                    *(short*) (o + 0xb4) = gm_RandomMod(4) + 0x13;
                    cm_SendSetHE(0, o);
                    return;


                }
                else {
                    if (gm_GetElapsedMinutes(&gm_GameTime, (pos14_7f4c00*) (o + 0xb0)) > 0) {
                        gm_AddTime((pos14_7f4c00*) (o + 0x52), 1, 0, 0);
                        cm_SendSetHE(0, o);
                        return;
                    }
                    gm_HandleAllianceCommand(0x65786563, action, sel, -1);
                    *(pos14_7f4c00*) (o + 0x52) = gm_GameTime;


                    gm_AddTime((pos14_7f4c00*) (o + 0x52), 1, 0, 0);
                    *(pos14_7f4c00*) (o + 0xb0) = gm_GameTime;
                    gm_AddTime((pos14_7f4c00*) (o + 0xb0), 0x18, 0, 0);
                    *(int*) (o + 0xb6) = 0;
                    *(short*) (o + 0xb4) = gm_RandomMod(4) + 0x13;
                    cm_SendSetHE(0, o);
                    return;


                }
            }
        }
        if (*(int*) (o + 0xc0) == 0) {
            loc[0] = 0x636c6572;
            loc[1] = none;
            loc[2] = *(int*) (action + 1);
            cm_SendLogAction(str_stammtisch_clear_HE);
            cm_RequestJoinLeaveElection(loc);
            cm_SendTraceEnd(str_stammtisch_clear_HE);
            *(int*) (o + 0xc0) = *(int*) (o + 0xc0) + 1;
        }
        *(pos14_7f4c00*) (o + 0x52) = gm_GameTime;


        gm_AddTime((pos14_7f4c00*) (o + 0x52), 1, 0, 0);
        *(pos14_7f4c00*) (o + 0xb0) = gm_GameTime;


        gm_AddTime((pos14_7f4c00*) (o + 0xb0), 0x18, 0, 0);
        *(int*) (o + 0xb6) = 0;
        *(short*) (o + 0xb4) = gm_RandomMod(4) + 0x13;
        cm_SendSetHE(0, o);
    }
}
