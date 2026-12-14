#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
typedef int (* D3_EVENT_HANDLER_FN)(char*, int, char*);

extern int d3e_EventHandlerResolver;

#ifdef REBREW_GOLD
int vfs_ReadDword(void* a, void* b);
#else
int vfs_ReadDwordTL(void* stream, void* dst);
#endif
char* vfs_ReadCString(void* stream, char* text);

/* ADDRESS: GOLD 0x0043e970 */
/* ADDRESS: GOLDTL 0x0043b7b0 */
/* ADDRESS: GOLDDE 0x00434560 */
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
			d3_SetObjectEvent(o, id, (*(D3_EVENT_HANDLER_FN*)&d3e_EventHandlerResolver)(o, id, val), val);
		}
	}
}
