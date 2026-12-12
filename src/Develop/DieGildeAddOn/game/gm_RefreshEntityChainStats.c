extern int g_6f1b98;
extern unsigned char g_770b80[];
extern int g_a68d2c;

int gm_FindRichestEntity(short *out, int *value);
void cm_StepCommandQueue(void);
int gm_CalcPersonWealth(unsigned short raw_idx);
void cm_BeginPacketFieldDelta(char *src, int id);
int cm_AppendPacketFieldDelta(unsigned char size, unsigned char count, unsigned short off, char *src);
void cm_RequestChangeAttribute(void);
void cm_RequestChangeFloat(int entity_id, int offset, float delta);
void cm_BeginSecondaryPacketDelta(int *p);
int cm_AppendDesireDelta(unsigned char kind, int value);
void cm_SendChangeDesire(void);
/* ADDRESS: GOLD 0x004faa00 */
/* ADDRESS: GOLDTL 0x004fd0a0 */
/* ADDRESS: GOLDDE 0x004e8bd0 */
void gm_RefreshEntityChainStats(void)
{
	short flag;
	int n;
	int total;
	int count;
	int v;
	int r;
	int i;
	float dmem[2];
	float inv;
	float x;
	char *e;
	int *p;

	gm_FindRichestEntity(&flag, &n);
	g_6f1b98 = 0;
	for (e = (char *)g_770b80; (int)e < (int)(g_770b80 + 0x65400); e += 0x21c) {
		if (g_6f1b98 > 0x40) {
			cm_StepCommandQueue();
			g_6f1b98 = 0;
		}
		if (*(unsigned short *)e == 0xffff) {
			continue;
		}
		if (*(unsigned char *)(e + 2) >= 0xa) {
			continue;
		}
		if (*(unsigned char *)(e + 8) <= 0) {
			continue;
		}
		total = 0;
		count = 0;
		r = gm_CalcPersonWealth(*(unsigned short *)e);
		cm_BeginPacketFieldDelta(e, *(int *)(e + 4));
		p = (int *)(e + 0x1d8);
		for (i = 0; i < 3; i++, p++) {
			v = *p;
			total += v;
			count += (v != 0);
			cm_AppendPacketFieldDelta(4, 1, i * 4 + 0x1d4 - g_a68d2c + (int)e, (char *)&v);
		}
		count = (r + total) / (count + 1);
		cm_AppendPacketFieldDelta(4, 1, (int)e - g_a68d2c + 0x1e0, (char *)&r);
		x = (float)count / (float)r;
		*(double *)dmem = x < 1.0 ? x : 1.0;
		inv = 1.0f - (float)r / (float)n;
		cm_RequestChangeAttribute();
		x = *(double *)dmem;
		x += inv;
		x *= 0.5;
		g_6f1b98++;
		cm_RequestChangeFloat(*(int *)(e + 4), 0x1e4, -(*(float *)(e + 0x1e4) - x));
		inv = -(*(float *)(e + 0xb4) - 0.95 * *(float *)(e + 0xb4));
		cm_BeginSecondaryPacketDelta((int *)e);
		cm_AppendDesireDelta(3, *(int *)&inv);
		cm_SendChangeDesire();
		g_6f1b98++;
	}
	g_6f1b98 = 0;
}
