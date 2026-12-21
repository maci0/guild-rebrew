/* clang-format off */
#include <string.h>
/* clang-format on */

typedef struct {
	int id;
	int flags;
	float s[3];
	char pad[0x15c];
} Slot170;
/* SIZE 0x170 */

typedef struct {
	char b[14];
} Blob14;
/* SIZE 0xe */

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Slot170_7731b8 gm_CannonTowers[8];
extern pos14_7f4c00 gm_CannonLastUpdateTime;
extern pos14_7f4c00 gm_GameTime;
extern int d2_ActiveCannonUiState[8];

/* ADDRESS: GOLDDETL 0x004dbfc0 */
/* ADDRESS: GOLDDE 0x004eddf0 */
void gm_ResetSlot170Table(void)
{
	int i;

	memset(((Slot170*) gm_CannonTowers), 0, sizeof(Slot170[8]));
	for (i = 0; i < 8; i++) {
		((Slot170*) gm_CannonTowers)[i].id = -1;
		((Slot170*) gm_CannonTowers)[i].s[0] = 1.0f;
		((Slot170*) gm_CannonTowers)[i].s[1] = 1.0f;
		((Slot170*) gm_CannonTowers)[i].s[2] = 1.0f;
	}
	gm_CannonLastUpdateTime = gm_GameTime;
	memset(d2_ActiveCannonUiState, 0, sizeof(d2_ActiveCannonUiState));
	d2_ActiveCannonUiState[0] = -1;
}
