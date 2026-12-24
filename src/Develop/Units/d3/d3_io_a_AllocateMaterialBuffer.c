/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

extern const char str_space[];
char str_d3_io_a_AGIMaterialBuffer[] = "d3_io_a:AGIMaterialBuffer";

char* strtok(char* s, const char* delim);
int atoi(const char* s);
void* m_alloc(int size, char* tag);

/* ADDRESS: GOLD 0x0044eb20 */
/* ADDRESS: GOLDTL 0x0044d390 */
/* ADDRESS: GOLDDETL 0x00443140 */
/* ADDRESS: GOLDDE 0x0044eb10 */
void d3_io_a_AllocateMaterialBuffer(int unused, char* s)
{
	int n;

	n = atoi(strtok(0, str_space));
	*(int*) (s + 0xc) = n;
	*(int*) (s + 8) = 0;
	if (n > 0) {
		*(void**) (s + 0x10) = m_alloc(n * 0xe0, str_d3_io_a_AGIMaterialBuffer);
	}
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
