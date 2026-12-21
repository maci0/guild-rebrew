#include <string.h>

/* ADDRESS: GOLDTL 0x0042b790 */
/* ADDRESS: GOLDDETL 0x00425720 */
/* ADDRESS: GOLDDE 0x0042c430 */
char* txt_SkipLeadingSpaces(char* s)
{
	unsigned int i;

	for (i = 0; i < strlen(s);) {
		if (s[i++] != ' ') {
			break;
		}
	}
	if (i == strlen(s)) {
		return 0;
	}
	return s + i - 1;
}
