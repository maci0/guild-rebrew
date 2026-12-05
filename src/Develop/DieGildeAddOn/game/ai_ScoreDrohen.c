#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

typedef struct Stat0049c800 {
	int v[9];
} Stat0049c800;

extern void gm_GetLawEntry(int a, Stat0049c800* p);
extern int ai_ComputeActionScore(void* a0, void* a1, int a2, int a3, Stat0049c800* p);


/* ADDRESS: GOLDTL 0x0049c800 */
/* ADDRESS: GOLDDE 0x0048b240 */
int ai_ScoreDrohen(int* out1, int* out2, int a2, int a3, int a4, int a5, int a6)
{
	Stat0049c800 st;

	*out1 = 0;
	*out2 = 0;
	gm_GetLawEntry(0x13, &st);
	if (st.v[6] != 0) {
		return ai_ComputeActionScore(out1, out2, a2, a3, &st);
	}
	return ai_ComputeBaseActionScore((float*) out1, (float*) out2, a2, (void*) a3, a4, (void*) a5, (void*) a6);
}
