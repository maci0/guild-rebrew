#include "Develop/DieGildeAddOn/game/weapon_spec.h"
extern int cut_BombSampleBank;
extern unsigned short* cut_ActivePlayerEntity;
extern int g_68b79c;
extern int cm_PacketDeltaBase;

WEAPON_SPEC* __cdecl gm_GetEquippedCombatGear(char*);
void __cdecl d3_SpawnBombObject(char*);
void __cdecl sb_PlayVoice(int, char*, int, int, int, int, int);
unsigned short* __cdecl gm_FindEntityActiveItem(char*);
void __cdecl cm_BeginPacketFieldDelta(char*, int);
void __cdecl cm_AppendPacketFieldValue(int, int, int, int*);
void __cdecl cm_RequestChangeAttribute(void);

/* ADDRESS: GOLDTL 0x004d4d80 */
/* ADDRESS: GOLDDE 0x004c1cd0 */
void __cdecl cut_FinishBombThrow(char* a0)
{
#if defined(REBREW_GOLDDE)
#define cut_BombSampleBank (*(int*) 0x71c1e4)
#define cut_ActivePlayerEntity (*(unsigned short**) 0x71c244)
#define g_68b79c (*(int*) 0x635dec)
#define cm_PacketDeltaBase (*(int*) 0xa94eec)
#define CUT_BOMB_SAMPLE_NAME 0x63649c
#else
#define CUT_BOMB_SAMPLE_NAME 0x68be64
#endif
	char* obj;
	WEAPON_SPEC* rec;
	char* e;

	obj = *(char**) (a0 + 0x180);
	rec = gm_GetEquippedCombatGear(obj);
	d3_SpawnBombObject((char*) (*(int*) (*(int*) (obj + 0x184) + 0x34) + 0x4c));
	sb_PlayVoice(cut_BombSampleBank, (char*) CUT_BOMB_SAMPLE_NAME, 3, 0x3f, 0x7f, 0, 0);
	if (*(int*) ((char*) cut_ActivePlayerEntity + 4) == g_68b79c) {
		if (rec->f_58 == 1 || rec->f_58 == 2) {
			e = (char*) gm_FindEntityActiveItem(obj);
			if (e != 0) {
				int v = -1;

				cm_BeginPacketFieldDelta(e, *(int*) (e + 2));
				cm_AppendPacketFieldValue(4, 1, (int) e - cm_PacketDeltaBase + 0x20, &v);
				cm_RequestChangeAttribute();
			}
		}
	}
#undef CUT_BOMB_SAMPLE_NAME
#if defined(REBREW_GOLDDE)
#undef cut_BombSampleBank
#undef cut_ActivePlayerEntity
#undef g_68b79c
#undef cm_PacketDeltaBase
#endif
}
