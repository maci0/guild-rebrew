#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
unsigned short __cdecl gm_RandomMod(int n);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int id);
int __cdecl gm_HasActiveSpecialObject(char* rec, int mode);
void __cdecl cm_RequestModifyEntityLevel(int a, int id, int off);
void __cdecl io_FormatTextBuffer(char* buf, int msg, int arg);
void __cdecl he_PostEntityMessage(int a, int b, char* buf, int overflow, int msg, int zero);

/* ADDRESS: GOLDTL 0x004bb420 */
/* ADDRESS: GOLDDE 0x004a9490 */
int __cdecl gm_HandleMsg3bReduceSkill(unsigned short* param)
{
	char buf[0x100];
	int id;
	ENTITY_SLOT* rec;
	int v;
	int n;

	id = gm_RandomMod(5) & 0xffff;
	rec = gm_LookupEntityRecordById(*(int*) param);
	if (rec == 0) {
		return 1;
	}
	v = *(unsigned char*) (((char *) rec) + id + 0x80);
	if (gm_HasActiveSpecialObject((char *) rec, 0x290) != 0) {
		return 0x400;
	}
	if (v <= 0) {
		return 0x400;
	}
	if (v < (gm_RandomMod(0xc) & 0xffff) + 6) {
		n = v;
	} else {
		n = (gm_RandomMod(0xc) & 0xffff) + 6;
	}
	cm_RequestModifyEntityLevel(rec->entity_id.s32, id, -((char) n));
	io_FormatTextBuffer(buf, param[2] + 0x12e7, id + 0x16b7);
	he_PostEntityMessage(rec->entity_id.s32, rec->entity_id.s32, buf,
		(int) (strlen(buf) > 0x100), 0x603, 0);
	return 0;
}
