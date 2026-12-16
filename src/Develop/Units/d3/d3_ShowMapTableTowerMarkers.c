#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef struct {
	char pad[0x40];
	int a;
	int b;
	char pad2[0x2ac];
} MAP_TABLE_MARKER;
/* SIZE 0x2f4 */

extern char gm_TownTable[];
extern char str_dummy_Kartentisch_LINKS_OBEN[];
extern char str_dummy_Kartentisch_RECHTS_UNTEN[];
extern char str_sp_STADTTURM[];
extern char str_sonstiges_wimpel_STADTTURM_baf[];
extern float flt_inv_700;
extern float flt_inv_750;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"

char* d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
char* d3_CreateSceneModelObject(int, float*, char*, char*);
void d3_ApplyObjectAnimation(char*, char*, int);
int main_RunFrameLoop(void*, int);

void d3_ShowMapTableTowerMarkers(void)
{
	float dx;
	float dz;
	float pos[4];
	char* objs[4];
	D3_OBJECT_VIEW_TL* a;
	D3_OBJECT_VIEW_TL* b;
	char* o;
	int i;
	float z;

	pos[0] = 0.0f;
	pos[1] = 0.0f;
	pos[2] = 0.0f;
	pos[3] = 0.0f;
	a = (D3_OBJECT_VIEW_TL*) d3_FindSceneObject(0, 0x140, 0, str_dummy_Kartentisch_LINKS_OBEN);
	b = (D3_OBJECT_VIEW_TL*) d3_FindSceneObject(0, 0x140, 0, str_dummy_Kartentisch_RECHTS_UNTEN);
	if (a == 0 || b == 0) {
		return;
	}
	dx = b->positionX.f32 - a->positionX.f32;
	dz = b->positionZ.f32 - a->positionZ.f32;
	for (i = 0; i < 4; i++) {
		pos[0] = 0.0f;
		pos[1] = 0.0f;
		pos[2] = 0.0f;
		pos[3] = 0.0f;
		pos[0] = a->positionX.f32;
		pos[1] = a->positionY.f32;
		z = a->positionZ.f32;
		pos[0] += ((MAP_TABLE_MARKER*) gm_TownTable)[i].a * flt_inv_700 * dx;
		pos[2] = ((MAP_TABLE_MARKER*) gm_TownTable)[i].b * flt_inv_750 * dz + z;
		o = d3_CreateSceneModelObject(0, pos, ((char*) a) + 0x84, str_sp_STADTTURM);
		o[0x215] |= 1;
		o[0x216] = (o[0x216] & ~2) | 1;
		objs[i] = o;
		d3_ApplyObjectAnimation(o, str_sonstiges_wimpel_STADTTURM_baf, 1);
	}
	while (main_RunFrameLoop(d3_ShowMapTableTowerMarkers, 0x67fff) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	for (i = 0; i < 4; i++) {
		d3_DestroyObject((D3_OBJECT*) (objs[i]));
	}
}
