#include "Develop/DieGildeAddOn/game/he_message_header.h"
int cm_RequestModifyHealth(unsigned int, int);
int cm_SendCopyEntityData(void *);

/* ADDRESS: GOLD 0x00496aa0 */
/* ADDRESS: GOLDTL 0x00496480 */
/* ADDRESS: GOLDDE 0x00484f20 */
int ai_RunBildungBeruf(int *a, unsigned char *b)
{
    char t[0xf8];

    cm_RequestModifyHealth(a[1], -(int)(*(unsigned int *)(b + 0x10)));
    ((HE_MESSAGE_HEADER*) t)->f_8.u32 = a[1];
    ((HE_MESSAGE_HEADER*) t)->f_c.u32 = a[1];
    t[0x36] = 1;
    t[0x04] = 0x60;
    t[0x5a] = b[4];
    cm_SendCopyEntityData(t);
    return 5;
}
