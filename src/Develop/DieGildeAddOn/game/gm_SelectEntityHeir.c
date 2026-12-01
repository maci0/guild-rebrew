unsigned short __cdecl gm_RandomMod(int n);
char* __cdecl gm_LookupEntityRecordById(int id);
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
void __cdecl cm_AppendPacketFieldDelta(int a, int b, int off, int* v);
void __cdecl cm_RequestChangeAttribute(void);

/* ADDRESS: GOLD 0x00493e90 */
/* ADDRESS: GOLDTL 0x004934c0 */
/* ADDRESS: GOLDDE 0x00482310 */
char* __cdecl gm_SelectEntityHeir(char* e)
{
	char* pick;
	char* list[5];
	char* t;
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
			if (*(unsigned char*) (t + 8) > 0 && *(unsigned short*) (t + 0xa) > 0xb) {
				list[n] = t;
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
				cm_BeginPacketFieldDelta(t, *(int*) (t + 4));
				cm_AppendPacketFieldDelta(4, 1, 0x5c, &v);
				cm_RequestChangeAttribute();
			}
			for (i = 0; i < 5; i++) {
				t = gm_LookupEntityRecordById(((int*) (e + 0x68))[i]);
				if (t != 0) {
					if (*(int*) (t + 0x60) == *(int*) (e + 4)) {
						k = 1;
					} else if (*(int*) (t + 0x64) == *(int*) (e + 4)) {
						k = 2;
					} else {
						continue;
					}
					cm_BeginPacketFieldDelta(t, *(int*) (t + 4));
					cm_AppendPacketFieldDelta(4, 1, k * 4 + 0x5c, &v);
					cm_RequestChangeAttribute();
				}
			}
		}
		return 0;
	}
	t = gm_LookupEntityRecordById(*(int*) (e + 0x5c));
	if (t != 0 && *(unsigned char*) (t + 8) > 0 && *(unsigned char*) (t + 2) > 1 && *(unsigned char*) (t + 2) < 10 && (*(int*) (t + 0x1c8) & 0x40000) == 0) {
		return t;
	}
	if (pick != 0 && *(unsigned char*) (pick + 2) > 1 && *(unsigned char*) (pick + 2) < 10) {
		return pick;
	}
	return 0;
}
