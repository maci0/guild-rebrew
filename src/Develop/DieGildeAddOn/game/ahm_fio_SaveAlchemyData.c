struct VFS_DIR;
#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/vfs.h"
extern ALCHEMY_PLAYER_PROTOTYPE* ahm_PlayerPrototypes;
extern int ahm_RecipePrototypeCount;
extern ALCHEMY_RECIPE_PROTOTYPE* ahm_RecipePrototypes;
extern struct VFS_DIR* vfs_RootDir;
unsigned int __cdecl vfs_fwrite(void* buf, int size, int count, char* stream);

/* ADDRESS: GOLDTL 0x004edae0 */
/* ADDRESS: GOLDDE 0x004d9f30 */
int __cdecl ahm_fio_SaveAlchemyData(void)
{
	void* f;
	unsigned int magic;
	int i;


	magic = 0x61486d52;
	f = vfs_Tfopen("/gamedata/ai/alchemy.dfn", str_wb, vfs_RootDir);
	if (f == 0) {
		goto no_file;
	}
	if (vfs_fwrite((char*) &magic, 4, 1, f) <= 0) {
		goto fail;
	}
	if (vfs_fwrite(&ahm_PlayerPrototypeCount, 4, 1, f) <= 0) {
		goto fail;
	}
	for (i = 0; i < ahm_PlayerPrototypeCount; i++) {


		if (vfs_fwrite(&ahm_PlayerPrototypes[i].b, 1, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&ahm_PlayerPrototypes[i].c, 1, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&ahm_PlayerPrototypes[i].d, 1, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&ahm_PlayerPrototypes[i].e, 1, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&ahm_PlayerPrototypes[i].k, 1, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&ahm_PlayerPrototypes[i].f, 4, 1, f) <= 0) {
			goto fail;
		}
	}
	if (vfs_fwrite(&ahm_RecipePrototypeCount, 4, 1, f) <= 0) {
		goto fail;
	}
	for (i = 0; i < ahm_RecipePrototypeCount; i++) {


		if (vfs_fwrite(&ahm_RecipePrototypes[i].key, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&ahm_RecipePrototypes[i].a, 4, 1, f) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&ahm_RecipePrototypes[i].b, 4, 1, f) <= 0) {
			goto fail;
		}
	}
	CloseVfsStream(f);
	return 1;
fail:
	CloseVfsStream(f);
no_file:
	return 0;
}
