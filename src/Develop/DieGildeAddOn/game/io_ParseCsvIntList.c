#include <stdlib.h>
#include <string.h>

/* ADDRESS: GOLDDETL 0x00501c10 */
/* ADDRESS: GOLDDE 0x00513970 */
int io_ParseCsvIntList(char* s, int* out, int max)
{
	char buf[256];
	int done;
	int n;
	char* c;

	n = 0;
	done = 0;
	c = strchr(s, ',');
	while (n < max) {
		memset(buf, 0, sizeof(buf));
		strncpy(buf, s, c - s);
		out[n] = atoi(buf);
		n++;
		if (done) {
			break;
		}
		s = c + 1;
		c = strchr(s, ',');
		if (c == 0) {
			c = strchr(s, 0);
			done = 1;
		}
	}
	return n;
}
