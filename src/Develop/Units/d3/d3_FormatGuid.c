#if !defined(REBREW_GOLD)
/* clang-format off */
#include <stdio.h>
/* clang-format on */

/* SIZE 0x10 */
typedef struct {
	unsigned long d1;
	unsigned short d2;
	unsigned short d3;
	unsigned char d4[8];
} Guid;

/* ADDRESS: GOLDTL 0x0041b1e0 */
/* ADDRESS: GOLDDETL 0x00418f20 */
char* d3_FormatGuid(Guid* guid, char* out)
{
	char* r;

	r = 0;
	if (guid != 0 && out != 0) {
		sprintf(
			out,
			"%08x-%04x-%04x-%02x%02x%02x%02x%02x%02x%02x%02x",
			guid->d1,
			guid->d2,
			guid->d3,
			guid->d4[0],
			guid->d4[1],
			guid->d4[2],
			guid->d4[3],
			guid->d4[4],
			guid->d4[5],
			guid->d4[6],
			guid->d4[7]
		);
		r = out;
	}
	return r;
}
#endif
