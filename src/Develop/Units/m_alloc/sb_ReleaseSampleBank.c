#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern int MemUsed;
extern char* sb_BankListHead;
extern char sb_LogBuffer[];
extern char str_Unloading_Samplebank_s_MemUsed_before_unloading[]; /* Unloading Samplebank %s ... MemUsed before unloading %d bytes. */
extern char str_Finished_unloading_Samplebank_s_MemUsed_after_un[]; /* Finished unloading Samplebank %s ... MemUsed after unloading %d bytes. */

char* sb_FindVoiceBySample(int, int*);
void sb_StopVoice(char*, int);

#if defined(REBREW_GOLDDE)
#include <stdio.h>
#define sb_LogBuffer ((char*)0x014709e0)
#define str_Unloading_Samplebank_s_MemUsed_before_unloading ((char*)0x00623d88)
#define str_Finished_unloading_Samplebank_s_MemUsed_after_un ((char*)0x00623d40)
#define sprintf sprintf
#endif

/* ADDRESS: GOLDTL 0x004230e0 */
/* ADDRESS: GOLDDE 0x0041fe90 */
int sb_ReleaseSampleBank(char* a0)
{
	int i;
	char* bank;
	char* prev;
	char* name;
	char* s;

	int r;
	int left;
	int v;
	char* data;

	r = 0;
	prev = 0;
	if (sb_WaveDriver == 0) {
		return 1;
	}
	if (MemUsed == 0 || a0 == 0) {
		r = -1;
		goto done;
	}
	bank = sb_BankListHead;
	if (bank == 0) {
		goto done;
	}
	do {
		if (bank == a0) {
			goto found;
		}
		prev = bank;
		bank = *(char**) (bank + 0x13c);
	} while (bank != 0);
	goto done;
found:
	left = --(*(int*) (bank + 0x140));
	if (left > 0) {
		goto done;
	}
	if (prev != 0) {
		*(char**) (prev + 0x13c) = *(char**) (bank + 0x13c);
	}
	else {
		sb_BankListHead = *(char**) (bank + 0x13c);
	}
	name = a0 + 0x32;
	sprintf(sb_LogBuffer, str_Unloading_Samplebank_s_MemUsed_before_unloading, name, MemUsed);
	i = 0;
	if (*(int*) (bank + 0x134) > 0) {
		do {
			data = *(char**) (*(char**) (bank + 0x138) + i * 0x40 + 0x38);
			prev = *(char**) (bank + 0x138) + i * 0x40;
			if (data != 0) {
				v = 0;
				s = sb_FindVoiceBySample(prev, &v);
				while (s != 0) {
					sb_StopVoice(s, 0);
					*(int*) (s + 4) = 0;
					s = sb_FindVoiceBySample(*(char**) (bank + 0x138) + i * 0x40 + (v++, 0), &v);
				}
				if (*(*(char**) (bank + 0x138) + i * 0x40 + 0x36) == 1) {
					MemUsed += -12 - *(int*) (*(char**) (*(char**) (bank + 0x138) + i * 0x40 + 0x38) + 4);
				}
				else {
					MemUsed += -12 - *(int*) (*(char**) (*(char**) (bank + 0x138) + i * 0x40 + 0x38) + 8);
				}
				m_FreeTracked(*(char**) (*(char**) (bank + 0x138) + i * 0x40 + 0x38));
				*(char**) (*(char**) (bank + 0x138) + i * 0x40 + 0x38) = 0;
				*(char**) (*(char**) (bank + 0x138) + i * 0x40 + 0x38) = 0;
			}
			i++;
		} while (i < *(int*) (bank + 0x134));
	}
	MemUsed -= 0x144 + *(int*) (bank + 0x134) * 0x40;
	sprintf(sb_LogBuffer, str_Finished_unloading_Samplebank_s_MemUsed_after_un, name, MemUsed);
	m_FreeTracked(bank);
done:
	return r;
}
