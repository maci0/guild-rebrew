#include <string.h>
/* ADDRESS: GOLDTL 0x0055d5e0 */
/* ADDRESS: GOLDDETL 0x005437f0 */
/* ADDRESS: GOLD 0x00555410 */
/* ADDRESS: GOLDDE 0x005551c0 */
char he_CollectTransporterDummies(char* name, int* list)
{
	if (strstr(name, "dummy_TRANSPORTER")) {
		list[list[0x20]] = (int) name;
		list[0x20]++;
	}
	return list[0x20] < 0x20;
}
