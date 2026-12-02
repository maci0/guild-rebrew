#if !defined(REBREW_GOLD)
extern char g_699364[];
#endif
typedef struct {
	short v[7];
} stamp14;

extern int nt_ClientSocket;
extern int gm_NextEntityId;
extern char cm_LastObjectId[];

char* __cdecl gm_SearchTable67(int);
char* __cdecl gm_QueryEntities(int, int, int, int);
char* __cdecl gm_NextEntityQueryMatch(void);
char* __cdecl gm_AllocObjekt(int, int, int);

#if !defined(REBREW_GOLD)
int __cdecl gv_BuryInGrave(char*);
int __cdecl gv_RentGravePlot(char*);
int __cdecl gv_ExtendProductionTime(char*);
int __cdecl gv_SetGraveHolder(char*);
int __cdecl gv_ActivateSection(char*);
int __cdecl gv_UpdateGraveCondition(char*);
int __cdecl gv_ValidateEntityAction(char*);
int __cdecl rand(void);
#endif

/* ADDRESS: GOLD 0x004ccce0 */
/* ADDRESS: GOLDTL 0x004cd860 */
/* ADDRESS: GOLDDE 0x004bb040 */
int __cdecl cm_ExUpdateWarEvent(char* input, char* response)
{
	char* e1;
	char* e2;
	char* q;

	if (nt_ClientSocket != -1)
		gm_NextEntityId = *(int*) (input + 0x10);
	if (response != 0) {
		response[0] = 2;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	e1 = gm_SearchTable67(*(int*) (input + 0x26));
	if (e1 == 0)
		return 1;
	e2 = gm_SearchTable67(*(int*) (input + 0x14));
	if (e2 == 0)
		return 1;
	for (q = gm_QueryEntities(*(int*) (e2 + 0x5d), 1, 0, 0xca); q != 0; q = gm_NextEntityQueryMatch()) {
		if (*(int*) (q + 0x2a) == *(int*) (e1 + 1))
			goto found;
	}
	q = gm_AllocObjekt(*(int*) (e2 + 1), 0xca, 1);
	if (q == 0)
		return 1;
	(*(int*)cm_LastObjectId) = *(int*) (q + 2);
found:
	*(stamp14*) (q + 0x1c) = *(stamp14*) (input + 0x18);
	*(int*) (q + 0x2a) = *(int*) (input + 0x26);
	*(int*) (q + 0x32) = *(int*) (input + 0x2e);
	q[0x36] = input[0x32];
	*(unsigned char*) (q + 0x37) += input[0x33];
	*(unsigned char*) (q + 0x37) = *(unsigned char*) (q + 0x37) > 100 ? 100 : *(unsigned char*) (q + 0x37);
	if (response != 0)
		response[0] = 1;
	return 0;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004cd990 */
/* ADDRESS: GOLDDE 0x004bb170 */
int __cdecl cm_DispatchGraveyardCommand(char* input, char* response)
{
	int r;
	char* p;

	if (response != 0) {
		response[0] = 2;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	if (*(int*) &nt_ClientSocket != -1) {
		*(int*) &g_699364 = *(int*) (input + 0x27);
	} else {
		*(int*) (input + 0x2b) = rand();
	}
	p = input + 0x10;
	switch (*(int*) p) {
	case 0:
		r = gv_BuryInGrave(p);
		break;
	case 1:
		r = gv_RentGravePlot(p);
		break;
	case 2:
		r = gv_ExtendProductionTime(p);
		break;
	case 3:
		r = gv_SetGraveHolder(p);
		break;
	case 4:
		r = gv_ActivateSection(p);
		break;
	case 5:
		r = gv_UpdateGraveCondition(p);
		break;
	case 6:
		r = gv_ValidateEntityAction(p);
		break;
	default:
		return -1;
	}
	if (response != 0 && r == 0)
		response[0] = 1;
	return r;
}
#endif
