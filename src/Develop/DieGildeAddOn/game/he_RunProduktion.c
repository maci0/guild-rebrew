#include <string.h>
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern unsigned char* lpGebaeudePROT;
#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
struct unit;
BUILDING_RECORD* gm_SearchTable67(int id);
int gm_GetMsgField(char* objekt, char* eintrag);
void io_FormatTextBuffer(char* text, int format, ...);
unsigned short* gm_QueryEntities(int container_id, int arg_count, ...);
char* gm_FindBuildingPrimarySlot(char* objekt);
char* gm_FindBuildingOwner(int objekt);
int gm_eval_SlotVoll(char* objekt, int ware, int menge);
void gm_AddTime(pos14_7f4c00* zeit, int a, int b, int c);
int gm_CompareGameTime(pos14_7f4c00* a, pos14_7f4c00* b);
typedef struct Time Time;
int gm_CalcElapsedWorkMinutes(Time* start, Time* end, char* building);
int gm_GetBuildingTechEffect(unsigned char* objekt, int art, int modus);
void cm_RequestCopyEntityData(int besitzer, int objekt, int menge, int modus);
char* gm_LookupEntityRecordById(int id);
float gm_GetEntityHealthRatio(char* objekt);
float ahm_CalcRecipeProductivityBonus(char* objekt, int ware);
int gm_HasActiveSpecialObject(char* objekt, int id);
int gm_HasActiveSpecialObjectOnEntity(char* objekt, int id);
int he_HasZigeunerAction0x9f(char* objekt);
void gm_CountBuildingWorkers(char* objekt);
float gm_CalcAvgEntityFavor(int besitzer, int anzahl, int* ids);
struct unit* he_StartHandlungSearch(int anzahl, ...);
void he_FreeAction(struct unit* objekt);
int cm_SendSellObjekt(int a, int b, int ware, int menge, char besitzer, int modus);
int cm_SendProdObjekt(int objekt, int ware, int menge);
int he_MessageBoxQuickjump(int id, int arg, char* text, unsigned char flags,
    int typ, int x, int y, char* name, char* bild);
#include "Develop/DieGildeAddOn/game/he_action.h"

/* Field offsets and names below are inferred from the complete native body.
 * The original event type and its complete allocation remain unresolved. */
