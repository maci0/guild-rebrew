typedef struct {
	unsigned short id;
	char pad2[0xe];
	int f10;
	int f14;
	int f18;
	int f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
	int f30;
	int f34;
	float f38;
	char pad3c[0x44];
} MARKT_SLOT;
/* SIZE 0x80 */

#include "Develop/DieGildeAddOn/command/command_internal.h"

/* ADDRESS: GOLDDE 0x004b9a90 */
int cm_ExMarktSlotDelta(char* x, char* out)
{
	MARKT_SLOT* s;

	s = (MARKT_SLOT*) gm_FindSlotById(*(unsigned char*) (x + 0x10), *(unsigned short*) (x + 0x11));
	if (s == 0)
		return 1;
	s->f10 += *(int*) (x + 0x13);
	s->f14 += *(int*) (x + 0x17);
	s->f18 += *(int*) (x + 0x1b);
	s->f20 += *(float*) (x + 0x1f);
	s->f24 += *(float*) (x + 0x23);
	s->f2c += *(float*) (x + 0x27);
	s->f38 += *(float*) (x + 0x2b);
	if (out != 0) {
		out[0] = 1;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}
