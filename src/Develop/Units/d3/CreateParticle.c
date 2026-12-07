#include <string.h>

typedef union {
    unsigned int word;
    struct { unsigned char a, b, c, d; } bytes;
} Flags;

typedef union {
    unsigned int word;
    float value;
} Channel;

typedef struct {
    float x00, x04, x08;
    int pad0c;
    unsigned int x10, x14, x18;
    char pad1c[0x1c];
    unsigned int x38;
    Channel x3c;
    unsigned int x40;
    char pad44[0x0b];
    unsigned char x4f;
    char pad50[4];
} Particle;

typedef struct {
    char pad00[0x28];
    Particle *items;
} Emitter;

extern const char g_5f2900[];
extern const float g_5eb908, g_5eb8f8;
extern const double g_5eb7d0, g_5eb8d8, g_5eb8a8, g_5eb8f0;
extern const double g_5eb8e8, g_5eb8e0, g_5eb830;
extern Emitter * __cdecl fcn_00455820(int, const char *, Flags, float, int, void (__cdecl *)(void));
extern int __cdecl fcn_005de784(void);
extern void __cdecl d3_UpdateBloodParticles(void);

/* ADDRESS: GOLDTL 0x0040fb80 */
/* ADDRESS: GOLDDE 0x0040e980 */
/* ADDRESS: GOLD 0x0040ec70 */
Emitter * __cdecl CreateParticle(int *arg)
{
    Flags flags;
    Emitter *emitter;
    int i;
    double alpha;
    float height;

    memset(&flags, 0, sizeof(flags));
    flags.bytes.c |= 3;
    flags.bytes.a = 0x7f;
    emitter = fcn_00455820(100, g_5f2900, flags, 1.0f, *arg, d3_UpdateBloodParticles);
    for (i = 0; i < 100; ++i) {
        height = (float)i;
        emitter->items[i].x38 = 0;
        emitter->items[i].x3c.value = height * 0.16f;
        emitter->items[i].x40 = 0;
        emitter->items[i].x10 = emitter->items[i].x38;
        emitter->items[i].x14 = emitter->items[i].x3c.word;
        emitter->items[i].x18 = emitter->items[i].x40;
        emitter->items[i].x00 = fcn_005de784() * g_5eb8f8 * g_5eb7d0 - g_5eb8d8;
        emitter->items[i].x04 = g_5eb8d8 - (fcn_005de784() * g_5eb8f8 + g_5eb8a8) * g_5eb7d0;
        emitter->items[i].x08 = g_5eb8f0 - emitter->items[i].x04;
        alpha = emitter->items[i].x3c.value * g_5eb8e8 - g_5eb8e0;
        emitter->items[i].x4f = (unsigned char)(g_5eb830 > alpha ? g_5eb830 : alpha);
    }
    return emitter;
}
