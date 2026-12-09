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
