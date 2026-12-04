#include "Develop/DieGildeAddOn/game/object_instance.h"
extern unsigned short* cut_ActivePlayerEntity;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"

OBJECT_INSTANCE* __cdecl gm_FindEntityActiveItem(char* o);

void __cdecl cm_AppendPacketFieldValue(int a, int b, int c, int* d);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl cut_SpawnBombThrow(char* pos, int a, int b);

/* ADDRESS: GOLD 0x004d3a30 */
/* ADDRESS: GOLDTL 0x004d4e30 */
/* ADDRESS: GOLDDE 0x004c1d80 */
void __cdecl cut_FinishPotThrow(char* e)
{
	char* o;
	char* q;

	o = *(char**) (e + 0x17c);
	if (*(int*) (((char*)cut_ActivePlayerEntity) + 4) == g_68b79c) {
		q = gm_FindEntityActiveItem(o);
		if (q != 0) {
			int v = -1;

			cm_BeginPacketFieldDelta(q, ((OBJECT_INSTANCE*) q)->entity_id.s32);
			cm_AppendPacketFieldValue(4, 1, q - cm_PacketDeltaBase + 0x20, &v);
			cm_RequestChangeAttribute();
		}
	}
	cut_SpawnBombThrow(*(char**) (*(char**) (o + 0x184) + 0x34) + 0x4c, *(int*) (e + 0x180), *(int*) (e + 0x184));
}
