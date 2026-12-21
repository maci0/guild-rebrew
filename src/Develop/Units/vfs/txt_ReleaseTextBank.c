/* clang-format off */
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */
extern int txt_TextBankBuffers[];

int m_FreeTracked(int);

/* ADDRESS: GOLDDETL 0x00427610 */
/* ADDRESS: GOLDDE 0x0042e320 */
void txt_ReleaseTextBank(int bankName)
{
	int i;
	int x;
	i = txt_FindTextBank(bankName);
	if (i == -1) {
		return;
	}
	x = txt_TextBankBuffers[i * 29];
	m_FreeTracked(x);
	txt_TextBankBuffers[i * 29] = 0;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_1052c50[4498744];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_1052c54[12];
unsigned char _dpad_1052c64[380];
unsigned char _dpad_1052de4[28];
unsigned char _dpad_1052e01[255];
unsigned char _dpad_1052f01[255];
unsigned char _dpad_1053002[1474558];
unsigned char _dpad_11bb004[73724];
unsigned char _dpad_1334fb0[80];
unsigned char _dpad_1335001[287];
unsigned char _dpad_1335121[1474559];
unsigned char _dpad_149d122[102];
#endif
