#include "Develop/DieGildeAddOn/game/he_action_record.h"
#define MAXV(a, b) (((a) > (b)) ? (a) : (b))
#define MINV(a, b) (((a) < (b)) ? (a) : (b))

#pragma pack(push, 1)
typedef struct {
	int day;
	unsigned short hour;
	int minute;
	unsigned short x;
} Clock;
/* SIZE 0xe */

typedef struct {
	char pad0[0x27];
	unsigned short x27;
} Home;
/* SIZE 0x29 */
#pragma pack(pop)

typedef struct {
	char pad0[0x16c];
	Home* home;
	char pad170[0xac];
} Player;
/* SIZE 0x21c */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

extern pos14_7f4c00 gm_GameTime;

void he_FreeAction(char* s);
void io_FormatTextBuffer(char* buf, char* fmt, ...);
unsigned short gm_RandomMod(int n);
float gm_RandomFloat01(void);
int gm_GetBuildingTechEffect(Home* h, int a, int b);
void he_HandleAccidentOutcome(int action, char* subject, char* owner, char* home, float health, int silent);
void gm_AddTime(Clock* c, int a, int b, int d);

/* One step of the accident simulation: walks twelve players in a
 * pseudo-random order and rolls an accident for each. */
/* ADDRESS: GOLDDETL 0x0053abd0 */
/* ADDRESS: GOLD 0x0054c7c0 */
/* ADDRESS: GOLDDE 0x0054c570 */
void RunSimUnfall(char* s)
{
	float f;
	int count;
	int r;
	int steps[16];
	char buf[0x200];
	int idx;
	float x;
	float y;
	Player* p;

	if (((HE_ACTION_RECORD*) s)->action_state == -2) {
		he_FreeAction(s);
		return;
	}
	io_FormatTextBuffer(
		buf,
		"-------> RunSimUnfall: calculating at <Day = %i Time = %i.2:%i.2>",
		((Clock*) &gm_GameTime)->day,
		((Clock*) &gm_GameTime)->hour,
		((Clock*) &gm_GameTime)->minute
	);
	if (((HE_ACTION_RECORD*) s)->f_b0 == 0) {
		steps[0] = 1;
		steps[1] = 3;
		steps[2] = 5;
		steps[3] = 7;
		steps[4] = 11;
		steps[5] = 13;
		steps[6] = 17;
		steps[7] = 19;
		steps[8] = 0x2ed;
		steps[9] = 0x2ef;
		steps[10] = 0x2f3;
		steps[11] = 0x2f5;
		steps[12] = 0x2f9;
		steps[13] = 0x2fb;
		steps[14] = 0x2fd;
		steps[15] = 0x2ff;
		((HE_ACTION_RECORD*) s)->f_b0 = steps[gm_RandomMod(16)];
		((HE_ACTION_RECORD*) s)->f_ac.s32 = gm_RandomMod(0x300);
	}
	if (((HE_ACTION_RECORD*) s)->action_state != 0) {
		return;
	}
	idx = ((HE_ACTION_RECORD*) s)->f_ac.s32;
	count = 12;
	do {
		p = &((Player*) gm_EntitySlotTable)[idx];
		if (he_IsEntityEligibleForAccident((unsigned short*) p) != 0 &&
			((Player*) gm_EntitySlotTable)[idx].home->x27 != 0xffff) {
			f = gm_RandomFloat01() * 100.0f;
			r = gm_GetBuildingTechEffect(((Player*) gm_EntitySlotTable)[idx].home, 2, 1);
			x = r * 0.0125f;
			if (25.0f - 20.0f * x > f) {
				y = MINV(MAXV(2.0f - x, 0.0f), 2.0f);
				f = gm_ApplyEntityHealthDelta(idx, -50 - gm_RandomMod((y * 255.0f + 1.0f)));
				he_HandleAccidentOutcome(
					(int) s,
					(char*) p,
					(char*) &((Player*) gm_EntitySlotTable)[((Player*) gm_EntitySlotTable)[idx].home->x27],
					(char*) ((Player*) gm_EntitySlotTable)[idx].home,
					f,
					0
				);
			}
		}
		idx = (((HE_ACTION_RECORD*) s)->f_b0 + idx) % 0x300;
		(((HE_ACTION_RECORD*) s)->f_b4.s32)++;
	} while (--count != 0);
	((HE_ACTION_RECORD*) s)->f_ac.s32 = idx;
	if (((HE_ACTION_RECORD*) s)->f_b4.s32 >= 0x300) {
		((HE_ACTION_RECORD*) s)->f_ac.s32 = 0;
		((HE_ACTION_RECORD*) s)->f_b0 = 0;
		((HE_ACTION_RECORD*) s)->f_b4.s32 = 0;
		((Clock*) (s + 0x52))->day++;
		((Clock*) (s + 0x52))->minute = 0;
		((Clock*) (s + 0x52))->hour = 10;
		return;
	}
	gm_AddTime((Clock*) (s + 0x52), 0, 0x1e, 0);
	if (((Clock*) (s + 0x52))->hour >= 0x12) {
		((Clock*) (s + 0x52))->minute = 0;
		((Clock*) (s + 0x52))->hour = 10;
		((Clock*) (s + 0x52))->day++;
	}
}
