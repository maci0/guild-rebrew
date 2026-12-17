/* clang-format off */
#include "Develop/Units/d2.v1/d2_file_obj.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_d2_SubRefcount_invalid_refcount[];

/* clang-format off */
#include "Develop/Units/Error/error_message.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00469960 */
/* ADDRESS: GOLDDETL 0x0045d280 */
void d2_SubRefcount(int i)
{
	D2_FILE_OBJ* e;
	int* p;

	e = (D2_FILE_OBJ*) (d2_FileObjTable + i * 0x54);
	if ((e->f_3c == 5 || e->f_3c == 8) && e->f_30 == 0) {
		i = e->f_4c;
	}
	p = (int*) (d2_FileObjTable + i * 0x54 + 0x40);
	if (*p > 0) {
		*p -= 1;
		return;
	}
	ReportClientMessage(str_d2_SubRefcount_invalid_refcount);
}