/* ADDRESS: GOLDDE 0x00557820 */
void he_RunProduktion(char* e)
{
    BUILDING_RECORD* gebaeude;
    int anzahl;
    OBJECT_INSTANCE* lager;
    char* haus;
    char* haushalt;
    char* arbeiter;
    unsigned char* typ;
    unsigned short* eintrag;
    char* rezept;
    struct unit* nachricht;
    pos14_7f4c00* letzte_zeit;
    pos14_7f4c00* naechste_zeit;
    char bild[260];
    char text[1024];
    char debug[512];
    float leistung;
    float arbeitsleistung;
    float summe;
    int i;
    int* arbeiter_id;
    int differenz;
    int produziert;
    int nachricht_typ;

    bild[0] = 0;
    if (((HE_ACTION_RECORD*) e)->house == 0xffff) {
        gebaeude = gm_SearchTable67(((HE_ACTION_RECORD*) e)->f_bc);
        if (gebaeude != 0) {
            io_FormatTextBuffer(debug, (int) "he_RunProduktion(): geb:%G", gebaeude);
        }
    } else {
    switch (((HE_ACTION_RECORD*) e)->f_70) {
    case 1:
        if (((HE_ACTION_RECORD*) e)->f_14 <= 0 && ((HE_ACTION_RECORD*) e)->f_18 <= 0) {
            ((HE_ACTION_RECORD*) e)->f_70 = ((HE_ACTION_RECORD*) e)->f_70 + 1;
            return;
        }
        if (((HE_ACTION_RECORD*) e)->f_c4.s32 != -1) {
            if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) e)->f_c4.s32)) {
                return;
            }
            gm_ResolveEntityById((void**) &gebaeude, 0, 0, ((HE_ACTION_RECORD*) e)->f_bc);
            if (gebaeude == 0) {
                ((HE_ACTION_RECORD*) e)->f_70 = -1;
                return;
            }
            typ = (unsigned char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[gebaeude->type.u8];
            if (cm_GetCommandStatus(((HE_ACTION_RECORD*) e)->f_c4.s32) == 2) {
                haushalt = 0;
                bild[0] = 0;
                haus = gm_FindBuildingOwner((int) gebaeude);
                for (arbeiter = gm_EntitySlotTable; (int) arbeiter < (int) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[768]); arbeiter += sizeof(ENTITY_RECORD)) {
                    if (*(char**) (arbeiter + 0x17c) == e) {
                        haushalt = arbeiter;
                    }
                }
                if (haushalt == 0 || (haus != 0 && (haus[0x1b4] & 1)) || ((HE_ACTION_RECORD*) e)->f_c8.s32) {
                    goto warten;
                }
                gm_ResolveEntityById(0, (void**) &lager, 0, ((HE_ACTION_RECORD*) e)->f_c0);
                haushalt = gm_FindBuildingPrimarySlot((char *) gebaeude);
                if (gm_QueryEntities(lager->children, 1, 0, ((HE_ACTION_RECORD*) e)->f_ac.u16) != 0 &&
                    !gm_eval_SlotVoll((char *) lager, ((HE_ACTION_RECORD*) e)->f_ac.u16, 1)) {
                    io_FormatTextBuffer(text, 0x1bb3, gebaeude, ((HE_ACTION_RECORD*) e)->f_ac.u16 * 2 + 0x9a8);
                    strcpy(bild, "_NACHRICHTEN_HS_04");
                } else if (!gm_eval_SlotVoll((char *) lager, ((HE_ACTION_RECORD*) e)->f_ac.u16, 1)) {
                    io_FormatTextBuffer(text, 0x1bb4, gebaeude, ((HE_ACTION_RECORD*) e)->f_ac.u16 * 2 + 0x9a8);
                    strcpy(bild, "_NACHRICHTEN_HS_05");
                } else {
                    if (cm_CommandStatusQueue[((HE_ACTION_RECORD*) e)->f_c4.s32].f1 != 8) {
                        goto warten;
                    }
                    io_FormatTextBuffer(text, 0x1bb2, gebaeude, ((HE_ACTION_RECORD*) e)->f_ac.u16 * 2 + 0x9a8);
                    if (*typ == 7) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_01");
                    else if (*typ == 8) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_03");
                    else if (*typ == 11) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_05");
                    else if (*typ == 12) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_07");
                    else if (*typ == 13) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_09");
                    else if (*typ == 14) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_11");
                    else if (*typ == 18) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_13");
                    else if (*typ == 20) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_15");
                    else if (*typ == 21) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_17");
                    else if (*typ == 22) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_19");
                    else if (*typ == 30) strcpy(bild, "_NACHRICHTEN_DOMIZIL_02");
                    else if (*typ == 32 || *typ == 31 || *typ == 29) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_20");
                }
                if (*(unsigned char*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gebaeude->slot_index.u16] + 2) == 6 ||
                    *(unsigned char*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gebaeude->slot_index.u16] + 2) == 7) {
                    nachricht_typ = 0x5f1;
                    haus = gm_FindBuildingOwner((int) gebaeude);
                    if (haus != 0 && (haus[0x1b4] & 1)) {
                        nachricht_typ = 0x60d;
                    }
                    if (bild[0]) {
                        he_MessageBoxQuickjump(*(int*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gebaeude->slot_index.u16] + 4),
                            ((HE_ACTION_RECORD*) e)->serial, text, 0, nachricht_typ,
                            gebaeude->entity_id.s32, *(int*) (haushalt + 2), 0, bild);
                    } else {
                        he_MessageBoxQuickjump(*(int*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gebaeude->slot_index.u16] + 4),
                            ((HE_ACTION_RECORD*) e)->serial, text, 0, nachricht_typ,
                            gebaeude->entity_id.s32, *(int*) (haushalt + 2), 0, 0);
                    }
                }
                if (gebaeude != 0 && gebaeude->f_95 != -1) {
                    cm_RequestUpdateBuildingSmoke(gebaeude->entity_id.s32);
                }
                ((HE_ACTION_RECORD*) e)->f_c8.s32 = 1;
