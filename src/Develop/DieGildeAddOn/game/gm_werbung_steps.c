/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
char* gm_LookupEntityRecordById(int);
float gm_GetEntityAge(unsigned short);
int gm_CalcPersonWealth(unsigned short);
float gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);
int gm_CheckPrivilege(int, char*, int);

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* gm_GetEntityAge: float of short [0x7f4caa + (a&0xffff)*540]. */
/* ADDRESS: GOLDTL 0x00508e80 */
/* ADDRESS: GOLDDETL 0x004f4000 */
/* ADDRESS: GOLDDE 0x00505e30 */
float gm_GetEntityAge(unsigned short a)
{
#ifdef REBREW_GOLD
	return *(unsigned short*) (gm_EntityAgeField + a * 540);
#elif defined(REBREW_GOLDDETL)
	return *(unsigned short*) (((int) gm_EntitySlotTable + 0xa) + a * 540);
#else
	return *(unsigned short*) (gm_EntityAgeField + a * 540);
#endif
}

#ifndef REBREW_GOLD
/* ADDRESS: GOLDTL 0x005d2a40 */
/* ADDRESS: GOLDDETL 0x005b42a0 */
int gm_CalcWerbungSteps(int sourceId, int targetId)
{
	char* p;
	char* q;
	char* t;
	int buf[0x88];
	float f8;
	float fc;
	float f10;
	float v;
	int i;
	int n;

	fc = 0.0f;
	f10 = 0.0f;
	f8 = 0.0f;
	memset(buf, 0, sizeof buf);
	buf[0] = 1;
	p = gm_LookupEntityRecordById(sourceId);
	q = gm_LookupEntityRecordById(targetId);
	if (p == 0 || q == 0) {
		return 0;
	}
	t = gm_LookupEntityRecordById(((ENTITY_SLOT*) q)->f_60);
	if (t != 0) {
		f10 = (gm_CalcPersonWealth(((ENTITY_SLOT*) t)->entity_index.u16) / 2);
	}
	t = gm_LookupEntityRecordById(((ENTITY_SLOT*) q)->f_64);
	if (t != 0) {
		f8 = (gm_CalcPersonWealth(((ENTITY_SLOT*) t)->entity_index.u16) / 2);
	}
	if ((float) gm_CalcPersonWealth(((ENTITY_SLOT*) q)->entity_index.u16) > 0.0f) {
		fc = gm_CalcPersonWealth(((ENTITY_SLOT*) q)->entity_index.u16);
	}
	else {
		fc = 0.0f;
	}
	fc = MAX(fc, MAX(f10, f8));
	f8 = gm_CalcPersonWealth(((ENTITY_SLOT*) p)->entity_index.u16);
	if (f8 > fc) {
		f8 = 1.0f;
	}
	else {
		f8 = (fc - f8) / fc * 5.0f + 1.0f;
	}
	f10 = (100.0f - gm_CalcEntityFavor(((ENTITY_SLOT*) p)->entity_index.u16, ((ENTITY_SLOT*) q)->entity_index.u16, 1)) *
			  0.05f +
		  1.0f;
	f8 = f10 + ((1.0f - MIN(30.0f, MAX(gm_GetEntityAge(*(unsigned short*) q), 15.0f)) * 1.0f / 15.0f) * 4.0f + 1.0f) +
		 f8;
	for (i = 0; i < 5; i++) {
		n = (unsigned char) q[0x80 + i];
		f8 = f8 + (float) n * (1.0f / 252.0f);
	}
	v = f8;
	if (gm_CheckPrivilege(0x10, p, (int) buf) & 2) {
		v = v * 0.5f;
	}
	return (int) MIN(15.0f, MAX(v, 2.0f));
}

#endif
