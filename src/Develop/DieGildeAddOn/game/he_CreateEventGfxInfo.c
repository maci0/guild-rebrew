#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern unsigned char io_OptShowGebInfo;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int g_7f4e68[];
extern char str_he_muenze[];
extern char str_he_hammer_gold[];
extern char str_he_saege_hammer_gold[];
extern char str_he_plus_hammer[];
extern char str_he_fernglas[];
extern char str_ob_SCHWARZES_BRETT[];
extern char str_ob_TRIBUENE[];
extern char str_he_schlaege[];
extern char str_he_ausrufezeichen[];
extern unsigned char g_slot_table[];

char* gm_SearchTable67(int id);
unsigned short* gm_LookupEntityRecordById(int id);
int d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* name);
void he_CreateGfxInfo(unsigned char* p, char* fmt, int v);

#if defined(REBREW_GOLD)
#define io_OptShowGebInfo (*(unsigned char*) 0x006f361b)
#define g_7f4e68 ((int*) (g_slot_table + 0x1c8))
#define str_he_muenze ((char*) 0x0062680c)
#define str_he_hammer_gold ((char*) 0x006267fc)
#define str_he_saege_hammer_gold ((char*) 0x006267e4)
#define str_he_plus_hammer ((char*) 0x006267d4)
#define str_he_fernglas ((char*) 0x006267c8)
#define str_ob_SCHWARZES_BRETT ((char*) 0x006267b4)
#define str_ob_TRIBUENE ((char*) 0x006267a8)
#define str_he_schlaege ((char*) 0x0062679c)
#define str_he_ausrufezeichen ((char*) 0x00626788)
char* d3_FindSceneObjectGold(char* rootObj, int flags, char* ptr, char* name);
#define d3_FindSceneObject d3_FindSceneObjectGold
#endif

/* ADDRESS: GOLD 0x0053eb10 */
/* ADDRESS: GOLDDETL 0x0052ced0 */
void he_CreateEventGfxInfo(HE_ACTION* event)
{
	BUILDING_RECORD* r;
	unsigned short* o;
	int v;
	unsigned char* p = (unsigned char*) event;
	HE_ACTION_RECORD* action = (HE_ACTION_RECORD*) event;

	if (io_OptShowGebInfo == 0 || event->event_gfx_slot != 0) {
		return;
	}
	switch (action->kind.u8) {
	case 0x1b:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_ac.s32);
		if (r != 0) {
			he_CreateGfxInfo(p, str_he_muenze, r->scene_object.s32);
		}
		break;
	case 0x1c:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_ac.s32);
		if (r != 0 && r->scene_object.s32 != 0) {
			he_CreateGfxInfo(p, str_he_hammer_gold, r->scene_object.s32);
		}
		break;
	case 0x1e:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_ac.s32);
		if (r != 0 && r->scene_object.s32 != 0) {
			he_CreateGfxInfo(p, str_he_saege_hammer_gold, r->scene_object.s32);
		}
		break;
	case 0x1f:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_ac.s32);
		if (r != 0 && r->scene_object.s32 != 0) {
			he_CreateGfxInfo(p, str_he_plus_hammer, r->scene_object.s32);
		}
		break;
	case 2:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_10);
		if (r != 0 && r->scene_object.s32 != 0) {
			he_CreateGfxInfo(p, str_he_plus_hammer, r->scene_object.s32);
		}
		break;
	case 0x40:
		r = (BUILDING_RECORD*) gm_SearchTable67(action->f_ac.s32);
		if (r != 0 && r->scene_object.s32 != 0 && (short) action->house == (short) gm_LocalPlayerSlot) {
			he_CreateGfxInfo(p, str_he_fernglas, r->scene_object.s32);
		}
		break;
	case 0x35:
		o = gm_LookupEntityRecordById(action->f_bc);
		if (o != 0 && *o == gm_LocalPlayerSlot && d3_CurrentContextIndex == 0) {
			v = (int) d3_FindSceneObject(0, 0x40, 0, str_ob_SCHWARZES_BRETT);
			if (v != 0) {
				he_CreateGfxInfo(p, str_he_ausrufezeichen, v);
			}
		}
		break;
	case 0x6b:
		if (action->action_state == 2 && d3_CurrentContextIndex == 0 &&
			(g_7f4e68[gm_LocalPlayerSlot * 135] & 0x20000) == 0) {
			v = (int) d3_FindSceneObject(0, 0x40, 0, str_ob_TRIBUENE);
			if (v != 0) {
				he_CreateGfxInfo(p, str_he_ausrufezeichen, v);
			}
		}
		break;
	case 0x1a:
		r = (BUILDING_RECORD*) gm_SearchTable67(((HE_ACTION_RECORD*) p)->f_d0.s32);
		if (r != 0 && r->scene_object.s32 != 0) {
			he_CreateGfxInfo(p, str_he_schlaege, r->scene_object.s32);
		}
		break;
	case 4:
		if (action->house == gm_LocalPlayerSlot && ((HE_ACTION_RECORD*) p)->f_c8.s32 != 0) {
			r = (BUILDING_RECORD*) gm_SearchTable67(action->f_bc);
			if (r != 0 && r->scene_object.s32 != 0) {
				he_CreateGfxInfo(p, str_he_ausrufezeichen, r->scene_object.s32);
			}
		}
		break;
	}
}
