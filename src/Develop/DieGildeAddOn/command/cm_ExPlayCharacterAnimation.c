#include "Develop/DieGildeAddOn/game/game_data.h"
int sprintf(char *, const char *, int);
int ch_FindCharacterByName(char *);
int ch_QueuePlayAnimation(int, char *, int);

/* ADDRESS: GOLD 0x004caa20 */
/* ADDRESS: GOLDTL 0x004cb5d0 */
/* ADDRESS: GOLDDE 0x004b8db0 */
int cm_ExPlayCharacterAnimation(void *s, char *out)
{
    char buf[0x80];
    int r;

    sprintf(buf, str_sp_fmt_i, *(int *)((char *)s + 0x10));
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
