/* clang-format off */
#include <stdarg.h>
/* clang-format on */
extern unsigned char g_slot_table[];

/* ADDRESS: GOLDTL 0x00506e70 */
int gm_HasEntityClassOrGrade(unsigned int entity_id, int count, ...)
{
	unsigned char* entity_slot;
	va_list values;
	int value_index;
	int found;

	found = 0;
	entity_slot = g_slot_table + (entity_id & 0xffff) * 0x21c;
	if (count <= -1) {
		return found;
	}
	va_start(values, count);
	for (value_index = 0; value_index < count; value_index++) {
		if (found) {
			break;
		}
		{
			int value;
			value = va_arg(values, int);
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			if (entity_slot[0x166] == value) {
				found = 1;
			}
			else if (entity_slot[0x169] == value) {
				found = 1;
			}
		}
	}
	va_end(values);
	return found;
}
