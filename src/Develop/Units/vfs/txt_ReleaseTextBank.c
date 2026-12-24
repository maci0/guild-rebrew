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
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
#endif
