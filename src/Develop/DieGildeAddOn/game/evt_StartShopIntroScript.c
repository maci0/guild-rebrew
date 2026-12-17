#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
extern char str_slocations_s_Einkauf_s_esc[];
#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern int evt_ShopIntroScriptId;
extern void* vfs_RootDir;
extern char evt_ScriptPath[];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
int gm_FindBuildingOwner(void*);
int gm_CheckEntityType(void*);
int sprintf(char*, char*, ...);
typedef struct VFS_FILE VFS_FILE;
typedef struct VFS_DIR VFS_DIR;
VFS_FILE* vfs_LookupPath(char*, VFS_DIR*, VFS_DIR**);
int evt_LoadScript(char*);
int evt_FindScriptById(int);
void evt_RequestScriptExit(int);
void evt_CallScriptFunction(int, int, int, int);
typedef struct Player Player;
/* ADDRESS: GOLD 0x00512520 */
/* ADDRESS: GOLDTL 0x00515c60 */
/* ADDRESS: GOLDDETL 0x005006d0 */
void evt_StartShopIntroScript(Player* building, OBJECT_INSTANCE* visitor)
{
	int zv[2];
	char owner_scene_name[48];
	char path[260];
	int matched_owner;
	int context_character;
	int owner_prototype_or_script;
	int* character_cursor;
	int script_file_or_instance;

	zv[0] = 0;
	matched_owner = 0;
	context_character = 0;
	owner_prototype_or_script = gm_FindBuildingOwner(building);
	character_cursor = (int*) ch_ContextCharacters;
loop:
	if (matched_owner) {
		goto found;
	}
	context_character = *character_cursor;
	if (context_character && context_character == owner_prototype_or_script) {
		matched_owner = context_character;
	}
	character_cursor++;
	if ((int) character_cursor < (int) (ch_ContextCharacters + 32)) {
		goto loop;
	}
	if (!matched_owner) {
		return;
	}
found:
	if (*(unsigned char*) (matched_owner + 8) <= 1) {
		return;
	}
	if (visitor && *(int*) (*(int*) (matched_owner + 0x184) + 0x30) != visitor->entity_id.s32) {
		return;
	}
	if (gm_CheckEntityType(building)) {
		owner_prototype_or_script = (int) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) building];
		goto fmt;
	}
	else {
		owner_prototype_or_script = (int) ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[visitor->type.u16]);
		if (!owner_prototype_or_script) {
			owner_prototype_or_script = zv[0];
		fmt:
			owner_prototype_or_script++;
			sprintf(
				path,
				(char*) &str_slocations_s_Einkauf_s_esc,
				evt_ScriptPath,
				owner_prototype_or_script,
				owner_prototype_or_script
			);
		}
		else {
			owner_prototype_or_script++;
			sprintf(
				path,
				(char*) &str_slocations_s_Einkauf_s_esc,
				evt_ScriptPath,
				owner_prototype_or_script,
				owner_prototype_or_script
			);
		}
	}
	script_file_or_instance = (int) vfs_LookupPath(path, vfs_RootDir, (VFS_DIR**) &zv[1]);
	if (!script_file_or_instance) {
		return;
	}
	sprintf(owner_scene_name, str_sp_fmt_i, *(int*) (context_character + 4));
	script_file_or_instance = evt_LoadScript(path);
	if (script_file_or_instance) {
		owner_prototype_or_script = *(int*) (*(int*) (context_character + 0x184) + 0x28);
		if (owner_prototype_or_script != -1) {
			owner_prototype_or_script = evt_FindScriptById(owner_prototype_or_script);
			if (owner_prototype_or_script) {
				evt_RequestScriptExit(owner_prototype_or_script);
			}
		}
		evt_CallScriptFunction(
			script_file_or_instance,
			2,
			*(int*) (context_character + 0x184),
			(int) d3snd_PlayShopFavorGreeting
		);
		*(int*) (script_file_or_instance + 0xc94) = *(int*) (context_character + 0x184);
		*(int*) (*(int*) (context_character + 0x184) + 0x28) = *(int*) (script_file_or_instance + 0x100);
		evt_ShopIntroScriptId = *(int*) (script_file_or_instance + 0x100);
	}
	else {
		evt_ShopIntroScriptId = -1;
	}
}
