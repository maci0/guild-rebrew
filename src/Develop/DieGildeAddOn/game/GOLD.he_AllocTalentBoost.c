typedef struct HE_ACTION HE_ACTION;

typedef struct Time {
	unsigned char _raw[14];
} Time;

extern unsigned char g_770c00[];
extern float g_5eceb4;
extern float g_5ecedc;
extern float g_5eb780;
extern Time g_770ae0;
extern int g_6f2448;

void he_FreeAction(HE_ACTION* u);
HE_ACTION* he_StartHandlungSearch(int n, ...);
HE_ACTION* he_fn_Handlung(void);
void gm_AddTime(Time* clock, int arg2, int arg3, int arg4);
/* ADDRESS: GOLD 0x00549bc0 */
void he_AllocTalentBoost(HE_ACTION* obj)
{
	HE_ACTION* otherAction;
	unsigned int idx;
	unsigned char type;
	unsigned char shade;
	unsigned char tilt;
	int t;

	idx = *(unsigned short*) ((unsigned char*) obj + 8);
	type = *(unsigned char*) ((unsigned char*) obj + 0xae);
	shade = g_770c00[type + idx * 0x21c];
	if (g_5eceb4 <= (float) shade) {
		he_FreeAction(obj);
		return;
	}
	{
		otherAction = he_StartHandlungSearch(2, 2, idx, 0, 0x60);
		while (otherAction != 0) {
			if (otherAction != obj) {
				he_FreeAction(obj);
				return;
			}
			otherAction = he_fn_Handlung();
		}
		idx = *(unsigned short*) ((unsigned char*) obj + 8);
		type = *(unsigned char*) ((unsigned char*) obj + 0xae);
		shade = g_770c00[type + idx * 0x21c];
		t = ((float) shade * g_5ecedc + g_5eb780);
		tilt = t;
		tilt = (tilt + 2);
		tilt = (tilt * 2);
		*(unsigned char*) ((unsigned char*) obj + 0xac) = 0x15;
		*(int*) ((unsigned char*) obj + 0x70) = 0;
		*(unsigned char*) ((unsigned char*) obj + 0xad) = tilt;
		*(Time*) ((unsigned char*) obj + 0x52) = g_770ae0;
		if (g_6f2448 != 0) {
			gm_AddTime((Time*) ((unsigned char*) obj + 0x52), 0, 0, 1);
		}
		else {
			gm_AddTime((Time*) ((unsigned char*) obj + 0x52), 5, 0, 0);
		}
		*(Time*) ((unsigned char*) obj + 0x44) = g_770ae0;
	}
}
