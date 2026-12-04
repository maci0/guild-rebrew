#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/he_action.h"
extern HE_ACTION* he_HandlungSearchCursor;
extern char g_7749dc;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_he_fn_Handlung_invalid_Handlungen_LAST[42];
extern unsigned char g_6a4758[4];
extern int g_6a475c;
extern unsigned short g_6a4760;
extern int g_6a4764;

void __cdecl ReportClientMessage(const char* msg);


/* ADDRESS: GOLDTL 0x005462a0 */
/* ADDRESS: GOLDDE 0x0052c920 */
HE_ACTION* __cdecl he_fn_Handlung(void)
{
	HE_ACTION* e;
	HE_ACTION* base;
	char matched;
	unsigned char kind;
	int id;
	unsigned short house;
	int target;

	matched = 0;
	base = 0;
	if (he_LastEventSlot < 0 || he_LastEventSlot >= 0x400) {
		ReportClientMessage((const char*) str_he_fn_Handlung_invalid_Handlungen_LAST);
	} else {
		base = &he_ActionSlots[he_LastEventSlot];
	}
	e = he_HandlungSearchCursor;
	if (e == 0 || e == base || (unsigned int) e > (unsigned int) base) {
		return 0;
	}
	if (g_7749dc != 0) {
		g_7749dc = 0;
	} else {
		e++;
		he_HandlungSearchCursor = e;
	}
	kind = g_6a4758[0];
	id = g_6a475c;
	house = g_6a4760;
	target = g_6a4764;
	for (;;) {
		if (e->kind != 0) {
			if (kind != 0xff) {
				if (e->kind != kind) {
					goto nomatch;
				}
				matched = 1;
			}
			if (id != -1) {
				if (*(int*) ((char*) e + 4) != id) {
					goto nomatch;
				}
				matched = 1;
			}
			if (house != 0xffff) {
				if (*(unsigned short*) ((char*) e + 8) != house) {
					goto nomatch;
				}
				matched = 1;
			}
			if (target != -1) {
				if (*(int*) ((char*) e + 0x10) == target) {
					break;
				}
				goto nomatch;
			}
		}
		if (matched) {
			break;
		}
		goto next;
nomatch:
		matched = 0;
next:
		if ((unsigned int) e >= (unsigned int) base) {
			e = 0;
			he_HandlungSearchCursor = e;
			break;
		}
		e++;
		he_HandlungSearchCursor = e;
	}
	return e;
}
