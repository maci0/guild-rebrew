/* clang-format off */
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */
extern int cut_BombSampleBank;
extern char* cm_PacketDeltaBase;

WEAPON_SPEC* gm_GetEquippedCombatGear(char*);
void d3_SpawnBombObject(char*);
void sb_PlayVoice(int, char*, int, int, int, int, int);
unsigned short* gm_FindEntityActiveItem(char*);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendPacketFieldValue(int, int, int, int*);
void cm_RequestChangeAttribute(void);
/* ADDRESS: GOLDTL 0x004d4d80 */
/* ADDRESS: GOLDDETL 0x004c1cd0 */
/* ADDRESS: GOLDDE 0x004d3980 */
/* ADDRESS: GOLD 0x004d3980 */
void cut_FinishBombThrow(char* a0)
{
#if defined(REBREW_GOLD)
#define CUT_BOMB_SAMPLE_NAME "ZuendschnurBrennt_l_01"
#elif defined(REBREW_GOLDDETL)
#define CUT_BOMB_SAMPLE_NAME ((int) "ZuendschnurBrennt_l_01")
#else
#define CUT_BOMB_SAMPLE_NAME ((int) "ZuendschnurBrennt_l_01")
#endif
	char* obj;
	WEAPON_SPEC* rec;
	char* e;

	obj = *(char**) (a0 + 0x180);
	rec = gm_GetEquippedCombatGear(obj);
	d3_SpawnBombObject((char*) (*(int*) (*(int*) (obj + 0x184) + 0x34) + 0x4c));
	sb_PlayVoice(cut_BombSampleBank, (char*) CUT_BOMB_SAMPLE_NAME, 3, 0x3f, 0x7f, 0, 0);
	if (*(int*) ((char*) cut_ActivePlayerEntity + 4) == cut_CombatActive) {
		if (rec->f_58 == 1 || rec->f_58 == 2) {
			e = (char*) gm_FindEntityActiveItem(obj);
			if (e != 0) {
				int v = -1;

				cm_BeginPacketFieldDelta(e, ((OBJECT_INSTANCE*) e)->entity_id.s32);
				cm_AppendPacketFieldValue(4, 1, (int) e - (int) cm_PacketDeltaBase + 0x20, &v);
				cm_RequestChangeAttribute();
			}
		}
	}
#undef CUT_BOMB_SAMPLE_NAME
#if defined(REBREW_GOLDDETL)
#undef cut_BombSampleBank
#undef cut_ActivePlayerEntity
#undef cut_CombatActive
#undef cm_PacketDeltaBase
#endif
}
