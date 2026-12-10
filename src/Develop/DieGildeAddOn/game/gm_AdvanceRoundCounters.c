extern unsigned char g_91b580[], g_91b584[];
extern unsigned char g_91b5c4[], g_91b5c8[];
extern unsigned char g_91b608[], g_91b60c[];
extern unsigned char g_91b64c[], g_91b650[];
extern unsigned char g_91b690[], g_91b694[];
extern int g_91b5c0, g_91b604, g_91b648, g_91b68c, g_91b6d0;
extern int g_6f1b98;
extern unsigned char g_770d18[], g_7d6118[];
typedef struct {
    unsigned char padding[0x247];
    unsigned char level;
    unsigned char tail[5];
} EntityType;
extern EntityType *g_7e3f30;
typedef struct {
    unsigned char type;
    unsigned char before_counter[0x4c];
    unsigned char counter[4];
    unsigned char before_extra[0x18];
    unsigned char extra[4];
    unsigned char tail[0x3c];
} EntityInstance;
extern EntityInstance *g_889f74;

typedef void (__cdecl *MemcpyProc)(void *, const void *, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int gm_CalcEntityTaxSlots(unsigned short, int *, int);
void cm_StepCommandQueue(void);
void gm_ApplyFaithLaw(void);
unsigned char *gm_StartFilteredEntitySearch(int, ...);
unsigned char *gm_FindNextFilteredEntity(void);
/* ADDRESS: GOLDTL 0x004fd280 */
/* ADDRESS: GOLDDE 0x004e8db0 */
/* ADDRESS: GOLD 0x004fabe0 */
void gm_AdvanceRoundCounters(int flag)
{
    unsigned char *p;
    unsigned char *ent;
    int out[14];
    int vals[8];
    int i;
    int n;
    int count;
    unsigned int type;
    EntityType *prototype;

    ((MemcpyProc)memcpy)(g_91b580, g_91b584, 0x40);
    ((MemcpyProc)memcpy)(g_91b5c4, g_91b5c8, 0x40);
    ((MemcpyProc)memcpy)(g_91b608, g_91b60c, 0x40);
    ((MemcpyProc)memcpy)(g_91b64c, g_91b650, 0x40);
    ((MemcpyProc)memcpy)(g_91b690, g_91b694, 0x40);
    g_91b5c0 = 0;
    g_91b604 = 0;
    g_91b648 = 0;
    g_91b68c = 0;
    g_91b6d0 = 0;
    g_6f1b98 = 0;
    i = 0;
    p = g_770d18;
    do {
        gm_CalcEntityTaxSlots(i, out, flag);
        count = g_6f1b98;
        *(int *)(p + 4) = 0;
        *(int *)p = 0;
        if (count > 0x40) {
            cm_StepCommandQueue();
            g_6f1b98 = 0;
        }
        p += 0x21c;
        i++;
    } while ((int)p < (int)g_7d6118);

    if (flag & 1)
        gm_ApplyFaithLaw();
    if (flag & 1) {
        ent = gm_StartFilteredEntitySearch(1, 5, 7);
        if (ent != 0) {
            n = 0;
            do {
                if (n >= 8)
                    break;
                if (*(unsigned short *)(ent + 0x27) != 0xffff) {
                    type = ent[0];
                    prototype = &g_7e3f30[type];
                    ((unsigned char **)out)[n] = ent;
                    vals[n] = prototype->level;
                    n++;
                }
                ent = gm_FindNextFilteredEntity();
            } while (ent != 0);
        }
    }

    i = 0;
    do {
        *(int *)g_889f74[i].counter = 0;
        if (g_889f74[i].type >= 0xb && g_889f74[i].type <= 0xd)
            *(int *)g_889f74[i].extra = 0;
        i++;
    } while (i < 0x100);
}
