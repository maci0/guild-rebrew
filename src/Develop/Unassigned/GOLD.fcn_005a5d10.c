typedef struct EntityIdRecord {
    int id;
    char rest[0x218];
} EntityIdRecord;

extern char gm_EntityIdField[];
extern unsigned short g_6f25b8;
extern unsigned int g_6f231c;
extern int g_6f22e4, g_633444, g_144089c, g_14408cc, g_144a17c;
extern char g_627958[], g_62c1c4[], g_62c1b0[], g_62c19c[];

extern char *__cdecl gm_LookupEntityRecordById(int);
extern int __cdecl fcn_004fbb80(char *, int, int, int, int, char *);
extern void __cdecl cm_RequestChrMoveToUniverse(int, int, int, char *);
extern void __cdecl d2_ClearInteractionSlots(void);
extern int __cdecl main_RunFrameLoop(void (__cdecl *)(char *, char *), int);
extern int __cdecl RegisterStatusText(char *, int, int);
extern void __cdecl d2_StartEntfuehrungDialog(char *);
extern void __cdecl d2_RunLoesegeldDialog(char *);
extern void __cdecl d2_AttemptThiefRescue(char *);
extern void __cdecl ch_DestroyCharacter(int);

/* ADDRESS: GOLD 0x005a5d10 */
void __cdecl d2_RunAbductionDialog(char *record, char *universe)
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
            created = fcn_004fbb80(entity, g_633444, 0, 0, 0, g_627958);
        }
        character = *(char **)(entity + 0x184);
        if (character != 0) {
            destination = *(int *)(universe + 2);
            if (*(int *)(character + 0x30) != destination) {
                cm_RequestChrMoveToUniverse(*(int *)(entity + 4),
                    *(int *)(record + 1), destination, g_627958);
            }
        }
    }

    d2_ClearInteractionSlots();
    while (main_RunFrameLoop(d2_RunAbductionDialog, 0x67fff)) {
        if (g_6f231c & 0x200) {
            abduct = RegisterStatusText(g_62c1c4, g_144089c, 0x16);
            ransom = RegisterStatusText(g_62c1b0, g_14408cc, 0x16);
        }
        if (entity && ((EntityIdRecord *)gm_EntityIdField)[g_6f25b8].id == *(int *)(entity + 4) &&
            (unsigned char)entity[0x1b1] > 0) {
            rescue = RegisterStatusText(g_62c19c, g_144a17c, 0x16);
        }
        clicked = g_6f22e4;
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
