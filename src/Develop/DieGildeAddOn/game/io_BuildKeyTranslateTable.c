/* clang-format off */
#include <windows.h>
/* clang-format on */

extern unsigned short io_KeyTranslateTable[];

/* ADDRESS: GOLDDETL 0x004101f0 */
/* ADDRESS: GOLDDE 0x004104e0 */
int io_BuildKeyTranslateTable(void)
{
	int i;
	int k;

	for (i = 0; i < 0x100; i++) {
		k = VkKeyScanA((CHAR) i);
		if (k != -1) {
			if ((k & 0xff00) == 0x600) {
				k = (k & 0xff) | 0x400;
			}
			io_KeyTranslateTable[i] = (((MapVirtualKeyA(k & 0xff, 0) ^ k) & 0xff) ^ k);
		}
		else {
			io_KeyTranslateTable[i] = 0xffff;
		}
	}
	return 1;
}
