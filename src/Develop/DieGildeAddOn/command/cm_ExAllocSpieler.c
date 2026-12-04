#include "Develop/DieGildeAddOn/command/cm_alloc_spieler_cmd.h"
extern int nt_ClientSocket;
extern int gm_NextEntityId;
extern int cm_LastEntityId;
extern char gm_EntitySlotTable[];

int __cdecl rand(void);
void __cdecl srv_SeedRandom(int a0);
int __cdecl cm_ResolveSpecialEntityId(void* a0, int a1);
int __cdecl gm_StartFilteredEntitySearch(int a0, int a1, int a2);
int __cdecl gm_AllocClientSpieler(int a0, int a1, int a2, unsigned short a3,
                        int a4, int a5, int a6, int a7);

/* ADDRESS: GOLDTL 0x004c7790 */
/* ADDRESS: GOLDDE 0x004b4f70 */
int __cdecl cm_ExAllocSpieler(CM_ALLOC_SPIELER_CMD* packet, char* reply)
{
	int v;
	int r;
	int arg;

	if (nt_ClientSocket != -1) {
		gm_NextEntityId = packet->f_10;
	} else {
		packet->f_26 = rand();
	}
	srv_SeedRandom(packet->f_26);
	v = packet->f_1f;
	if (v == -1) {
		arg = 0;
	} else {
		v = cm_ResolveSpecialEntityId(packet, v);
		packet->f_1f = v;
		arg = gm_StartFilteredEntitySearch(1, 1, v);
		if (arg == 0)
			return 1;
	}
	r = (int) (unsigned short) gm_AllocClientSpieler(
		packet->f_14,
		packet->f_15,
		packet->f_19,
		packet->f_1d,
		arg,
		packet->f_23,
		packet->f_24,
		packet->f_25);
	if (r == 0xffff)
		return 1;
	r = r * 540;
	cm_LastEntityId = *(int*) (gm_EntitySlotTable + r + 4);
	if (reply != 0) {
		reply[0] = 1;
		reply[1] = 1;
		*(char**) (reply + 6) = gm_EntitySlotTable + r;
	}
	return 0;
}
