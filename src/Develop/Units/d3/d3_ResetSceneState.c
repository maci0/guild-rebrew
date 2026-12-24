#include "Develop/Units/d3/d3_object.h"

typedef struct ResetState {
	unsigned char padding[0xfc];
	unsigned int field_fc;
	unsigned int field_100;
} ResetState;

typedef struct ResetOwner {
	unsigned char padding[0x1ec];
	ResetState* state;
} ResetOwner;

extern void* g_633448;
extern unsigned char g_633b14;
extern unsigned int g_fb925c;
extern unsigned int g_fb9220;

/* ADDRESS: GOLD 0x0043e1b0 */
/* ADDRESS: GOLDDE 0x0043e1b0 */
void d3_ResetSceneState(char increment)
{
	if (increment != 0) {
		++d3_CurrentTick;
	}
	g_633b14 = 0;
	((ResetOwner*) g_633448)->state->field_100 = 0;
	((ResetOwner*) g_633448)->state->field_fc = 0;
	g_fb925c = 0;
	g_fb9220 = 0;
}
