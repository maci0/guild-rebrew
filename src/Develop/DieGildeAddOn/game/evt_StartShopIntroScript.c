#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char str_slocations_s_Einkauf_s_esc[];
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "game_data.h"
extern int evt_ShopIntroScriptId;
extern void* vfs_RootDir;
extern char evt_ScriptPath[];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
int __cdecl gm_FindBuildingOwner(void*);
int __cdecl gm_CheckEntityType(void*);
int __cdecl sprintf(char*, char*, ...);
typedef struct VFS_FILE VFS_FILE;
typedef struct VFS_DIR VFS_DIR;
VFS_FILE* __cdecl vfs_LookupPath(char*, VFS_DIR*, VFS_DIR**);
int __cdecl evt_LoadScript(char*);
int __cdecl evt_FindScriptById(int);
void __cdecl evt_RequestScriptExit(int);
void __cdecl evt_CallScriptFunction(int, int, int, int);
typedef struct Player Player;
/* ADDRESS: GOLDTL 0x00515c60 */
/* ADDRESS: GOLDDE 0x005006d0 */
void __cdecl evt_StartShopIntroScript(Player* building, OBJECT_INSTANCE* visitor)
{
	int zv[2];
	char v7[48];
	char path[260];
	int v9;
	int v8;
	int v3;
	int* p;
	int r;

	zv[0] = 0;
	v9 = 0;
	v8 = 0;
	v3 = gm_FindBuildingOwner(building);
	p = (int*) ch_ContextCharacters;
loop:
	if (v9) {
		goto found;
	}
	v8 = *p;
	if (v8 && v8 == v3) {
		v9 = v8;
	}
	p++;
	if ((int) p < (int) (ch_ContextCharacters + 32)) {
		goto loop;
	}
	if (!v9) {
		return;
	}
found:
	if (*(unsigned char*) (v9 + 8) <= 1) {
		return;
	}
	if (visitor && *(int*) (*(int*) (v9 + 0x184) + 0x30) != visitor->entity_id.s32) {
		return;
	}
	if (gm_CheckEntityType(building)) {
		v3 = (int) &((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*(unsigned char*) building];
		goto fmt;
	}
	else {
		v3 = (int) ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[visitor->type.u16]);
		if (!v3) {
			v3 = zv[0];
fmt:
			v3++;
			sprintf(path, (char*) &str_slocations_s_Einkauf_s_esc, evt_ScriptPath, v3, v3);
		}
		else {
			v3++;
			sprintf(path, (char*) &str_slocations_s_Einkauf_s_esc, evt_ScriptPath, v3, v3);
		}
	}
	r = (int) vfs_LookupPath(path, vfs_RootDir, (VFS_DIR**) &zv[1]);
	if (!r) {
		return;
	}
	sprintf(v7, str_sp_fmt_i, *(int*) (v8 + 4));
	r = evt_LoadScript(path);
	if (r) {
		v3 = *(int*) (*(int*) (v8 + 0x184) + 0x28);
		if (v3 != -1) {
			v3 = evt_FindScriptById(v3);
			if (v3) {
				evt_RequestScriptExit(v3);
			}
		}
		evt_CallScriptFunction(r, 2, *(int*) (v8 + 0x184), (int) d3snd_PlayShopFavorGreeting);
		*(int*) (r + 0xc94) = *(int*) (v8 + 0x184);
		*(int*) (*(int*) (v8 + 0x184) + 0x28) = *(int*) (r + 0x100);
		evt_ShopIntroScriptId = *(int*) (r + 0x100);
	}
	else {
		evt_ShopIntroScriptId = -1;
	}
}
