#include <string.h>
extern char gm_EntitySlotTable[];

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
void he_FreeAction(char*);
void gm_AddTime(char*, int, int, int);
OBJECT_INSTANCE* gm_FindRecordById(int);
int cm_SendCopyEntityData(char*);
ENTITY_SLOT* gm_LookupEntityRecordById(int);

#if defined(REBREW_GOLD)
#define TRADE_OWNER_TABLE 0x770b80
#elif defined(REBREW_GOLDDE)
#define TRADE_OWNER_TABLE 0x79cd40
#else
#define TRADE_OWNER_TABLE 0x7f4ca0
#endif

/* ADDRESS: GOLDTL 0x00572e40 */
/* ADDRESS: GOLDDE 0x00558dc0 */
void he_StartHandelsrouteTrade(char* c)
{
	char buf[0xf8];
	HE_ACTION_RECORD* x;
	char* p44;
	char* p52;

	x = he_StartHandlungSearch(2, 0, 0xb, 3, ((HE_ACTION_RECORD*) c)->f_10);
	if (x != 0) {
		do {
			if (x->f_ac.s32 == ((HE_ACTION_RECORD*) c)->f_ac.s32 &&
			    x->serial != ((HE_ACTION_RECORD*) c)->serial) {
				he_FreeAction(c);
				return;
			}
			x = he_fn_Handlung();
		} while (x != 0);
	}
	p44 = ((char *) c) + 0x44;
	p52 = ((char *) c) + 0x52;
	memcpy(p52, p44, 0xe);
	memcpy(c + 0x60, p44, 0xe);
	((HE_ACTION_RECORD*) c)->f_e8 = -1;
	((HE_ACTION_RECORD*) c)->f_ec = -1;
	gm_AddTime(p52, 0, 1, 0);
	memset(buf, 0, 0xf8);
	buf[4] = 0xf;
	((HE_MESSAGE_HEADER*) buf)->f_8.s32 = *(int*) ((char*) TRADE_OWNER_TABLE + ((HE_ACTION_RECORD*) c)->house * 0x21c + 4);
	memcpy(buf + 0x28, p44, 0xe);

	((HE_MESSAGE_HEADER*) buf)->f_c.s32 = -1;
	buf[0x36] = 2;
	*(int*) (buf + 0x60) = ((HE_ACTION_RECORD*) c)->f_b0;


	*(int*) (buf + 0x5c) = ((HE_ACTION_RECORD*) c)->f_10;
	*(int*) (buf + 0x58) = ((HE_ACTION_RECORD*) c)->f_ac.s32;
	*(int*) (buf + 0xa0) = ((HE_ACTION_RECORD*) c)->serial;
	if (gm_FindRecordById(((HE_ACTION_RECORD*) c)->f_ac.s32)) {
		if (c[0xf1]) {
			gm_AddTime(p52, 1, 0x1e, 0);
		} else {
			((HE_ACTION_RECORD*) c)->f_ec = cm_SendCopyEntityData(buf);
		}
	} else {
		he_FreeAction((char *) c);
	}
	c[0xf0] = 0;
	if (gm_LookupEntityRecordById(((HE_ACTION_RECORD*) c)->f_b4.s32)) {
		c[0xf0] = 4;
	}
}
