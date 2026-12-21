#include <stdlib.h>

/* SIZE 0x8 */
typedef struct {
	short slot;
	unsigned char type;
	char pad3;
	int id;
} Entity;

#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_0_07;
extern double dbl_0_07;

int gm_AccumulateTyped2(Entity*);
#include "Develop/DieGildeAddOn/game/spiel.h"
void io_FormatTextBuffer(char*, int, ...);
int gm_CollectPaymentOrLiquidate(int receiverId, char* ownerEntity, int requestedAmount, char* outLog);
void he_PostEntityMessage(int, int, char*, int, int, char*);

/* ADDRESS: GOLDDETL 0x004f8890 */
/* ADDRESS: GOLDDE 0x0050a6c0 */
int gm_CheckAndCollectEntityDebt(Entity* e, int extra)
{
	char msg[0x800];
	float v;
	float d;
	int amount;
	int got;

	v = (gm_AccumulateTyped2(e) + extra);
	if (v > flt_0_0) {
		return 0;
	}
	d = -v;
	d += gm_CalcPersonWealth(e->slot);
	if (e->type != 6 && e->type != 7) {
		if (abs(v) / d > 0.2) {
			return 1;
		}
		return 0;
	}
	amount = (flt_0_07 * d);
	if (!(abs(v) / d > dbl_0_07)) {
		return 0;
	}
	io_FormatTextBuffer(msg, 0x42c3);
	got = gm_CollectPaymentOrLiquidate(e->id, (char*) e, amount, msg);
	he_PostEntityMessage(e->id, e->id, msg, 1, 0x5ff, "_NACHRICHTEN_HS_69");
	return got <= amount / 2;
}
