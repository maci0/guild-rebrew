#include <stdio.h>
extern unsigned char g_slot_table[];

extern char str_he_AllocNone_Invalid_HE_Type[];
#ifndef REBREW_GOLD
extern char gm_EntityNameField[];
#endif

/* ADDRESS: GOLDDETL 0x0052ba60 */
/* ADDRESS: GOLDDE 0x0053d430 */
void he_AllocNone(void* a1)
{
	char buf[0x100];
	unsigned int idx;

	idx = *(unsigned short*) ((char*) a1 + 8);
#ifdef REBREW_GOLD
	sprintf(buf, str_he_AllocNone_Invalid_HE_Type, *(unsigned char*) a1, (char*) (g_slot_table + 0x30) + idx * 0x21c);
#else
	sprintf(buf, str_he_AllocNone_Invalid_HE_Type, *(unsigned char*) a1, gm_EntityNameField + idx * 0x21c);
#endif
}
