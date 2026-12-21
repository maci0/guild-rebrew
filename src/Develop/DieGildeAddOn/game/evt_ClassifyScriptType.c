/* clang-format off */
#include <string.h>
/* clang-format on */

/* Classifies a script type keyword (up to the first blank or ')'). */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/script_value_types.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x00426490 */
/* ADDRESS: GOLDDETL 0x00420f60 */
/* ADDRESS: GOLDDE 0x00427c70 */
int evt_ClassifyScriptType(const char* s)
{
	char* p;
	int type;
	char buf[0x200];

	strcpy(buf, s);
	p = strchr(buf, ' ');
	if (p == 0) {
		p = strchr(buf, ')');
	}
	if (p != 0) {
		*p = 0;
	}
	if (strcmp(buf, "int") == 0) {
		type = evt_TYPE_INT;
	}
	else if (strcmp(buf, "float") == 0) {
		type = evt_TYPE_FLOAT;
	}
	else if (strcmp(buf, "void") == 0) {
		type = evt_TYPE_VOID;
	}
	else if (strcmp(buf, "string") == 0) {
		type = evt_TYPE_STRING;
	}
	else if (strcmp(buf, "{") == 0) {
		type = evt_TYPE_BLOCK_BEGIN;
	}
	else if (strcmp(buf, "}") == 0) {
		type = evt_TYPE_BLOCK_END;
	}
	else if (strcmp(buf, "byte") == 0 || strcmp(buf, "char") == 0) {
		type = evt_TYPE_BYTE;
	}
	else {
		type = evt_TYPE_UNKNOWN;
	}
	return type;
}
