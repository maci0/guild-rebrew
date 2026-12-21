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
/* ADDRESS: GOLDDE 0x005d3a00 */
int ls_AssignSavegameSlot(int count, unsigned char* slots, int slot, const void* record)
{
	const char* name = (const char*) record + 9;
	unsigned char* entry;
	int index;
	int r;
	if (_strcmpi(name, str_QUICKSAVE) == 0) {
		index = 1;
	}
	else if (_strcmpi(name, str_AUTOSAVE) == 0) {
		index = 0;
	}
	else {
		index = slot;
	}
	if (index == 0) {
		r = _strcmpi(name, str_AUTOSAVE);
	}
	else if (index == 1) {
		r = _strcmpi(name, str_QUICKSAVE);
	}
	else {
		if (index == -1) {
			goto done;
		}
		r = 0;
	}
	if (r != 0) {
		index = -1;
	}
	else {
		if (*(int*) (slots + 8 + index * 0x220) != -1) {
			return -1;
		}
		entry = slots + index * 0x220;
		entry[0] = (unsigned char) index;
		memcpy(entry + 0x10, record, 0x210);
	}
done:
	return index;
}
