


#include <string.h>
#include "Develop/DieGildeAddOn/game/cutscene.h"
extern char cut_Cutscenes[];

char* __cdecl cut_FindCutsceneById(int);

/* ADDRESS: GOLDDE 0x004d3360 */
void __cdecl cut_FreeCutscene(int a1)
{
	char* p;

	p = cut_FindCutsceneById(a1);
	if (p != 0) {
		memset(p, 0, 0x114);
		*(int*) p = -1;
	}
}

#ifndef REBREW_GOLD
void __cdecl cut_FreeAllCutscenes(void)
{
	int a;

	for (a = (int) cut_Cutscenes; a < ((int) cut_Cutscenes + 0x6780); a += 0x114) {
		if (*(int*) a != -1) {
			cut_FreeCutscene(*(int*) a);
		}
	}
}

#endif

/* ADDRESS: GOLDDE 0x004d3390 */
int __cdecl cut_AddParticipant(int id, int v)
{
	char* p;
	int i;

	p = cut_FindCutsceneById(id);
	if (p != 0) {
		for (i = 0; i < *(unsigned char*) (p + 0x30); i++) {
			if (*(int*) (p + 0x34 + i * 4) == v) {
				return 0;
			}
		}
		if (*(unsigned char*) (p + 0x30) < 0x10) {
			*(int*) (p + 0x34 + *(unsigned char*) (p + 0x30) * 4) = v;
			p[0x30]++;
			return 1;
		}
	}
	return 0;
}


#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDE 0x004d33f0 */
int __cdecl cut_RemoveParticipant(int a, int b)
{
	unsigned char* s;
	int i;

	s = (unsigned char*) cut_FindCutsceneById(a);
	if (s == 0)
		return 0;
	for (i = 0; i < s[0x30]; i++) {
		if (*(int*) (s + 0x34 + i * 4) == b) {
			*(int*) (s + 0x34 + i * 4) = -1;
			break;
		}
	}
	if (cut_ActiveCutscene != 0 && *cut_ActiveCutscene == a) {
		for (i = 0; i < 16; i++) {
			if (*(int*) (cut_ParticipantSlots + i * 0x35c + 0x10) == b) {
				*(int*) (cut_ParticipantSlots + i * 0x35c + 0x10) = -1;
				break;
			}
		}
	}
	return 1;
}
