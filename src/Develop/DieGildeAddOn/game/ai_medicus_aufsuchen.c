#include <string.h>

int gm_CheckPrivilege(int a1, char* a2, int a3);

int gm_CheckPrivilege(int a1, char* a2, int a3);

/* ADDRESS: GOLDTL 0x00498f50 */
/* ADDRESS: GOLDDE 0x00487990 */
int ai_StartMedicusAufsuchen(int busy, char* name)
{
	int buf[0x88];

	if (busy != 0)
		return 0;
	memset(buf, 0, sizeof(buf));
	buf[0] = 1;
	return gm_CheckPrivilege(2, name, (int) buf) == 2 ? 0x16 : 0;
}

/* ADDRESS: GOLDTL 0x00498fb0 */
/* ADDRESS: GOLDDE 0x004879f0 */
int ai_RunMedicusAufsuchen(char* name)
{
	int buf[0x88];

	memset(buf, 0, sizeof(buf));
	buf[0] = 1;
	return gm_CheckPrivilege(2, name, (int) buf) == 2 ? 0x16 : 0;
}
