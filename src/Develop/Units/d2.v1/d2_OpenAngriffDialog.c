#include "Develop/Units/d2.v1/client_dialog_helpers.h"



void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

typedef struct
{
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req;
// SIZE 0x50

extern int g_14abad4;

void __cdecl d2_InitPlayerBar(int, int);
void __cdecl d2_RunCityScrollMapDialog(int, Req*, int, void*, int);
void __cdecl d2_RestoreHudAfterDialog(void);
void __cdecl sv_ClearObjectSelection(void);

/* ADDRESS: GOLDDE 0x00592ab0 */
void __cdecl d2_OpenAngriffDialog(int a)
{
	Req req;

	memset(&req, 0, sizeof(req));
	req.size = 0x400;
	req.kind = 7;
	req.c = 0x90010;
	d2_InitPlayerBar(a, 0);
	d2_RunCityScrollMapDialog(1, &req, g_14abad4, (void*) d2_OpenTaschendiebstahlDialog, 0);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
}
