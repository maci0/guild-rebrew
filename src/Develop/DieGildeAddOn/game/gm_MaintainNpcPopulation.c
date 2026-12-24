extern unsigned char g_7f4ca0[];
extern unsigned char g_85a0a0[];
extern unsigned char g_85a0a2[];
extern unsigned char g_773d75;
extern int cm_PacketDeltaBase;

int gm_RandomMod(unsigned short);
int gm_IsEntityOrphaned(unsigned char*);
float gm_ApplyEntityHealthDelta(unsigned short, int);
int gm_LookupEntityRecordById(int);
int gm_CheckEntityAgeLimit(int);
void cm_BeginPacketFieldDelta(char*, int);
int cm_AppendCommandSyncField(unsigned char, unsigned char, short, char*);
void cm_SendSetAttribute(void);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
int cm_RequestAllocSpieler(char, int, int, short, int, char, char, char);
int cm_GetCommandStatus(int);
void cm_StepCommandQueue(void);
int cm_GetCommandResult(int);
int gm_GetRangeStatId(int, int);
int gm_IsNpcEntityState(char*);
/* ADDRESS: GOLDTL 0x004ff8f0 */
/* ADDRESS: GOLDDETL 0x004eb300 */
/* ADDRESS: GOLDDE 0x004fd120 */
void gm_MaintainNpcPopulation(void)
{
	unsigned char* s;
	int p;
	int q;
	unsigned char* e;
	unsigned char fifteen;
	int active;
	int count;
	int top;
	int passes;
	int handle;
	int val;
	int pair[2];
	int i;

	count = 0;
	top = 0;
	active = 0;
	s = g_7f4ca0;
	do {
		if (*(unsigned short*) s != 0xffff && s[8]) {
			active++;
		}
		s += 0x21c;
	} while ((int) s < (int) g_85a0a0);
	s = g_7f4ca0 + 2;
	do {
		e = s - 2;
		if (*(unsigned short*) e == 0xffff || !e[8] || e[2] != 3) {
			goto cont2;
		}
		if (*(unsigned short*) (e + 10) < ((gm_RandomMod(4) & 0xffff) + 0x2c) && (float) active < 0x300 * 0.85f) {
			goto cont2;
		}
		if (!e[0x166] && !e[0x168] && !e[0x169] && gm_IsEntityOrphaned(e)) {
			val = (-(*(float*) (e + 0x1c) + 1.0f));
			gm_ApplyEntityHealthDelta(*(unsigned short*) e, val);
			active--;
		}
	cont2:
		s += 0x21c;
	} while ((int) s < (int) g_85a0a2);
	fifteen = 0x0f;
	s = g_7f4ca0 + 2;
	do {
		e = s - 2;
		if (*(unsigned short*) e == 0xffff || e[8] <= 1) {
			goto cont3;
		}
		if ((float) active > 0x300 * 0.85f) {
			if (e[2] == 8) {
				p = gm_LookupEntityRecordById(*(int*) (e + 0x60));
				q = gm_LookupEntityRecordById(*(int*) (e + 0x64));
				if ((!p || *(unsigned char*) ((char*) p + 2) == fifteen) &&
					(!q || *(unsigned char*) ((char*) q + 2) == fifteen)) {
					if (gm_IsEntityOrphaned(e)) {
						val = (-(*(float*) (e + 0x1c) + 1.0f));
						gm_ApplyEntityHealthDelta(*(unsigned short*) e, val);
						active--;
					}
					goto cont3;
				}
			}
		}
		if (e[2] == 8 && !((int (*)(short)) gm_CheckEntityAgeLimit)(*(short*) e)) {
			p = gm_LookupEntityRecordById(*(int*) (e + 0x60));
			q = gm_LookupEntityRecordById(*(int*) (e + 0x64));
			if ((p && *(unsigned char*) ((char*) p + 2) != fifteen) ||
				(q && *(unsigned char*) ((char*) q + 2) != fifteen)) {
				goto cont3;
			}
			pair[1] = 3;
			pair[0] = 2;
			cm_BeginPacketFieldDelta((char*) e, *(int*) (e + 4));
			p = (int) (s - 2);
			cm_AppendCommandSyncField(1, 1, p - cm_PacketDeltaBase + 2, (char*) &pair[1]);
			if (e[0xd] < 2) {
				cm_AppendCommandSyncField(1, 1, p - cm_PacketDeltaBase + 0xd, (char*) &pair[0]);
			}
			cm_SendSetAttribute();
			cm_RequestTransferCurrencyNoKill(
				*(int*) (e + 4),
				-1,
				g_773d75,
				((gm_RandomMod(0x800) & 0xffff) + 0x800) * pair[0] * 0x20
			);
			count++;
			goto cont3;
		}
		if (gm_IsNpcEntityState((char*) e)) {
			count++;
			if (*(int*) (e + 0x1f0)) {
				top++;
			}
		}
	cont3:
		s += 0x21c;
	} while ((int) s < (int) g_85a0a2);
	if (top < 6 && !(unsigned short) gm_RandomMod(4)) {
		handle = cm_RequestAllocSpieler(0x10, -1, -1, gm_RandomMod(4) + 0x10, -1, 0, 0, 0);
		while (handle != -1 && !cm_GetCommandStatus(handle)) {
			cm_StepCommandQueue();
		}
		if (cm_GetCommandStatus(handle) == 1) {
			count++;
			handle = cm_GetCommandResult(handle);
			val = ((gm_RandomMod(0x2000) & 0xffff) + 10000) * 0x40;
			cm_RequestTransferCurrencyNoKill(*(int*) (handle + 4), -1, g_773d75, val);
		}
	}
	if (!((float) active > 0x300 * 0.85f)) {
		if (count < 30) {
			val = (0x28 - count) / 2;
		}
		else if (count < 0x28) {
			val = (gm_RandomMod(2) & 0xffff) + 1;
		}
		else {
			val = 0;
		}
		for (i = 0; i < val; i++) {
			handle = cm_RequestAllocSpieler(
				3,
				-1,
				-1,
				0x14,
				-1,
				gm_GetRangeStatId((gm_RandomMod(0xc) & 0xffff) + 1, (gm_RandomMod(2) & 0xffff) + 1),
				0,
				2
			);
			while (handle != -1 && !cm_GetCommandStatus(handle)) {
				cm_StepCommandQueue();
			}
			if (cm_GetCommandStatus(handle) == 1) {
				pair[1] = (gm_RandomMod(0xc) & 0xffff) + 10;
				handle = cm_GetCommandResult(handle);
				passes = gm_RandomMod(0x400);
				cm_RequestTransferCurrencyNoKill(
					*(int*) (handle + 4),
					-1,
					g_773d75,
					((passes & 0xffff) + 0x400) * 0x40
				);
				cm_BeginPacketFieldDelta((char*) handle, *(int*) (handle + 4));
				cm_AppendCommandSyncField(1, 1, handle - cm_PacketDeltaBase + 0x167, (char*) &pair[1]);
				cm_SendSetAttribute();
			}
		}
	}
}
