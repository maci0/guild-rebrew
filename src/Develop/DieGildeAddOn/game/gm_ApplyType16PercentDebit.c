/* g_662a48 is owned (both targets) by src/GOLDTL.gm_HandleDebitPercentMsg.c; g_6640e8 by
   src/GOLDTL.gm_HandleEntityMsg08.c; g_773d75 by src/GOLDTL.he_NotifyFeudEnded.c. */
#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned char gm_ActiveTownIndex;

#include <string.h>

unsigned char* __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_RandomMod(int);
#include "Develop/DieGildeAddOn/game/spiel.h"
int __cdecl cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void __cdecl io_FormatTextBuffer(void*, int, ...);
void __cdecl he_PostEntityMessage(int, int, void*, int, int, void*);
void* __cdecl gm_StartFilteredEntitySearch(int, int, int);
void* __cdecl gm_FindNextFilteredEntity(void);


/* ADDRESS: GOLD 0x004b6bf0 */
/* ADDRESS: GOLDTL 0x004b6dc0 */
/* ADDRESS: GOLDDE 0x004a5050 */
int __cdecl gm_ApplyType16PercentDebit(void* request)
{
	int arr[0xc];
	char buf[0x400];
	int n;
	double d;
	unsigned char* p;
	void* e;
	int i;
	int r;
	unsigned int len;

	i = 0;
	p = gm_LookupEntityRecordById(*(int*) request);
	if (p == 0) {
		return 1;
	}
	e = gm_StartFilteredEntitySearch(1, 5, 0x16);
	if (e != 0) {
		while (e != 0) {
			if (i >= 0xc) {
				break;
			}
			arr[i] = *(int*) ((char*) e + 1);
			i++;
			e = gm_FindNextFilteredEntity();
		}
	}
	if (i == 0) {
		return 0x400;
	}
	{
		gm_StartFilteredEntitySearch(1, 1, arr[gm_RandomMod(i) & 0xffff]);
		n = gm_RandomMod(5) & 0xffff;
		d = (double) n + 2.0;
		n = gm_CalcPersonWealth(*(short*) p);
		r = (int) (((double) n * d) * 0.01);
		io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, r);
		cm_RequestTransferCurrencyNoKill(*(int*) request, -1, gm_ActiveTownIndex, r);
		len = strlen(buf);
		he_PostEntityMessage(*(int*) ((char*) p + 4), *(int*) ((char*) p + 4), buf,
		    0x100 < len, 0x603, 0);
		return 0;
	}
	return 0x400;
}
