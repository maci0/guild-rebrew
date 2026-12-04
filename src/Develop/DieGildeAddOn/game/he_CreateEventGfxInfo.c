

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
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
extern unsigned char g_slot_table[414720];

char* __cdecl gm_SearchTable67(int id);
unsigned short* __cdecl gm_LookupEntityRecordById(int id);
int __cdecl d3_FindSceneObject(int a, int b, int c, char* name);
void __cdecl he_CreateGfxInfo(unsigned char* p, char* fmt, int v);

#if defined(REBREW_GOLD)
#define g_7766bb (*(unsigned char*)0x006f361b)
#define g_7f4e68 ((int*) (g_slot_table + 0x1c8))
#define g_6a585c ((char*)0x0062680c)
#define g_6a584c ((char*)0x006267fc)
#define g_6a5834 ((char*)0x006267e4)
#define g_6a5824 ((char*)0x006267d4)
#define g_6a5818 ((char*)0x006267c8)
#define g_6a5804 ((char*)0x006267b4)
#define g_6a57f8 ((char*)0x006267a8)
#define g_6a57ec ((char*)0x0062679c)
#define g_6a57d8 ((char*)0x00626788)
char* __cdecl d3_FindSceneObjectGold(char* o, int flags, char* ptr, char* name);
#define d3_FindSceneObject d3_FindSceneObjectGold
#endif

/* ADDRESS: GOLD 0x0053eb10 */
/* ADDRESS: GOLDDE 0x0052ced0 */
void __cdecl he_CreateEventGfxInfo(HE_ACTION* event)
{
	BUILDING_RECORD* r;
	unsigned short* o;
	int v;
	unsigned char* p = (unsigned char*) event;
	HE_ACTION_RECORD* action = (HE_ACTION_RECORD*) event;

	if (g_7766bb == 0 || event->unk_88 != 0) {
		return;
	}
	switch (action->kind.u8) {
	case 0x1b:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_ac.s32);
		if (r != 0) {
			he_CreateGfxInfo(p, g_6a585c, r->f_61.s32);
		}
		break;
	case 0x1c:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_ac.s32);
		if (r != 0 && r->f_61.s32 != 0) {
			he_CreateGfxInfo(p, g_6a584c, r->f_61.s32);
		}
		break;
	case 0x1e:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_ac.s32);
		if (r != 0 && r->f_61.s32 != 0) {
			he_CreateGfxInfo(p, g_6a5834, r->f_61.s32);
		}
		break;
	case 0x1f:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_ac.s32);
		if (r != 0 && r->f_61.s32 != 0) {
			he_CreateGfxInfo(p, g_6a5824, r->f_61.s32);
		}
		break;
	case 2:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_10);
		if (r != 0 && r->f_61.s32 != 0) {
			he_CreateGfxInfo(p, g_6a5824, r->f_61.s32);
		}
		break;
	case 0x40:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_ac.s32);
		if (r != 0 && r->f_61.s32 != 0 && (short) action->house == (short) gm_LocalPlayerSlot) {
			he_CreateGfxInfo(p, g_6a5818, r->f_61.s32);
		}
		break;
	case 0x35:
		o = gm_LookupEntityRecordById(action->f_bc);
		if (o != 0 && *o == gm_LocalPlayerSlot && d3_CurrentContextIndex == 0) {
			v = (int) d3_FindSceneObject(0, 0x40, 0, g_6a5804);
			if (v != 0) {
				he_CreateGfxInfo(p, g_6a57d8, v);
			}
		}
		break;
	case 0x6b:
		if (action->f_70 == 2 && d3_CurrentContextIndex == 0 && (g_7f4e68[gm_LocalPlayerSlot * 135] & 0x20000) == 0) {
			v = (int) d3_FindSceneObject(0, 0x40, 0, g_6a57f8);
			if (v != 0) {
				he_CreateGfxInfo(p, g_6a57d8, v);
			}
		}
		break;
	case 0x1a:
		r = (BUILDING_RECORD*) gm_SearchTable67(((HE_ACTION_RECORD*) p)->f_d0.s32);
		if (r != 0 && r->f_61.s32 != 0) {
			he_CreateGfxInfo(p, g_6a57ec, r->f_61.s32);
		}
		break;
	case 4:
		if (action->house == gm_LocalPlayerSlot && ((HE_ACTION_RECORD*) p)->f_c8.s32 != 0) {
			r = (BUILDING_RECORD*) gm_SearchTable67(action->f_bc);
			if (r != 0 && r->f_61.s32 != 0) {
				he_CreateGfxInfo(p, g_6a57d8, r->f_61.s32);
			}
		}
		break;
	}
}
