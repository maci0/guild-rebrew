extern int d3_ActiveScene;
extern char gm_SlotTableKindView[];
void d3_VisitSceneObjects(int scene, int node, int flags, int callback, int context);
char d3_CreatePennantAtFlagDummy(char* e, char* o);
/* ADDRESS: GOLD 0x00528330 */
/* ADDRESS: GOLDDE 0x005282f0 */
void d3_CreateEntityFlagPennant(int param_1)
{
	unsigned short idx;
	char kind;
	int saved;

	if (*(int*) (param_1 + 0x61) != 0) {
		idx = *(unsigned short*) (param_1 + 0x27);
		if (idx != 0xffff) {
			kind = gm_SlotTableKindView[idx * 0x21c];
			if (kind == 6 || kind == 7 || kind == 5) {
				if ((*(unsigned char*) (*(int*) (param_1 + 0x61) + 0x210) & 1) == 0) {
					saved = *(int*) (*(int*) (param_1 + 0x61) + 0x1f0);
					*(int*) (*(int*) (param_1 + 0x61) + 0x1f0) = 0;
					d3_VisitSceneObjects(
						d3_ActiveScene,
						*(int*) (param_1 + 0x61),
						0x100,
						(int) d3_CreatePennantAtFlagDummy,
						param_1
					);
					*(int*) (*(int*) (param_1 + 0x61) + 0x1f0) = saved;
					return;
				}
				d3_VisitSceneObjects(
					d3_ActiveScene,
					*(int*) (param_1 + 0x61),
					0x100,
					(int) d3_CreatePennantAtFlagDummy,
					param_1
				);
			}
		}
	}
}
