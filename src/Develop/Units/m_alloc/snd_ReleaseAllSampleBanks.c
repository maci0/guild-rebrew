extern int MemUsed;
extern int* sb_BankListHead;
extern int sb_WaveDriver;

// SIZE 0x40
typedef struct Sample {
	char pad0[0x36];
	unsigned char kind;
	char pad37;
	int* ptr;
	char pad3c[4];
} Sample;

typedef struct Bank Bank;

// SIZE 0x144
struct Bank {
	char pad0[0x134];
	int count;
	Sample* samples;
	Bank* next;
	int f140;
};

void __cdecl m_FreeTracked(int);
char* __cdecl sb_FindVoiceBySample(int, int*);
void __cdecl sb_StopVoice(void*, int);

#if defined(REBREW_GOLD)
/* Native Gold bank-memory counter. */
#define MemUsed (*(int*) 0x00633194)
#endif

/* ADDRESS: GOLDTL 0x004232f0 */
/* ADDRESS: GOLDDE 0x004200a0 */
void __cdecl snd_ReleaseAllSampleBanks(void)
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
					p = sb_FindVoiceBySample((int) smp, &idx);
					while (p != 0) {
						sb_StopVoice(p, 0);
						idx++;
						*(int*) (p + 4) = 0;
						p = sb_FindVoiceBySample((int) &bank->samples[i], &idx);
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
