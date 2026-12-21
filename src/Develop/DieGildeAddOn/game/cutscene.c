#include "Develop/DieGildeAddOn/game/cutscene.h"

#include <string.h>
extern char cut_Cutscenes[];

char* cut_FindCutsceneById(int);

/* ADDRESS: GOLDDETL 0x004d3360 */
/* ADDRESS: GOLDDE 0x004e5180 */
void cut_FreeCutscene(int id)
{
	char* cutscene;

	cutscene = cut_FindCutsceneById(id);
	if (cutscene != 0) {
		memset(cutscene, 0, 0x114);
		*(int*) cutscene = -1;
	}
}

#ifndef REBREW_GOLD
void cut_FreeAllCutscenes(void)
{
	int record_address;

	for (record_address = (int) cut_Cutscenes; record_address < ((int) cut_Cutscenes + 0x6780);
		 record_address += 0x114) {
		if (*(int*) record_address != -1) {
			cut_FreeCutscene(*(int*) record_address);
		}
	}
}

#endif

/* ADDRESS: GOLDDETL 0x004d3390 */
/* ADDRESS: GOLDDE 0x004e51b0 */
int cut_AddParticipant(int id, int v)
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

/* ADDRESS: GOLDDETL 0x004d33f0 */
/* ADDRESS: GOLDDE 0x004e5210 */
int cut_RemoveParticipant(int a, int b)
{
	unsigned char* s;
	int i;

	s = (unsigned char*) cut_FindCutsceneById(a);
	if (s == 0) {
		return 0;
	}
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
