/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
unsigned short* d2_OpenTargetPicker(unsigned int*, char*, int, int);
int gm_LookupEntityRecordById(int);
int gm_HasActiveSpecialObject(int, int);
void cm_RequestCopyEntityData(int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLDTL 0x005dd2f0 */
/* ADDRESS: GOLDDETL 0x005be890 */
/* ADDRESS: GOLD 0x005d0dc0 */
/* ADDRESS: GOLDDE 0x005d0c70 */
unsigned int gm_ObjLowerMutualAffinity(int actorRec, int eventArgs)
{
	unsigned int q[20];
	char buf[0x100];
	char name[0x400];
	unsigned short* firstTarget;
	unsigned short* secondTarget;
	int effectDelta;
	int secondId;
	char kind;
	int zero;

	memset(&zero, 0, sizeof(zero));
	if (*(char*) (actorRec + 2) == 6) {
		memset(q, 0, 0x50);
		memset(q + 7, 0xff, 0x20);
		io_FormatTextBuffer(buf, 0x9c);
		q[0] = zero;
		q[1] = 0x400;
		q[4] = 6;
		*(__int64*) (q + 2) = gm_TargetPersonTypeMask;
		firstTarget = d2_OpenTargetPicker(q, buf, zero, zero);
		if (firstTarget != (unsigned short*) zero) {
			q[5] = 3;
			*(unsigned short*) &q[7] = *firstTarget;
			io_FormatTextBuffer(buf, 0x9e);
			secondTarget = d2_OpenTargetPicker(q, buf, zero, zero);
			if (secondTarget == (unsigned short*) zero) {
				return zero;
			}
		}
		else {
			return zero;
		}
	}
	else {
		firstTarget = (unsigned short*) gm_LookupEntityRecordById(*(int*) (eventArgs + 4));
		secondTarget = (unsigned short*) gm_LookupEntityRecordById(*(int*) (eventArgs + 8));
		if (firstTarget == 0 || secondTarget == 0) {
			return 0;
		}
	}
	effectDelta = gm_HasActiveSpecialObject(actorRec, 0x2c5);
	effectDelta = (effectDelta != 0) + 1;
	secondId = ((ENTITY_SLOT*) secondTarget)->entity_id.u32;
	effectDelta = -effectDelta * 0x28;
	cm_RequestCopyEntityData(((ENTITY_SLOT*) firstTarget)->entity_id.u32, secondId, effectDelta, 1);
	cm_RequestCopyEntityData(
		((ENTITY_SLOT*) secondTarget)->entity_id.u32,
		((ENTITY_SLOT*) firstTarget)->entity_id.u32,
		effectDelta,
		1
	);
	kind = *((char*) firstTarget + 2);
	if (kind == 6 || kind == 7) {
		io_FormatTextBuffer(name, 0xfea, *secondTarget);
		he_PostEntityMessage(((ENTITY_SLOT*) firstTarget)->entity_id.u32, -1, name, 1, 0x5fb, 0);
	}
	kind = *((char*) secondTarget + 2);
	if (kind == 6 || kind == 7) {
		io_FormatTextBuffer(name, 0xfeb, *firstTarget, *firstTarget);
		he_PostEntityMessage(((ENTITY_SLOT*) secondTarget)->entity_id.u32, -1, name, 1, 0x5fb, 0);
	}
	return 1;
}
