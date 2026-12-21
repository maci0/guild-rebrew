#include <string.h>

int gm_CheckPrivilege(int index, char* a2, int a3);

/* ADDRESS: GOLDTL 0x00498f50 */
/* ADDRESS: GOLDDETL 0x00487990 */
/* ADDRESS: GOLDDE 0x00499520 */
int ai_StartMedicusAufsuchen(int busy, char* name)
{
	int buf[0x88];

	if (busy != 0) {
		return 0;
	}
	memset(buf, 0, sizeof(buf));
	buf[0] = 1;
	return gm_CheckPrivilege(2, name, (int) buf) == 2 ? 0x16 : 0;
}

/* ADDRESS: GOLDTL 0x00498fb0 */
/* ADDRESS: GOLDDETL 0x004879f0 */
/* ADDRESS: GOLDDE 0x00499580 */
int ai_RunMedicusAufsuchen(char* name)
{
	int buf[0x88];

	memset(buf, 0, sizeof(buf));
	buf[0] = 1;
	return gm_CheckPrivilege(2, name, (int) buf) == 2 ? 0x16 : 0;
}
