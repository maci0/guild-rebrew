#include "Develop/DieGildeAddOn/game/game_data.h"
int __cdecl strtok(int, void*);
int __cdecl atoi(int);

void __cdecl d3_ParseMatScrollX(int unused, char* ctx)
{
	char v;

	v = atoi(strtok(0, str_space));
	*(char*) (*(int*) (ctx + 0x10) + *(int*) (ctx + 8) * 0xe0 + 0xc8) = v;
}