warten:
                ((HE_ACTION_RECORD*) e)->f_c4.s32 = -1;
                gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 5, 0);
                return;
            }
        }
        gm_ResolveEntityById((void**) &gebaeude, 0, 0, ((HE_ACTION_RECORD*) e)->f_bc);
        if (gebaeude == 0) {
            ((HE_ACTION_RECORD*) e)->f_70 = -1;
            return;
        }
        if (gebaeude->f_95 == -1) {
            cm_RequestUpdateBuildingSmoke(gebaeude->entity_id.s32);
        }
        typ = (unsigned char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[gebaeude->type.u8];
        leistung = gm_GetBuildingTechEffect((unsigned char*) gebaeude, 1, 1) * 0.01 + 1.0;
        haus = gm_FindBuildingOwner((int) gebaeude);
        if (haus == 0) {
            haus = (char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gebaeude->slot_index.u16];
        }
        leistung = leistung + ((haus[2] == 6 || haus[2] == 7)
            ? (float) (((ENTITY_SLOT*) haus)->slot_name.u8[1] * (1.0 / 1008.0)) : 0.0f);
        if ((gebaeude->f_5a.c[0] & 0x20) && gm_HasActiveSpecialObjectOnEntity((char *) gebaeude, 0x178)) {
            leistung *= 0.5;
        }
        if (((HE_ACTION_RECORD*) e)->f_d0.u8[0] >= 60) {
            anzahl = 0;
            summe = 0.0f;
            arbeiter_id = (int*) (e + 0x8c);
            for (i = 8; i != 0; --i, ++arbeiter_id) {
                if (*arbeiter_id != -1) {
                    if (gebaeude->f_41 != 2) {
                        cm_RequestCopyEntityData(*(int*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gebaeude->slot_index.u16] + 4),
                            *arbeiter_id, 2 - gebaeude->f_41, 0);
                    }
                    arbeiter = gm_LookupEntityRecordById(*arbeiter_id);
                    if (arbeiter != 0) {
                        arbeitsleistung = gm_GetEntityHealthRatio(arbeiter);
                        if (arbeiter[0x165] == 27 || arbeiter[0x165] == 28) {
                            arbeitsleistung = (gm_GetEntitySkill(arbeiter, 1) + 0.5) * arbeitsleistung;
                            if (arbeiter[0x1b4] & 1) {
                                arbeitsleistung = 0.01f;
                            }
                        }
                        if (arbeiter[0x1cc] & 4) {
                            arbeitsleistung = ahm_CalcRecipeProductivityBonus(arbeiter, ((HE_ACTION_RECORD*) e)->f_ac.u16) * arbeitsleistung;
                        }
                        if (gm_HasActiveSpecialObject((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gebaeude->slot_index.u16], 0x2ba)) {
                            summe += arbeitsleistung * 1.25f;
                        } else {
                            summe += arbeitsleistung;
                        }
                    }
                    ++anzahl;
                }
            }
            if (anzahl != 0) {
                *(float*) (e + 0xd4) = summe / anzahl;
                if (he_HasZigeunerAction0x9f((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gebaeude->slot_index.u16])) {
                    *(float*) (e + 0xd4) *= 0.9f;
                }
            }
            gm_CountBuildingWorkers(e);
            ((HE_ACTION_RECORD*) e)->f_cc.f32 = (gm_CalcAvgEntityFavor(gebaeude->slot_index.u16, 8, (int*) (e + 0x8c)) - 0.5) * 0.25;
            e[0xd0] = 0;
        }
        letzte_zeit = (pos14_7f4c00*) (e + 0x60);
        differenz = ((int (*)(pos14_7f4c00*, pos14_7f4c00*, int)) gm_CalcElapsedWorkMinutes)(letzte_zeit, &gm_GameTime, 0);
        if (differenz > 0) {
            e[0xd0] += differenz;
        }
        if (gebaeude->f_5a.c[1] & 0x10) {
            leistung += 0.1f;
        }
        leistung = (leistung + ((HE_ACTION_RECORD*) e)->f_cc.f32 + (gebaeude->f_41 - 2) * 0.1) * *(float*) (e + 0xd4);
        if (!gm_ResolveEntityById(0, (void**) &lager, 0, ((HE_ACTION_RECORD*) e)->f_c0) ||
            (lager->type.s16 != 0x2a && lager->type.s16 != 0x116)) {
            break;
        }
        if (gm_QueryEntities(lager->children, 1, 0, ((HE_ACTION_RECORD*) e)->f_ac.u16) != 0 &&
            !gm_eval_SlotVoll((char *) lager, ((HE_ACTION_RECORD*) e)->f_ac.u16, 1)) {
            io_FormatTextBuffer(text, 0x1bb3, gebaeude, ((HE_ACTION_RECORD*) e)->f_ac.u16 * 2 + 0x9a8);
            strcpy(bild, "_NACHRICHTEN_HS_04");
        } else if (!gm_eval_SlotVoll((char *) lager, ((HE_ACTION_RECORD*) e)->f_ac.u16, 1)) {
            io_FormatTextBuffer(text, 0x1bb4, gebaeude, ((HE_ACTION_RECORD*) e)->f_ac.u16 * 2 + 0x9a8);
            strcpy(bild, "_NACHRICHTEN_HS_05");
        } else {
            rezept = (char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[((HE_ACTION_RECORD*) e)->f_ac.u16];
            for (i = 0; i < 4; ++i) {
                if (*(unsigned short*) (rezept + 0x2e + i * 2) != 0) {
                    eintrag = gm_QueryEntities(lager->children, 1, 0, *(unsigned short*) (rezept + 0x2e + i * 2));
                    if (eintrag == 0 || gm_GetMsgField((char *) lager, (char*) eintrag) < *(unsigned short*) (rezept + 0x26 + i * 2)) {
                        io_FormatTextBuffer(text, 0x1bb2, gebaeude, ((HE_ACTION_RECORD*) e)->f_ac.u16 * 2 + 0x9a8);
                        if (*typ == 7) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_01");
                        else if (*typ == 8) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_03");
                        else if (*typ == 11) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_05");
                        else if (*typ == 12) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_07");
                        else if (*typ == 13) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_09");
                        else if (*typ == 14) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_11");
                        else if (*typ == 18) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_13");
                        else if (*typ == 20) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_15");
                        else if (*typ == 21) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_17");
                        else if (*typ == 22) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_19");
                        else if (*typ == 32 || *typ == 31 || *typ == 29) strcpy(bild, "_NACHRICHTEN_ROHSTOFFMANGEL_HS_20");
                        goto mangel;
                    }
                }
            }
            if (((HE_ACTION_RECORD*) e)->f_c8.s32) {
                nachricht = he_StartHandlungSearch(2, 0, 0x11, 3, ((HE_ACTION_RECORD*) e)->serial);
                if (nachricht != 0) {
                    he_FreeAction(nachricht);
                }
                ((HE_ACTION_RECORD*) e)->f_c8.s32 = 0;
                if (((HE_ACTION_RECORD*) e)->f_88.ip != 0) {
                    d3_FreeEventGfxSlot(((HE_ACTION_RECORD*) e)->f_88.ip);
                    ((HE_ACTION_RECORD*) e)->f_88.ip = 0;
                }
                *letzte_zeit = *(pos14_7f4c00*) (e + 0x52);
            }
            naechste_zeit = (pos14_7f4c00*) (e + 0x52);
            if (gm_CompareGameTime(naechste_zeit, &gm_GameTime) >= 0) {
                return;
            }
            do {
                rezept = ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[((HE_ACTION_RECORD*) e)->f_ac.u16]);
                differenz = ((int (*)(pos14_7f4c00*, pos14_7f4c00*, int)) gm_CalcElapsedWorkMinutes)(letzte_zeit, naechste_zeit, 0);
                produziert = 0;
                ((HE_ACTION_RECORD*) e)->f_b4.f32 -= (float) differenz * (((HE_ACTION_RECORD*) e)->f_14 * 1.3f + ((HE_ACTION_RECORD*) e)->f_18) * leistung;
                if (((HE_ACTION_RECORD*) e)->f_b4.f32 <= 0.0f) {
                    do {
                        ++produziert;
                        ((HE_ACTION_RECORD*) e)->f_b4.f32 = (double) ((OBJECT_PROTOTYPE *)rezept)->value_022 + ((HE_ACTION_RECORD*) e)->f_b4.f32;
                        *(float*) (e + 0xb8) = ((HE_ACTION_RECORD*) e)->f_b4.f32;
                    } while (((HE_ACTION_RECORD*) e)->f_b4.f32 <= 0.0f);
                    if (produziert != 0) {
                        ((HE_ACTION_RECORD*) e)->f_c4.s32 = cm_SendProdObjekt(((HE_ACTION_RECORD*) e)->f_c0, ((HE_ACTION_RECORD*) e)->f_ac.u16, produziert);
                        goto lager_done;
                    }
                }
                if (((HE_ACTION_RECORD*) e)->f_c4.s32 == -1 &&
                    gm_QueryEntities(lager->children, 1, 0, ((HE_ACTION_RECORD*) e)->f_ac.u16) == 0) {
                    ((HE_ACTION_RECORD*) e)->f_c4.s32 = cm_SendSellObjekt(lager->entity_id.s32, -1, ((HE_ACTION_RECORD*) e)->f_ac.u16, 0, gm_ActiveTownIndex, 0);
                }
lager_done:
                *letzte_zeit = *naechste_zeit;
                gm_AddTime(naechste_zeit, 0, 1, 0);
            } while (gm_CompareGameTime(naechste_zeit, &gm_GameTime) < 0);
            return;
        }
