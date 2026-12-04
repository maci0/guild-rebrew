#include "Develop/DieGildeAddOn/game/game_data.h"
int __cdecl sprintf(char *, const char *, int);
int __cdecl ch_FindCharacterByName(char *);
int __cdecl ch_QueuePlayAnimation(int, char *, int);

/* ADDRESS: GOLDTL 0x004cb5d0 */
/* ADDRESS: GOLDDE 0x004b8db0 */
int __cdecl cm_ExPlayCharacterAnimation(void *s, char *out)
{
    char buf[0x80];
    int r;

    sprintf(buf, (int) &str_sp_fmt_i, *(int *)((char *)s + 0x10));
    r = ch_FindCharacterByName(buf);
    if (r == 0) return 2;
    ch_QueuePlayAnimation(r, (char *)s + 0x14, ((unsigned char *)s)[0x44]);
    if (out != 0) {
        out[0] = 2;
        out[1] = 0;
        *(int *)(out + 6) = 0;
    }
    return 0;
}
