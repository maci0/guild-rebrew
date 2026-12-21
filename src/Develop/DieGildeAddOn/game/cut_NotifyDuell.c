/* clang-format off */
#include "Develop/DieGildeAddOn/game/event_callbacks.h"


#include <string.h>

#include "Develop/DieGildeAddOn/game/building_record.h"
/* clang-format on */
typedef struct Ent {
	unsigned short id;
	unsigned char kind;
	char pad3;
	int handle;
	char pad8[0x170 - 0x8];
	char* link;
	char pad174[0x1b1 - 0x174];
	char busy;
	char pad1b2[0x21c - 0x1b2];
} Ent;
/* SIZE 0x21c */

typedef struct Cmd {
	char pad0[0x34];
	int a;
	int b;
} Cmd;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char* g_14a9a54;
extern char* g_14a9a58;
extern char* g_14a9a5c;
extern char str_empty[];

Ent* gm_LookupEntityRecordById(int);
void he_SendCmdMessage(Ent*, Cmd*, char*, char*);
void gm_TryRecordCrime(int, int, int, int, int);
void he_PostEntityMessage(int, int, char*, int, int, int);
void io_FormatTextBuffer(char*, int, ...);

/* ADDRESS: GOLDDETL 0x004cdd50 */
/* ADDRESS: GOLD 0x004dfa20 */
/* ADDRESS: GOLDDE 0x004dfa20 */
int cut_NotifyDuell(char* event)
{
	Cmd* cmd;
	char buf[0x200];
	Ent* a;
	Ent* b;
	char* link;
	int n;
	int result;

	cmd = (Cmd*) event;
	result = 0;
	a = gm_LookupEntityRecordById(cmd->a);
	b = gm_LookupEntityRecordById(cmd->b);
	if (a == 0 || b == 0) {
		return 0;
	}
	if (b->busy != 0 || a->busy != 0) {
		if (b->kind == 6 || b->kind == 7) {
			he_PostEntityMessage(
				(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[b->id].entity_id),
				-1,
				g_14a9a5c,
				0,
				0x5ec,
				0
			);
		}
		if (a->kind == 6 || a->kind == 7) {
			he_PostEntityMessage(
				(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[a->id].entity_id),
				-1,
				g_14a9a5c,
				0,
				0x5ec,
				0
			);
		}
		return 0;
	}
	if (gm_GetEntityHealthRatio((char*) a) <= 0.0f) {
		if (b->kind == 6 || b->kind == 7) {
			he_PostEntityMessage(
				(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[b->id].entity_id),
				-1,
				g_14a9a58,
				0,
				0x5ec,
				0
			);
		}
		return 0;
	}
	if (gm_GetEntityHealthRatio((char*) b) <= 0.0f) {
		if (a->kind == 6 || a->kind == 7) {
			he_PostEntityMessage(
				(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[a->id].entity_id),
				-1,
				g_14a9a58,
				0,
				0x5ec,
				0
			);
		}
		return 0;
	}
	if (a->kind == 6 || a->kind == 7) {
		io_FormatTextBuffer(buf, 0x11ca, b->id);
		strcat(buf, g_14a9a54);
		he_SendCmdMessage(a, cmd, buf, &(*str_empty));
		result = 1;
	}
	if (b->kind == 6 || b->kind == 7) {
		io_FormatTextBuffer(buf, 0x11ca, a->id);
		strcat(buf, g_14a9a54);
		he_SendCmdMessage(b, cmd, buf, &(*str_empty));
		result = 1;
	}
	if (result != 0) {
		n = -1;
		link = a->link;
		if (link == 0) {
			link = b->link;
		}
		if (link != 0) {
			n = ((BUILDING_RECORD*) link)->entity_id.s32;
		}
		gm_TryRecordCrime(0x14, 1, a->handle, b->handle, n);
	}
	return result;
}
