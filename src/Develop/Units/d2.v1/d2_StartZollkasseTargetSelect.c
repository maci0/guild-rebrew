// SIZE 0x50
#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req;

extern char* g_14abce8;

int __cdecl d2_CheckOwnerBlocked(int);
void __cdecl d2_InitPlayerBar(int, int);
#include "Develop/Units/d2.v1/d2_gui.h"
void __cdecl d2_RunCityScrollMapDialog(int, Req*, char*, void*, int);

/* ADDRESS: GOLDDE 0x005946a0 */
void __cdecl d2_StartZollkasseTargetSelect(int building)
{
	Req req;

	if (d2_CheckOwnerBlocked(building) == 0 && building != 0) {
		req.a = 1;
		req.size = -1;
		req.kind = 6;
		req.c = 0xa0744300;
		req.d = 1;
		req.id = 0x727;
		d2_InitPlayerBar(building, 0);
		d2_RunCityScrollMapDialog(1, &req, g_14abce8, d2_SelectBetriebsPruefungTarget, 0);
		d2_RestoreHudAfterDialog();
		sv_ClearObjectSelection();
	}
}
