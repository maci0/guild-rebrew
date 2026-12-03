extern int sb_WaveDriver;
extern char* sb_BankListHead;

char* __cdecl sb_FindVoiceBySample(int key, int* idx);
int __cdecl msx_GetSampleStatus(int a1);

#if defined(REBREW_GOLD)
#define SB_UNUSED_FALLBACK ((char*) 0x01460a60)
#elif defined(REBREW_GOLDDE)
#define SB_UNUSED_FALLBACK ((char*) 0x01470b20)
#else
#define SB_UNUSED_FALLBACK ((char*) 0x014cbc20)
#endif

/* ADDRESS: GOLDTL 0x004227c0 */
/* ADDRESS: GOLDDE 0x0041f640 */
char* __cdecl sb_FindOldestUnusedSample(void)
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
		p = sb_FindVoiceBySample((int) found, &idx);
		if (p != 0) {
			do {
				if (msx_GetSampleStatus(*(int*) p) == 4 || (*(int*) (p + 0x14) | 0x10) != 0) {
					found = 0;
					break;
				}
				idx++;
				*(void**) (p + 4) = 0;
				p = sb_FindVoiceBySample((int) found, &idx);
			} while (p != 0);
		}
	}
	return found;
}
