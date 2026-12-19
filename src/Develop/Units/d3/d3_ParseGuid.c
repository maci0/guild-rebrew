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

/* ADDRESS: GOLDTL 0x0041b3a0 */
/* ADDRESS: GOLDDETL 0x004190e0 */
char d3_ParseGuid(const char* str, Guid* out_guid)
{
	int d1;
	int d2;
	int d3;
	int b[8];
	int n;
	char ok;

	ok = 0;
	if (str != 0 && *str != 0 && out_guid != 0) {
		n = sscanf(
			str,
			"%08x-%04x-%04x-%02x%02x%02x%02x%02x%02x%02x%02x",
			&d1,
			&d2,
			&d3,
			&b[0],
			&b[1],
			&b[2],
			&b[3],
			&b[4],
			&b[5],
			&b[6],
			&b[7]
		);
		out_guid->d1 = d1;
		out_guid->d2 = d2;
		out_guid->d3 = d3;
		out_guid->d4[0] = b[0];
		out_guid->d4[1] = b[1];
		out_guid->d4[2] = b[2];
		out_guid->d4[3] = b[3];
		out_guid->d4[4] = b[4];
		out_guid->d4[5] = b[5];
		ok = n == 11;
		out_guid->d4[6] = b[6];
		out_guid->d4[7] = b[7];
	}
	return ok;
}
#endif
