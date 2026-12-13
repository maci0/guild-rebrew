#include "Develop/Units/Msx/msx.h"

/* SIZE 0x30 */
typedef struct {
	int a;
	int key;
	char pad[0x28];
} VOICE_ENTRY;

#include "Develop/client_types.h"
extern char* sb_Voices;
#include "Develop/DieGildeAddOn/game/game_data.h"


/* ADDRESS: GOLD 0x004262f0 */
/* ADDRESS: GOLDTL 0x00422760 */
/* ADDRESS: GOLDDE 0x0041f5e0 */
VOICE_ENTRY* sb_FindVoiceBySample(int key, int* idx)
{
	VOICE_ENTRY* result = 0;
	VOICE_ENTRY* voices;
	int i;
	int count;

	if (sb_WaveDriver == 0) {
		return &(*(VOICE_ENTRY*)&sb_DummyVoice);
	}
	voices = ((VOICE_ENTRY*)sb_Voices);
	if (voices != 0) {
		count = sb_VoiceCount;
		for (i = *idx; i < count; i++) {
			if (voices[i].key == key) {
				*idx = i;
				result = &voices[i];
				break;
			}
		}
	}
	return result;
}

extern char* sb_BankListHead;

#if defined(REBREW_GOLD)
#define SB_UNUSED_FALLBACK ((char*) 0x01460a60)
#elif defined(REBREW_GOLDDE)
#define SB_UNUSED_FALLBACK ((char*) 0x01470b20)
#else
#define SB_UNUSED_FALLBACK ((char*) 0x014cbc20)
#endif

/* ADDRESS: GOLDTL 0x004227c0 */
/* ADDRESS: GOLDDE 0x0041f640 */
char* sb_FindOldestUnusedSample(void)
{
	char* o;
	char* found;
	char* e;
	char* p;
	int i;
	int n;
	int idx;

	o = sb_BankListHead;
	found = 0;
	if (sb_WaveDriver == 0) {
		return SB_UNUSED_FALLBACK;
	}
	while (o != 0) {
		i = 0;
		if (found == 0 && *(int*) (o + 0x134) > 0) {
			e = (char*) (*(int*) (o + 0x138) + 0x38);
			do {
				if (*(int*) e != 0) {
					found = (char*) (*(int*) (o + 0x138) + i * 0x40);
					break;
				}
				i++;
				e += 0x40;
			} while (i < *(int*) (o + 0x134));
		}
		n = *(int*) (o + 0x134);
		if (i < n) {
			e = (char*) (*(int*) (o + 0x138) + i * 0x40);
			n -= i;
			do {
				if (*(int*) (found + 0x3c) > *(int*) (e + 0x3c) && *(int*) (e + 0x38) != 0) {
					found = e;
				}
				e += 0x40;
				n--;
			} while (n != 0);
		}
		o = *(char**) (o + 0x13c);
	}
	if (found != 0) {
		idx = 0;
		p = (char*) sb_FindVoiceBySample((int) found, &idx);
		if (p != 0) {
			do {
				if (msx_GetSampleStatus(*(int*) p) == 4 || (*(int*) (p + 0x14) | 0x10) != 0) {
					found = 0;
					break;
				}
				*(void**) (p + 4) = 0;
				idx++;
				p = (char*) sb_FindVoiceBySample((int) found, &idx);
			} while (p != 0);
		}
	}
	return found;
}

/* SIZE 0x40 */
typedef struct Sample {
	char pad0[0x36];
	unsigned char kind;
	char pad37;
	int* ptr;
	char pad3c[4];
} Sample;

typedef struct Bank Bank;

/* SIZE 0x144 */
struct Bank {
	char pad0[0x134];
	int count;
	Sample* samples;
	Bank* next;
	int f140;
};

void m_FreeTracked(int);
void sb_StopVoice(void*, int);

#ifndef REBREW_GOLD
#include <stdio.h>
extern char sb_LogBuffer[];
extern char str_Unloading_Samplebank_s_MemUsed_before_unloading[]; /* Unloading Samplebank %s ... MemUsed before unloading %d bytes. */
extern char str_Finished_unloading_Samplebank_s_MemUsed_after_un[]; /* Finished unloading Samplebank %s ... MemUsed after unloading %d bytes. */

