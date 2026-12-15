/* SIZE 0x228 */
typedef struct {
	char pad0[8];
	char name[0x20];
	char pad28[4];
	int x2c;
	int x30;
	char pad34[4];
	char x38[0x10];
	char x48[0xc];
	char pad54[0x38];
	unsigned short flags;
	char pad8e[0x9e];
	int value;
	char x130[0x40];
	char x170[0x30];
	char pad1a0[8];
	char x1a8[0x40];
	char x1e8[0x40];
} Figure;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
Figure* ch_AllocateCharacterSlot(int);

/* ADDRESS: GOLD 0x0051e780 */
/* ADDRESS: GOLDTL 0x00523710 */
/* ADDRESS: GOLDDE 0x0050c9e0 */
Figure* ls_ReadCharacterRecord(void* stream)
{
	int slot_index_or_saved_value;
	char has_flag_20;
	Figure* figure;

	if (ls_ReadVfsDataChecked(&slot_index_or_saved_value, 4, 1, stream) == 0) {
		return 0;
	}
	figure = ch_AllocateCharacterSlot(slot_index_or_saved_value);
	if (ls_ReadVfsDataChecked(figure->name, 0x20, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&figure->x2c, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&figure->x30, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&figure->flags, 2, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(figure->x170, 0x30, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(figure->x130, 0x40, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(figure->x38, 0x10, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(figure->x48, 0xc, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&has_flag_20, 1, 1, stream) == 0) {
		return 0;
	}
	if (has_flag_20 == 1) {
		figure->flags |= 0x20;
	}
	if (ls_ReadVfsDataChecked(&slot_index_or_saved_value, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_SaveVersion >= 0x10013 && ls_ReadVfsDataChecked(figure->x1a8, 0x40, 1, stream) == 0) {
		return 0;
	}
	if (ls_SaveVersion >= 0x1005a && ls_ReadVfsDataChecked(figure->x1e8, 0x40, 1, stream) == 0) {
		return 0;
	}
	figure->value = slot_index_or_saved_value;
	figure->flags &= 0xdffb;
	return figure;
}
