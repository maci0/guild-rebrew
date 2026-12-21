/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdlib.h>
#include <string.h>
/* clang-format on */

typedef int (*D3_EVENT_HANDLER_FN)(char*, int, char*);

#ifdef REBREW_GOLD
int vfs_ReadDword(void* a, void* b);
#else
int vfs_ReadDwordTL(void* stream, void* dst);
#endif
char* vfs_ReadCString(void* stream, char* text);

void d3_SetNodePosition(char*, float*);

/* ADDRESS: GOLD 0x005fc6b4 */
/* ADDRESS: GOLDTL 0x0067b624 */
char str_d3_io_a_AGIPointBuffer[] = "d3_io_a:AGIPointBuffer";

/* ADDRESS: GOLD 0x0043e970 */
/* ADDRESS: GOLDTL 0x0043b7b0 */
/* ADDRESS: GOLDDETL 0x00434560 */
/* ADDRESS: GOLDDE 0x0043e970 */
void d3_ReadObjectEvents(void* r, char* o)
{
	int n;
	char val[0x100];
	char name[0x100];
	int i;
	int id;

#ifdef REBREW_GOLD
	vfs_ReadDword(r, &n);
#else
	vfs_ReadDwordTL(r, &n);
#endif
	for (i = 0; i < n; i++) {
		vfs_ReadCString(r, name);
		id = d3_FindSceneEventId(name);
		vfs_ReadCString(r, val);
		if (o != 0) {
			d3_SetObjectEvent(o, id, (*(D3_EVENT_HANDLER_FN*) &d3e_EventHandlerResolver)(o, id, val), val);
		}
	}
}

/* ADDRESS: GOLD 0x0044ece0 */
/* ADDRESS: GOLDTL 0x0044d5a0 */
/* ADDRESS: GOLDDETL 0x00443330 */
/* ADDRESS: GOLDDE 0x0044ed00 */
void d3_InitAGIPointBuffer(int unused, char* s)
{
	int n;

	n = atoi(strtok(0, " "));
	*(int*) (s + 0x24) = n;
	if (n > 0 && *(void**) (s + 0x30) == 0) {
		*(int*) (s + 0x28) = 0;
		*(int*) (s + 0x2c) = 0;
		*(void**) (s + 0x30) = m_alloc(0x60000, str_d3_io_a_AGIPointBuffer);
	}
}

/* ADDRESS: GOLD 0x00455a10 */
/* ADDRESS: GOLDTL 0x004526d0 */
/* ADDRESS: GOLDDETL 0x00447f80 */
/* ADDRESS: GOLDDE 0x00455a20 */
void d3_SetEffectPosition(char* p, float* position)
{
	if (p == 0) {
		return;
	}
	d3_SetNodePosition(p + 0xe8, position);
}
