/* Inferred private view: only the index and 56-byte copy extent are known. */
#include "Develop/Units/d2.v1/d2_gui.h"
struct DATENSATZ_KOPIE {
	int index;
	unsigned char unbekannt_04[52];
};

extern int d2_DealSummaryDirty;

/* ADDRESS: GOLDTL 0x00586bd0 */
/* ADDRESS: GOLDDE 0x0056c890 */
int __cdecl d2_OnKanoneSlotUpdate(struct DATENSATZ_KOPIE* datensatz)
{
	if (datensatz == 0) {
		return 0;
	}
	if (datensatz->index < 0 || datensatz->index >= 3) {
		return 0;
	}
	((struct DATENSATZ_KOPIE*) d2_KanoneHitTable)[datensatz->index] = *datensatz;
	d2_DealSummaryDirty = 1;
	return 1;
}
