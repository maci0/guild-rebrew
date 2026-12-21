/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_training_rows.h"
/* clang-format on */

/* SIZE 0x40 */

/* ADDRESS: GOLDDETL 0x005a8c50 */
/* ADDRESS: GOLDDE 0x005bae10 */
void d2_ResetTrainingRows(void)
{
	int i;
	int j;
	D2_TRAINING_ROW* r;

	for (i = 0; i < 32; i++) {
		r = d2_TrainingRows + i;
		r->entity = 0;
		r->portrait_element = -1;
		r->row_element = -1;
		r->window = -1;
		for (j = 0; j < 6; j++) {
			r->item[j].button = -1;
			r->item[j].objekt_id = 0;
		}
	}
}
