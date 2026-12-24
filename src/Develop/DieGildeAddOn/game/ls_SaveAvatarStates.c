/* clang-format off */
#include "Develop/DieGildeAddOn/game/gm_preset_character_slot.h"
/* clang-format on */

int vfs_fwrite(void* buf, int size, int count, int stream);

/* ADDRESS: GOLDDETL 0x004db3b0 */
/* ADDRESS: GOLDDE 0x004ed1e0 */
int ls_SaveAvatarStates(int stream)
{
	unsigned int n;
	unsigned int i;

	n = 0x20;
	if (stream == 0) {
		return 0;
	}
	if (!vfs_fwrite(&n, 4, 1, stream)) {
		return 0;
	}
	for (i = 0; i < n; i++) {
		if (!vfs_fwrite((char*) gm_PresetCharacterSlots + i * 244, 4, 1, stream)) {
			return 0;
		}
		if (!vfs_fwrite((char*) gm_PresetCharacterSlots + 0xf2 + i * 244, 1, 1, stream)) {
			return 0;
		}
	}
	return 1;
}
