

#include "Develop/DieGildeAddOn/game/building_record.h"
extern unsigned char g_7766bb;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_7f4e68[];
extern char g_6a585c[];
extern char g_6a584c[];
extern char g_6a5834[];
extern char g_6a5824[];
extern char g_6a5818[];
extern char g_6a5804[];
extern char g_6a57f8[];
extern char g_6a57ec[];
extern char g_6a57d8[];

char* __cdecl gm_SearchTable67(int id);
unsigned short* __cdecl gm_LookupEntityRecordById(int id);
int __cdecl d3_FindSceneObject(int a, int b, int c, char* name);
void __cdecl he_CreateGfxInfo(unsigned char* p, char* fmt, int v);

/* ADDRESS: GOLDDE 0x0052ced0 */
void __cdecl he_CreateEventGfxInfo(unsigned char* p)
{
	BUILDING_RECORD* r;
	unsigned short* o;
	int v;

	if (g_7766bb == 0 || *(int*) (p + 0x88) != 0) {
		return;
	}
	switch (*p) {
	case 0x1b:
		r = (BUILDING_RECORD*) gm_SearchTable67(*(int*) (p + 0xac));
		if (r != 0) {
			he_CreateGfxInfo(p, g_6a585c, r->f_61.s32);
		}
		break;
	case 0x1c:
		r = (BUILDING_RECORD*) gm_SearchTable67(*(int*) (p + 0xac));
		if (r != 0 && r->f_61.s32 != 0) {
			he_CreateGfxInfo(p, g_6a584c, r->f_61.s32);
		}
		break;
	case 0x1e:
		r = (BUILDING_RECORD*) gm_SearchTable67(*(int*) (p + 0xac));
		if (r != 0 && r->f_61.s32 != 0) {
			he_CreateGfxInfo(p, g_6a5834, r->f_61.s32);
		}
		break;
	case 0x1f:
		r = (BUILDING_RECORD*) gm_SearchTable67(*(int*) (p + 0xac));
		if (r != 0 && r->f_61.s32 != 0) {
			he_CreateGfxInfo(p, g_6a5824, r->f_61.s32);
		}
		break;
	case 2:
		r = (BUILDING_RECORD*) gm_SearchTable67(*(int*) (p + 0x10));
		if (r != 0 && r->f_61.s32 != 0) {
			he_CreateGfxInfo(p, g_6a5824, r->f_61.s32);
		}
		break;
	case 0x40:
		r = (BUILDING_RECORD*) gm_SearchTable67(*(int*) (p + 0xac));
		if (r != 0 && r->f_61.s32 != 0 && *(short*) (p + 8) == (short) gm_LocalPlayerSlot) {
			he_CreateGfxInfo(p, g_6a5818, r->f_61.s32);
		}
		break;
	case 0x35:
		o = gm_LookupEntityRecordById(*(int*) (p + 0xbc));
		if (o != 0 && *o == gm_LocalPlayerSlot && d3_CurrentContextIndex == 0) {
			v = d3_FindSceneObject(0, 0x40, 0, g_6a5804);
			if (v != 0) {
				he_CreateGfxInfo(p, g_6a57d8, v);
			}
		}
		break;
	case 0x6b:
		if (*(int*) (p + 0x70) == 2 && d3_CurrentContextIndex == 0 && (g_7f4e68[gm_LocalPlayerSlot * 135] & 0x20000) == 0) {
			v = d3_FindSceneObject(0, 0x40, 0, g_6a57f8);
			if (v != 0) {
				he_CreateGfxInfo(p, g_6a57d8, v);
			}
		}
		break;
	case 0x1a:
		r = (BUILDING_RECORD*) gm_SearchTable67(*(int*) (p + 0xd0));
		if (r != 0 && r->f_61.s32 != 0) {
			he_CreateGfxInfo(p, g_6a57ec, r->f_61.s32);
		}
		break;
	case 4:
		if (*(unsigned short*) (p + 8) == gm_LocalPlayerSlot && *(int*) (p + 0xc8) != 0) {
			r = (BUILDING_RECORD*) gm_SearchTable67(*(int*) (p + 0xbc));
			if (r != 0 && r->f_61.s32 != 0) {
				he_CreateGfxInfo(p, g_6a57d8, r->f_61.s32);
			}
		}
		break;
	}
}
