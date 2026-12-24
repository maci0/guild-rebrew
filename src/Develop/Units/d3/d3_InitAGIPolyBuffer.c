char d3_AgiPolyBufferTag[] = "d3_io_a:AGIPolyBuffer";

#include "Develop/DieGildeAddOn/game/game_data.h"
extern const char str_space[];

char* strtok(char* s, const char* delim);
int atoi(const char* s);
void* m_alloc(int size, char* tag);

/* ADDRESS: GOLD 0x0044ed30 */
/* ADDRESS: GOLDTL 0x0044d5f0 */
/* ADDRESS: GOLDDETL 0x00443380 */
/* ADDRESS: GOLDDE 0x0044ed50 */
void d3_InitAGIPolyBuffer(int unused, char* s)
{
	int n;

	n = atoi(strtok(0, str_space));
	*(int*) (s + 0x14) = n;
	if (n > 0 && *(void**) (s + 0x20) == 0) {
		*(int*) (s + 0x18) = 0;
		*(int*) (s + 0x1c) = 0;
		*(void**) (s + 0x20) = m_alloc(0xe0000, d3_AgiPolyBufferTag);
	}
}
