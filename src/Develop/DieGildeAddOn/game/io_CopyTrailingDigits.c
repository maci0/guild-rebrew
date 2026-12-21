#include <ctype.h>
#include <string.h>

/* ADDRESS: GOLDDETL 0x00502600 */
/* ADDRESS: GOLDDE 0x00514360 */
int io_CopyTrailingDigits(char* s, int end, char* out)
{
	int i;

	i = end;
	while (i >= 0 && isdigit(s[i])) {
		i--;
	}
	i++;
	memcpy(out, s + i, end - i + 1);
	out[end - i + 1] = 0;
	return i;
}
