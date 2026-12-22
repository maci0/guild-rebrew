#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"

#include <string.h>
typedef struct GM_MSG33_REQUEST {
	int id;
	unsigned short f4;
} GM_MSG33_REQUEST;

int gm_RandomMod(int modulus);
ENTITY_SLOT* gm_LookupEntityRecordById(int id);
int gm_HasActiveSpecialObject(void* p, int n);
int gm_DeductRandomBuildingGood(void* q, int* out, float f);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
void io_FormatTextBuffer(char* out, int fmt, ...);
void he_MessageBoxQuickjump(
	int id,
	int message_arg,
	char* s,
	int flag,
	int message_value,
	int x,
	int y,
	int name,
	int text2
);

/* ADDRESS: GOLDTL 0x004bae40 */
/* ADDRESS: GOLDDETL 0x004a8ee0 */
/* ADDRESS: GOLDDE 0x004baa80 */
/* ADDRESS: GOLD 0x004baa70 */
int gm_HandleMsg33DeductBuildingGood(GM_MSG33_REQUEST* request)
{
	int n;
	float f0;
	int v;
	char buf[0x200];
	ENTITY_SLOT* q;
	BUILDING_RECORD* h;
	unsigned int len;
	double d;

	n = gm_RandomMod(0xf) & 0xffff;
	d = (double) n + 5.0;
	f0 = (d * 0.01);
	q = gm_LookupEntityRecordById(request->id);
	if (q == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(q, 0x290) == 0) {
		if (gm_DeductRandomBuildingGood(q, &v, f0) != 0) {
			h = gm_StartFilteredEntitySearch(1, 1, v);
			if (h != 0) {
				io_FormatTextBuffer(buf, request->f4 + 0x12e7, h, (int) (f0 * 1e+02f));
				len = strlen(buf);
				he_MessageBoxQuickjump(
					q->entity_id.s32,
					q->entity_id.s32,
					buf,
					0x100 < len,
					0x603,
					h->entity_id.s32,
					-1,
					0,
					0
				);
				return 0;
			}
		}
	}
	return 0x400;
}
