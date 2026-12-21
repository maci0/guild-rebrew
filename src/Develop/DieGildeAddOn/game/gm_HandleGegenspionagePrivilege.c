/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void io_FormatTextBuffer(void*, int, ...);

/* ADDRESS: GOLD 0x004f67c0 */
/* ADDRESS: GOLDTL 0x004f8bb0 */
/* ADDRESS: GOLDDETL 0x004e4990 */
/* ADDRESS: GOLDDE 0x004f67c0 */
int gm_HandleGegenspionagePrivilege(char* entity, int* request)
{
	char* target;

	if (*request == 3 || *request == 1) {
		if (entity[2] == 6) {
			io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1db6);
		}
		if (entity[0x166] != 0x13 && entity[0x166] != 0x14 && entity[0x166] != 0x18 && entity[0x166] != 0x1a) {
			return 1;
		}
		if (*(int*) (entity + 0x1c8) & 0x200) {
			return 9;
		}
		if (*request == 3) {
			gm_HandleGegenspionage(entity, request);
		}
		return 2;
	}
	if (*request == 4 || *request == 2) {
		if ((*(int*) (entity + 0x1c8) & 0x100) == 0 || (target = *(char**) ((char*) request + 0x21c)) == 0) {
			return 1;
		}
		if (target[0x166] != 0x13 && target[0x166] != 0x14 && target[0x166] != 0x18 && target[0x166] != 0x1a) {
			return 1;
		}
		if (*request == 4) {
			gm_HandleGegenspionage(entity, request);
			return 10;
		}
		if (entity[2] == 6) {
			io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1db6);
		}
		return 10;
	}
	return 1;
}
