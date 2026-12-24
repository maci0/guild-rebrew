/* clang-format off */
#include <string.h>
/* clang-format on */

__declspec(dllimport) int __stdcall RegSetValueExA(int, int, int, int, char*, int);

/* ADDRESS: GOLD 0x004104b0 */
/* ADDRESS: GOLDTL 0x00411520 */
/* ADDRESS: GOLDDETL 0x004101c0 */
/* ADDRESS: GOLDDE 0x004104b0 */
void io_WriteRegistryString(int key, int name, char* text)
{
	RegSetValueExA(key, name, 0, 1, text, strlen(text) + 1);
}
