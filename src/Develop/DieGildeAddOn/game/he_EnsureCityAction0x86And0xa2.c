extern char* gm_CityEntity;

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

/* SIZE 0xf8 */
struct msg {
	int f0;
	char b4;
	char pad[3];
	int f8;
	int fc;
	char pad2[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad3[0x21];
	char b58;
	char pad4[3];
	char b5c;
	char pad5[0x9b];
};

/* clang-format off */
#include <string.h>
/* clang-format on */

char* he_StartHandlungSearch(int, int, int, ...);
void cm_SendCopyEntityData(struct msg*);

/* ADDRESS: GOLDDETL 0x0052d890 */
/* ADDRESS: GOLDDE 0x0053f270 */
void he_EnsureCityAction0x86And0xa2(void)
{
	struct msg m;

	if (he_StartHandlungSearch(1, 0, 0x86) == 0) {
		memset(&m, 0, sizeof(m));
		m.b4 = 0x86;
		m.f8 = *(int*) (gm_CityEntity + 4);
		m.fc = -1;
		m.b36 = 2;
		m.pos = gm_GameTime;
		cm_SendCopyEntityData(&m);
	}
	if (he_StartHandlungSearch(1, 0, 0xa2) == 0) {
		memset(&m, 0, sizeof(m));
		m.b4 = 0xa2;
		m.f8 = *(int*) (gm_CityEntity + 4);
		m.fc = -1;
		m.b36 = 2;
		m.pos = gm_GameTime;
		cm_SendCopyEntityData(&m);
	}
}
