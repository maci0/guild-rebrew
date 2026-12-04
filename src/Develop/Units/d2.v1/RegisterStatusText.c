


#include <stdio.h>
#include <string.h>

// SIZE 0xc8
typedef struct {
	char* obj;
	char name[0x40];
	int arg;
	char path[0x80];
} Cache;

#include "Develop/client_types.h"
extern s_7e46c0 d2_StatusTextObjectCache[32];
extern char str_RegisterStatusText_Too_many_Objects_s[];
extern char str_RegisterStatusText_Object_not_found_s[];

char* __cdecl d3_FindSceneObjectByName(char* name, int mode);

/* ADDRESS: GOLDDE 0x0051c1c0 */
char* __cdecl RegisterStatusText(char* name, char* path, int arg)
{
	char buf[256];
	int i;

	for (i = 0; i < 32; i++) {
		if (((Cache*)d2_StatusTextObjectCache)[i].obj != 0 && strcmp(((Cache*)d2_StatusTextObjectCache)[i].name, name) == 0) {
			*(int*) (((Cache*)d2_StatusTextObjectCache)[i].obj + 0x224) = 1;
			return ((Cache*)d2_StatusTextObjectCache)[i].obj;
		}
	}
	for (i = 0; i < 32; i++) {
		if (((Cache*)d2_StatusTextObjectCache)[i].obj == 0) {
			break;
		}
	}
	if (i >= 32) {
		sprintf(buf, str_RegisterStatusText_Too_many_Objects_s, name);
		return 0;
	}
	((Cache*)d2_StatusTextObjectCache)[i].obj = d3_FindSceneObjectByName(name, 2);
	if (((Cache*)d2_StatusTextObjectCache)[i].obj == 0) {
		sprintf(buf, str_RegisterStatusText_Object_not_found_s, name);
		return 0;
	}
	((Cache*)d2_StatusTextObjectCache)[i].arg = arg;
	strncpy(((Cache*)d2_StatusTextObjectCache)[i].path, path, 0x80);
	strncpy(((Cache*)d2_StatusTextObjectCache)[i].name, name, 0x40);
	((Cache*)d2_StatusTextObjectCache)[i].path[0x7f] = 0;
	((Cache*)d2_StatusTextObjectCache)[i].name[0x3f] = 0;
	*(int*) (((Cache*)d2_StatusTextObjectCache)[i].obj + 0x224) = 1;
	return ((Cache*)d2_StatusTextObjectCache)[i].obj;
}
