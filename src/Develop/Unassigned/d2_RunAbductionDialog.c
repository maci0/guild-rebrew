typedef struct EntityIdRecord {
    int id;
    char rest[0x218];
} EntityIdRecord;

extern char gm_EntityIdField[];
extern unsigned short gm_LocalPlayerSlot;
extern unsigned int g_6f231c;
extern int sv_ClickedObjekt, d3_CurrentContextIndex, g_144089c, g_14408cc, g_144a17c;
extern char str_dummy_EINGANG_ZELLE[], g_62c1c4[], g_62c1b0[], g_62c19c[];

extern char *gm_LookupEntityRecordById(int);
extern int ch_CreateCharacterAtUniverse(char *, int, int, int, int, char *);
extern void cm_RequestChrMoveToUniverse(int, int, int, char *);
extern void d2_ClearInteractionSlots(void);
extern int main_RunFrameLoop(void (*)(char *, char *), int);
extern int RegisterStatusText(char *, int, int);
extern void d2_StartEntfuehrungDialog(char *);
extern void d2_RunLoesegeldDialog(char *);
extern void d2_AttemptThiefRescue(char *);
extern void ch_DestroyCharacter(int);

/* ADDRESS: GOLD 0x005a5d10 */
void d2_RunAbductionDialog(char *record, char *universe)
{
    char *entity;
    int abduct, ransom, rescue, created;
    int id;
    unsigned char kind;
    char *character;
    int destination;
    int clicked;

    abduct = 0;
    ransom = 0;
    rescue = 0;
    entity = 0;
    created = 0;
    id = *(int *)(record + 0x65);
    if (id != -1 && (entity = gm_LookupEntityRecordById(id)) != 0) {
        if (*(char **)(entity + 0x184) == 0 &&
            (kind = entity[2]) != 6 && kind != 7) {
            created = ch_CreateCharacterAtUniverse(entity, d3_CurrentContextIndex, 0, 0, 0, str_dummy_EINGANG_ZELLE);
        }
        character = *(char **)(entity + 0x184);
        if (character != 0) {
            destination = *(int *)(universe + 2);
            if (*(int *)(character + 0x30) != destination) {
                cm_RequestChrMoveToUniverse(*(int *)(entity + 4),
                    *(int *)(record + 1), destination, str_dummy_EINGANG_ZELLE);
            }
        }
    }

    d2_ClearInteractionSlots();
    while (main_RunFrameLoop(d2_RunAbductionDialog, 0x67fff)) {
        if (g_6f231c & 0x200) {
            abduct = RegisterStatusText(g_62c1c4, g_144089c, 0x16);
            ransom = RegisterStatusText(g_62c1b0, g_14408cc, 0x16);
        }
        if (entity && ((EntityIdRecord *)gm_EntityIdField)[gm_LocalPlayerSlot].id == *(int *)(entity + 4) &&
            (unsigned char)entity[0x1b1] > 0) {
            rescue = RegisterStatusText(g_62c19c, g_144a17c, 0x16);
        }
        clicked = sv_ClickedObjekt;
        if (clicked != 0) {
            if (clicked == abduct) {
                d2_StartEntfuehrungDialog(record);
            } else if (clicked == ransom) {
                d2_RunLoesegeldDialog(record);
            } else if (clicked == rescue) {
                d2_AttemptThiefRescue(record);
            }
        }
    }

    if (created != 0 && entity != 0) {
        ch_DestroyCharacter(created);
        *(char **)(entity + 0x184) = 0;
    }
}
