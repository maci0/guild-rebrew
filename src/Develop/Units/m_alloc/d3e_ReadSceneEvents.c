#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
typedef int (*SCENE_EVENT_HANDLER)(char*, int, char*);

extern int d3e_EventHandlerResolver;
#ifdef REBREW_GOLD
int vfs_ReadDword(void* stream, void* dst);
#else
int vfs_ReadDwordTL(void* stream, void* dst);
#endif
char* vfs_ReadCString(void* stream, char* text);

/* ADDRESS: GOLD 0x0043ea10 */
/* ADDRESS: GOLDTL 0x0043b850 */
/* ADDRESS: GOLDDETL 0x00434600 */
void d3e_ReadSceneEvents(void* r)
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
		d3e_RegisterSceneEvent(
			((char*) d3_ActiveScene),
			id,
			(*(SCENE_EVENT_HANDLER*) &d3e_EventHandlerResolver)(((char*) d3_ActiveScene), id, val),
			val
		);
	}
}
