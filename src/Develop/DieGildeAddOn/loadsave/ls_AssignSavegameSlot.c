#include <string.h>

extern char str_AUTOSAVE[];  /* 0x006a33dc */
extern char str_QUICKSAVE[]; /* 0x006a33e8 */

/* Stores a 0x210-byte save record in its slot (0x220 bytes per slot).
 * QUICKSAVE takes slot 1 and AUTOSAVE slot 0; any other name takes `slot`,
 * but slots 0 and 1 only accept their own name. Returns the slot, or -1 when
 * the name does not fit the slot or the slot is in use. */
/* ADDRESS: GOLD 0x005d3b50 */
/* ADDRESS: GOLDTL 0x005e0090 */
/* ADDRESS: GOLDDETL 0x005c15f0 */
int ls_AssignSavegameSlot(int count, char* slots, int slot, char* record)
{
	char* name = record + 9;
	char* entry;
	int r;
	if (_strcmpi(name, str_QUICKSAVE) == 0) {
		slot = 1;
	}
	else if (_strcmpi(name, str_AUTOSAVE) == 0) {
		slot = 0;
	}
	if (slot == 0) {
		r = _strcmpi(name, str_AUTOSAVE);
	}
	else if (slot == 1) {
		r = _strcmpi(name, str_QUICKSAVE);
	}
	else {
		goto skip;
	}
	if (r != 0) {
		slot = -1;
	}
skip:
	if (slot != -1) {
		entry = slots + slot * 0x220;
		if (*(int*) (entry + 8) != -1) {
			return -1;
		}
		entry[0] = (char) slot;
		memcpy(entry + 0x10, record, 0x210);
	}
	return slot;
}
