/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
unsigned short gm_RandomMod(int n);
ENTITY_SLOT* gm_LookupEntityRecordById(int id);
/* clang-format off */
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
/* clang-format on */
void cm_AppendPacketFieldDelta(int a, int b, int off, int* v);
void cm_RequestChangeAttribute(void);

/* ADDRESS: GOLD 0x00493e90 */
/* ADDRESS: GOLDTL 0x004934c0 */
/* ADDRESS: GOLDDETL 0x00482310 */
/* ADDRESS: GOLDDE 0x00493ea0 */
char* gm_SelectEntityHeir(char* e)
{
	char* pick;
	char* list[5];
	ENTITY_SLOT* t;
	int cnt;
	int n;
	int i;
	int k;

	pick = 0;
	n = 0;
	cnt = 0;
	for (i = 0; i < 5; i++) {
		t = gm_LookupEntityRecordById(((int*) (e + 0x68))[i]);
		if (t != 0) {
			cnt++;
			if (t->health.u8 > 0 && t->profession_type > 0xb) {
				list[n] = (char*) t;
				n++;
			}
		}
	}
	if (n != 0) {
		pick = list[gm_RandomMod(n)];
	}
	if (e[2] == 5) {
		if (pick != 0) {
			return pick;
		}
		if (cnt != 0) {
			int v;

			t = gm_LookupEntityRecordById(*(int*) (e + 0x5c));
			v = -1;
			if (t != 0) {
				cm_BeginPacketFieldDelta((char*) t, t->entity_id.s32);
				cm_AppendPacketFieldDelta(4, 1, 0x5c, &v);
				cm_RequestChangeAttribute();
			}
			for (i = 0; i < 5; i++) {
				t = gm_LookupEntityRecordById(((int*) (e + 0x68))[i]);
				if (t != 0) {
					if (t->f_60 == *(int*) (e + 4)) {
						k = 1;
					}
					else if (t->f_64 == *(int*) (e + 4)) {
						k = 2;
					}
					else {
						continue;
					}
					cm_BeginPacketFieldDelta((char*) t, t->entity_id.s32);
					cm_AppendPacketFieldDelta(4, 1, k * 4 + 0x5c, &v);
					cm_RequestChangeAttribute();
				}
			}
		}
		return 0;
	}
	t = gm_LookupEntityRecordById(*(int*) (e + 0x5c));
	if (t != 0 && t->health.u8 > 0 && t->entity_state.u8 > 1 && t->entity_state.u8 < 10 &&
		(t->f_1c8.s32 & 0x40000) == 0) {
		return (char*) t;
	}
	if (pick != 0 && *(unsigned char*) (pick + 2) > 1 && *(unsigned char*) (pick + 2) < 10) {
		return pick;
	}
	return 0;
}
