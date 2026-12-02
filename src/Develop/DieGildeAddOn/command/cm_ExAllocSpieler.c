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
int __cdecl cm_ExAllocSpieler(void* packet, char* reply)
{
	int v;
	int r;
	int arg;

	if (nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) ((char*) packet + 0x10);
	} else {
		*(int*) ((char*) packet + 0x26) = rand();
	}
	srv_SeedRandom(*(int*) ((char*) packet + 0x26));
	v = *(int*) ((char*) packet + 0x1f);
	if (v == -1) {
		arg = 0;
	} else {
		v = cm_ResolveSpecialEntityId(packet, v);
		*(int*) ((char*) packet + 0x1f) = v;
		arg = gm_StartFilteredEntitySearch(1, 1, v);
		if (arg == 0)
			return 1;
	}
	r = (int) (unsigned short) gm_AllocClientSpieler(
		*(unsigned char*) ((char*) packet + 0x14),
		*(int*) ((char*) packet + 0x15),
		*(int*) ((char*) packet + 0x19),
		*(unsigned short*) ((char*) packet + 0x1d),
		arg,
		*(unsigned char*) ((char*) packet + 0x23),
		*(unsigned char*) ((char*) packet + 0x24),
		*(unsigned char*) ((char*) packet + 0x25));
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