#if defined(REBREW_GOLDDE)
#define SB_LOG_BUF ((char*)0x014709e0)
#define STR_UNLOAD_BEFORE ((char*)0x00623d88)
#define STR_UNLOAD_AFTER ((char*)0x00623d40)
#else
#define SB_LOG_BUF sb_LogBuffer
#define STR_UNLOAD_BEFORE str_Unloading_Samplebank_s_MemUsed_before_unloading
#define STR_UNLOAD_AFTER str_Finished_unloading_Samplebank_s_MemUsed_after_un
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
	sprintf(SB_LOG_BUF, STR_UNLOAD_BEFORE, name, MemUsed);
	i = 0;
	if (*(int*) (bank + 0x134) > 0) {
		do {
			data = *(char**) (*(char**) (bank + 0x138) + i * 0x40 + 0x38);
			prev = *(char**) (bank + 0x138) + i * 0x40;
			if (data != 0) {
				v = 0;
				s = (char*) sb_FindVoiceBySample((int) prev, &v);
				while (s != 0) {
					sb_StopVoice(s, 0);
					*(int*) (s + 4) = 0;
					s = (char*) sb_FindVoiceBySample((int) (*(char**) (bank + 0x138) + i * 0x40 + (v++, 0)), &v);
				}
				if (*(*(char**) (bank + 0x138) + i * 0x40 + 0x36) == 1) {
					MemUsed += -12 - *(int*) (*(char**) (*(char**) (bank + 0x138) + i * 0x40 + 0x38) + 4);
				}
				else {
					MemUsed += -12 - *(int*) (*(char**) (*(char**) (bank + 0x138) + i * 0x40 + 0x38) + 8);
				}
				m_FreeTracked((int) *(char**) (*(char**) (bank + 0x138) + i * 0x40 + 0x38));
				*(char**) (*(char**) (bank + 0x138) + i * 0x40 + 0x38) = 0;
				*(char**) (*(char**) (bank + 0x138) + i * 0x40 + 0x38) = 0;
			}
			i++;
		} while (i < *(int*) (bank + 0x134));
	}
	MemUsed -= 0x144 + *(int*) (bank + 0x134) * 0x40;
	sprintf(SB_LOG_BUF, STR_UNLOAD_AFTER, name, MemUsed);
	m_FreeTracked((int) bank);
done:
	return r;
}
#endif

/* ADDRESS: GOLDTL 0x004232f0 */
/* ADDRESS: GOLDDE 0x004200a0 */
void snd_ReleaseAllSampleBanks(void)
{
	Bank* bank;
	Sample* smp;
	char* p;
	int i;
	int idx;

	if (sb_WaveDriver == 0) {
		return;
	}
	if (MemUsed == 0) {
		return;
	}
	bank = (Bank*) sb_BankListHead;
	while (bank != 0) {
		bank->f140 = 0;
		i = 0;
		if (bank->count > 0) {
			do {
				smp = &bank->samples[i];
				if (smp->ptr != 0) {
					idx = 0;
					p = (char*) sb_FindVoiceBySample((int) smp, &idx);
					while (p != 0) {
						sb_StopVoice(p, 0);
						idx++;
						*(int*) (p + 4) = 0;
						p = (char*) sb_FindVoiceBySample((int) &bank->samples[i], &idx);
					}
					if (bank->samples[i].kind == 1) {
						MemUsed += -12 - *(int*) ((char*) bank->samples[i].ptr + 4);
					} else {
						MemUsed += -12 - *(int*) ((char*) bank->samples[i].ptr + 8);
					}
					m_FreeTracked((int) bank->samples[i].ptr);
					bank->samples[i].ptr = 0;
					bank->samples[i].ptr = 0;
				}
				i++;
			} while (i < bank->count);
		}
		p = (char*) bank->next;
		MemUsed += -0x144 - bank->count * 0x40;
		m_FreeTracked((int) bank);
		bank = (Bank*) p;
	}
	sb_BankListHead = 0;
}
