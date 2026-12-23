static const float flt_252_0 = 252.0f;
#if defined(REBREW_GOLD)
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
/* ADDRESS: GOLDDE 0x00549970 */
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
#else
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_data.h"

void* he_StartHandlungSearch(int a1, int a2, int a3, int a4, int a5);
void* he_fn_Handlung(void);
void he_FreeAction(char* obj);
void gm_AddTime(void* clock, int arg2, int arg3, int arg4);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x537fd0: addresses read from its body (D18) */
#define TB_SHADE_TABLE ((int) gm_EntitySlotTable + 0x80)
#define TB_SHADE_LIMIT ((int) &flt_252_0)
#define TB_SHADE_SCALE ((int) &flt_inv_42)
#else
#define TB_SHADE_TABLE ((int) gm_EntitySlotTable + 0x80)
#define TB_SHADE_LIMIT ((int) &flt_252_0)
#define TB_SHADE_SCALE ((int) &flt_inv_42)
#endif

/* ADDRESS: GOLDTL 0x00551c20 */
/* ADDRESS: GOLDDETL 0x00537fd0 */
void he_AllocTalentBoost(char* obj)
{
	char* otherAction;
	unsigned int idx;
	unsigned char type;
	unsigned char shade;
	unsigned char tilt;
	int t;

	idx = ((HE_ACTION_RECORD*) obj)->house;
	type = ((HE_ACTION_RECORD*) obj)->f_ac.u8[2];
	shade = *(unsigned char*) (type + idx * 0x21c + TB_SHADE_TABLE);
	if (*(float*) TB_SHADE_LIMIT <= (float) shade) {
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
		idx = ((HE_ACTION_RECORD*) obj)->house;
		type = ((HE_ACTION_RECORD*) obj)->f_ac.u8[2];
		shade = *(unsigned char*) (type + idx * 0x21c + TB_SHADE_TABLE);
		t = ((float) shade * *(float*) TB_SHADE_SCALE + 1.0f);
		tilt = t;
		tilt = (tilt + 2);
		tilt = (tilt * 2);
		((HE_ACTION_RECORD*) obj)->f_ac.u8[0] = 0x15;
		((HE_ACTION_RECORD*) obj)->action_state = 0;
		((HE_ACTION_RECORD*) obj)->f_ac.u8[1] = tilt;
		*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
		if (gm_AllEntitiesControllable != 0) {
			gm_AddTime(obj + 0x52, 0, 0, 1);
		}
		else {
			gm_AddTime(obj + 0x52, 5, 0, 0);
		}
		*(pos14_7f4c00*) (obj + 0x44) = gm_GameTime;
	}
}
#endif
