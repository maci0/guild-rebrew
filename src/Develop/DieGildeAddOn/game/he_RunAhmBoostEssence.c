


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"
extern pos14_7f4c00 gm_GameTime;
extern float g_696550[];
extern float g_696540[];

int __cdecl gm_GetSeason(pos14_7f4c00*);
char* __cdecl gm_LookupEntityRecordById(int);
int __cdecl ahm_CheckFlag(char*);
int __cdecl gm_QueryEntities(int, int, int, int, int);
void __cdecl he_NotifyAlchemistEssence(char*, char*, int, int);
float __cdecl ahm_GetEssenceValue(char*, int);
int __cdecl ahm_RequestApplyColorComponent(char*, int, float);
void __cdecl he_AssignActionSlot(char*, int, int, char*);
void __cdecl he_FreeAction(char*);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl gm_GetElapsedMinutes(pos14_7f4c00*, pos14_7f4c00*);

/* ADDRESS: GOLDDE 0x0055c0b0 */
void __cdecl he_RunAhmBoostEssence(char* u)
{
	int k;
	char* h;
	char* o;
	int q;
	int t;
	float f;

	k = gm_GetSeason(&gm_GameTime);
	f = 0.0f;
	h = gm_LookupEntityRecordById(*(int*) (u + 0xac));
	if (h == 0 || ahm_CheckFlag(h) == 0 || (f = ahm_GetEssenceValue(h, *(int*) (u + 0xb0))) <= 0.0f) {
		*(int*) (u + 0x70) = -2;
	}
	if (*(int*) (u + 0x70) != -2 && *(int*) (u + 0x70) != -1) {
		t = (unsigned short) gm_GameTime.b;
		if (!(t >= g_696550[k]) && !(t < g_696540[k])) {
			if (*(int*) (u + 0x70) == 1) {
				q = gm_QueryEntities(*(int*) (*(char**) (h + 0x16c) + 0x5d), 2, 6, 0, 0x24b);
				o = gm_LookupEntityRecordById(*(int*) (u + 0xc));
				if (o != 0) {
					he_NotifyAlchemistEssence(o, h, q, *(int*) (u + 0xb0));
				}
				ahm_RequestApplyColorComponent(h, *(int*) (u + 0xb0), f + *(float*) (u + 0xb4));
				he_AssignActionSlot(0, 0, *(unsigned short*) h, 0);
				he_FreeAction(u);
				return;
			}
			if (ahm_HasActiveLabFeature(*(char**) (h + 0x16c), 0x24b) != 0) {
				*(pos14_7f4c00*) (u + 0xc0) = gm_GameTime;
				gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 0xf, 0);
				return;
			}
			if (*(int*) (u + 0x70) != 0) {
				return;
			}
			*(int*) (u + 0xb8) -= gm_GetElapsedMinutes((pos14_7f4c00*) (u + 0xc0), &gm_GameTime);
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 5, 0);
			*(pos14_7f4c00*) (u + 0xc0) = gm_GameTime;
			if (*(int*) (u + 0xb8) <= 0) {
				*(int*) (u + 0x70) = 1;
			}
			return;
		}
		*(pos14_7f4c00*) (u + 0xc0) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 1, 0, 0);
		return;
	}
	he_FreeAction(u);
}
