


#include "Develop/DieGildeAddOn/command/command_ids.h"
typedef struct {
	int v[4];
} quad16;
// SIZE 0x10

typedef struct {
	int v[3];
} tri12;
// SIZE 0xc

extern char str_cm_RequestCreateGeb_pos[];

int __cdecl cm_EnqueueClientPacket(char*);
int __cdecl sprintf(char*, char*, ...);

/* ADDRESS: GOLDDE 0x004b3e60 */
int __cdecl cm_RequestCreateGeb(int a, int b, float* v, tri12* w)
{
	char buf[0x19c];

	buf[0] = cmdt_CREATE_GEB;
	if (b == 0)
		return -1;
	*(int*) (buf + 0x10) = a;
	buf[0x18] = b;
	*(quad16*) (buf + 0x19) = *(quad16*) v;
	*(tri12*) (buf + 0x29) = *w;
	sprintf(buf + 0x9c, str_cm_RequestCreateGeb_pos, v[0], v[1], v[2]);
	return cm_EnqueueClientPacket(buf);
}