mangel:
        haushalt = gm_FindBuildingPrimarySlot((char *) gebaeude);
        if (!((HE_ACTION_RECORD*) e)->f_c8.s32 &&
            (*(unsigned char*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gebaeude->slot_index.u16] + 2) == 6 ||
             *(unsigned char*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gebaeude->slot_index.u16] + 2) == 7)) {
            nachricht_typ = 0x5f1;
            haus = gm_FindBuildingOwner((int) gebaeude);
            if (haus != 0 && (haus[0x1b4] & 1)) {
                nachricht_typ = 0x60d;
            }
            if (haushalt != 0) {
                he_MessageBoxQuickjump(*(int*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gebaeude->slot_index.u16] + 4),
                    ((HE_ACTION_RECORD*) e)->serial, text, 0, nachricht_typ,
                    gebaeude->entity_id.s32, *(int*) (haushalt + 2), 0, bild);
            } else {
                he_MessageBoxQuickjump(*(int*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gebaeude->slot_index.u16] + 4),
                    ((HE_ACTION_RECORD*) e)->serial, text, 0, nachricht_typ,
                    gebaeude->entity_id.s32, -1, 0, bild);
            }
        }
        if (gebaeude != 0 && !((HE_ACTION_RECORD*) e)->f_c8.s32 && gebaeude->f_95 != -1) {
            cm_RequestUpdateBuildingSmoke(gebaeude->entity_id.s32);
        }
        ((HE_ACTION_RECORD*) e)->f_c8.s32 = 1;
        ((HE_ACTION_RECORD*) e)->f_c4.s32 = -1;
        gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 5, 0);
        *letzte_zeit = *(pos14_7f4c00*) (e + 0x52);
        return;
    case 0:
        ((HE_ACTION_RECORD*) e)->f_70 = ((HE_ACTION_RECORD*) e)->f_70 + 1;
        return;
    case 2:
        if (((HE_ACTION_RECORD*) e)->f_14 > 0 || ((HE_ACTION_RECORD*) e)->f_18 > 0) {
            ((HE_ACTION_RECORD*) e)->f_70 = 1;
            return;
        }
        gm_ResolveEntityById((void**) &gebaeude, 0, 0, ((HE_ACTION_RECORD*) e)->f_bc);
        if (gebaeude == 0) {
            ((HE_ACTION_RECORD*) e)->f_70 = -1;
            return;
        }
        for (arbeiter = gm_EntitySlotTable; (int) arbeiter < (int) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[768]); arbeiter += sizeof(ENTITY_RECORD)) {
            if (*(char**) (arbeiter + 0x17c) == e) {
                ((void (*)(char* objekt, int a, int besitzer, char* ereignis)) he_AssignActionSlot)((char *) gebaeude, 0, *(unsigned short*) arbeiter, 0);
            }
        }
        if (gebaeude != 0) {
            cm_RequestUpdateBuildingSmoke(gebaeude->entity_id.s32);
        }
        he_FreeAction((struct unit*) e);
        return;
    case -2:
    case -1:
        gm_ResolveEntityById((void**) &gebaeude, 0, 0, ((HE_ACTION_RECORD*) e)->f_bc);
        if (gebaeude != 0) {
            cm_RequestUpdateBuildingSmoke(gebaeude->entity_id.s32);
        }
        for (arbeiter = gm_EntitySlotTable; (int) arbeiter < (int) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[768]); arbeiter += sizeof(ENTITY_RECORD)) {
            if (*(char**) (arbeiter + 0x17c) == e) {
                ((void (*)(char* objekt, int a, int besitzer, char* ereignis)) he_AssignActionSlot)(0, 0, *(unsigned short*) arbeiter, 0);
            }
        }
        break;
    default:
        return;
    }
    }
    he_FreeAction((struct unit*) e);
}
