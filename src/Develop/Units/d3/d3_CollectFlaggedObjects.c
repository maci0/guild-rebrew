// d3_CollectFlaggedObjects — [0xfb9264]=0; d3_VisitSceneObjectsUntilStopped([0x5fb5b0], 0, 0x10, 0x45c9b0, 0).

#include "Develop/DieGildeAddOn/game/game_data.h"
int __cdecl d3_VisitSceneObjectsUntilStopped(int, int, int, int, int);

void __cdecl d3_CollectFlaggedObjects(void)
{
	int self;

	self = d3_ActiveScene;
	*(int*) 0xfb9264 = 0;
	d3_VisitSceneObjectsUntilStopped(self, 0, 0x10, 0x45c9b0, 0);
}
