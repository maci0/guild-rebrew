typedef struct AI_LAW_ENTITY AI_LAW_ENTITY;
struct AI_LAW_ENTITY {
    unsigned char pad_000[0xac];
    float fac;
    unsigned char pad_0b0[0xb4];
    unsigned char f164;
};

typedef struct BUF_490c10 BUF_490c10;
struct BUF_490c10 {
    char pad_00[0x18];
    int idx;
    char pad_1c[0x8];
};

extern float g_662918;
extern float g_662a98;

int __cdecl gm_MapEntityStatRange(int stat_id);
int __cdecl fcn_0064d228(void);
int __cdecl gm_GetLawEntry(int idx, void* dst);
/* ADDRESS: GOLDDE 0x0047fac0 */
/* ADDRESS: GOLDTL 0x00490c10 */
int __cdecl ai_CheckLaw0x07(AI_LAW_ENTITY* entity, int unused, int* out)
{
    BUF_490c10 buf;
    int v;
    int t;

    gm_MapEntityStatRange((unsigned char) entity->f164);
    v = (int) ((entity->fac - g_662918) * g_662a98);
    t = v < 4 ? (int) ((entity->fac - g_662918) * g_662a98) : 4;
    if (t < 1)
        t = 1;
    gm_GetLawEntry(7, &buf);
    if (t != buf.idx) {
        *out = t;
        return 1;
    }
    return 0;
}
