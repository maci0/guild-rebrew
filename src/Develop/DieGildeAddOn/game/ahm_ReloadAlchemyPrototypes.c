#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"

/* ADDRESS: GOLDDE 0x004d9650 */
int __cdecl ahm_ReloadAlchemyPrototypes(int loadFromIni)
{
	if (loadFromIni != 0) {
		if (ahm_LoadAlchemyDataIni() != 0) {
			ahm_ResetAlchemyState(1);
			return ahm_fio_SaveAlchemyData();
		}
		return 0;
	}
	if (ahm_LoadAlchemyData() != 0) {
		ahm_ResetAlchemyState(1);
	}
	return 1;
}
