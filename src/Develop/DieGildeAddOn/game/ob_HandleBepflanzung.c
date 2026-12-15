#include <string.h>

#include "Develop/Units/d3/d3_object_view_tl.h"
extern char* d3_CurrentFloor;
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
extern int d2_InfoPanelFormId;
extern int d2_CurrentWindowId;
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern short io_ActiveCursorX;
extern short io_ActiveCursorY;
extern char* d3_ActiveCamera;
extern int io_LeftButtonClicked;
extern int io_RightButtonReleased;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_CurrentElementId;
#include "game_player.h"
extern char gm_ActiveTownIndex;
extern char io_LastKeyScancode;

unsigned short* gm_QueryEntities(int a, int b, int c, int d);
unsigned short* gm_NextEntityQueryMatch(void);
int d2_LoadForm(int a, int b, char* name);
void d2_SetFormVisibility(int a, int b);
void d2_SetForm(int a, int b);
int d2_AddElementToWindow(int a, int b, int c, int d);
void d2_AddToRadioGroup(int a, int b);
int d2_CreateRadioGroup(int a, ...);
int d3_PickFloorPoint(char* a, int b, int c, float d, float* out);
#if defined(REBREW_GOLD)
void d3_TransposeMatrix4x4(int* src, int* dst);
#else
/* LIBRARY d3dx8: ?c_D3DXMatrixTranspose@@YGPAUD3DXMATRIX@@PAU1@PBU1@@Z at
 * GOLDTL 0x5ebbbf / GOLDDE 0x5cc0c5, reached via the preceding IAT thunk
 * (0x5ebbb9 / 0x5cc0bf). Not an import; do not rename to a game symbol. */
#define D3DXMatrixTranspose(out, in) c_D3DXMatrixTranspose(out, in)
float* __stdcall c_D3DXMatrixTranspose(float* a, const float* b);
#endif
void d3_SetNodePosition(int h, float* p);
int plt_CheckZoneAvailability(int a, int b, int c, unsigned int d);
void d3_SetSubtreeColor(int a, int b, int c, int d);
int cm_SendChainRecordLookup(int a, int b, int c, int d, int e, int f);
int cm_GetCommandStatus(int a);
int main_RunFrameLoop(void* fn, int msg);
int cm_GetCommandResult(int a);
float eval_ObjektPreis2Credits(int, int);

void cm_RequestMoveCredits(int a, int b, unsigned char c, int d);
int init_SetPflanzenMap(int a, int b);
void d3_AnimateObjectTransform(int a, float* p, int b, int c, int d);
void d2_SelectRadioGroup(int a, int b);
int plt_FindPlantInfo(int a);
void d3_DestroyObject(int a);
int d3_LoadObjectFile(char* path, void* stream, char* parent);
void d3_VisitObjectAttachments(int a, int p);
void ReportClientMessage(char* a);
void d2_ClearRadioGroup(int a);
void d2_DestroyForm(int a);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x28];
	int value_038;
	int value_03c;
	char pad30[0x2ec - 0x30];
} D2_CONTROL_TL;
#endif
extern int d2_RadioGroupItems[1];
extern char gm_EntityIdField[];
extern char d3_GroupsPath[256];
/* ADDRESS: GOLDTL 0x005c5310 */
/* ADDRESS: GOLDDE 0x005a7590 */
void ob_HandleBepflanzung(char* gebaeude)
{
	int v1;

	int v6;
	int v16;
	int v17;
	unsigned int v18;
	unsigned int v19;
	unsigned int v20;
	unsigned int v21;
	unsigned int v22;
	int v23;
	int v24;
	int v25;
	unsigned short* v26;
	int v3;

	int v33;
	unsigned int v34;
	int v35;
	unsigned int v36;
	int v37;
	int v38;
	unsigned int v39;
	unsigned short* v4;
	unsigned int v40;

	unsigned int v7[8];
	int v8[8];
	float world[4];
	float pick[4];
	float matrix[16];
	float place[4];
	unsigned char color[4];

	char v14[256];
	char v15[256];

	v40 = *(unsigned int*) (gebaeude + 0x71);
	v33 = -1;
	v24 = -1;
	v17 = 0;
	v6 = 0;
	v16 = 0;
	pick[0] = 0.0f;
	pick[1] = 0.0f;
	pick[2] = 0.0f;
	pick[3] = 0.0f;
	v1 = 1;
	v34 = 0;
	v37 = 0;
	v36 = 0;
	v23 = 0;
	v26 = 0;
	v25 = 0;
	if (!d3_CurrentFloor) {
		return;
	}
	v18 = 0;
	do {
		v3 = v17 + 0x7e24 + (int) d3_CurrentFloor;
		if (strstr((char*) v3, "PFLANZBAR")) {
			v36 = v18;
		}
		v17 += 0x40;
		v18 += 1;
	} while (v17 < 0x200);
	v17 = gm_QueryEntities(*(unsigned int*) (gebaeude + 0x5d), 1, 0, 0xff);
	if (!v17) {
		return;
	}
	v4 = gm_QueryEntities(*(unsigned int*) ((char*) v17 + 0x14), 1, 4, 0x17);
	if (v4) {
		do {
			v7[v16] = *v4;
			v16 += 1;
			v4 = gm_NextEntityQueryMatch();
		} while (v4);
		v25 = v16;
	}
	v38 = d2_LoadForm(d2_ViewportWidth - 0x5f, 0x10a, "Misc\\PlantBar");
	if (v38 == -1) {
		return;
	}
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 0);
	}
	d2_SetForm(v38, 1);
	v17 = 0;
	if (v16 > 0) {
		do {
			v16 = d2_AddElementToWindow(0x1a, v17 * 0x32, v7[v17] + 0xdf, d2_CurrentWindowId);
			v8[v17] = v16;
			if (v24 == -1) {
				v24 = d2_CreateRadioGroup(1, v16);
				*(unsigned int*) (&((D2_CONTROL_TL*) (d2_Controls))[v16].value_038) = 1;
				*(unsigned int*) (&((D2_CONTROL_TL*) (d2_Controls))[v16].value_03c) = 1;
			}
			else {
				d2_AddToRadioGroup(v24, v16);
			}
			v17 += 1;
		} while (v17 < v25);
		v16 = v25;
	}
	v35 = v24 * 0x23;
	for (;;) {
		v18 = d3_PickFloorPoint(d3_CurrentFloor, io_ActiveCursorX, io_ActiveCursorY, 30.0f, pick);
		if (v18 != 0xffffffff && v6) {
			v34 = v18 & 0xffff;
			v37 = (int) v18 >> 0x10;
#if defined(REBREW_GOLD)
			d3_TransposeMatrix4x4((int*) (d3_ActiveCamera + 0x18c), (int*) matrix);
#else
			D3DXMatrixTranspose(matrix, (float*) (d3_ActiveCamera + 0x18c));
#endif
			world[0] = matrix[0] * pick[0] + (matrix[4] * pick[1] + matrix[8] * pick[2]);
			world[1] = matrix[9] * pick[2] + matrix[5] * pick[1] + matrix[1] * pick[0];
			world[2] = matrix[10] * pick[2] + matrix[6] * pick[1] + matrix[2] * pick[0];
			world[0] += *(float*) (d3_ActiveCamera + 0x4c);
			world[1] += *(float*) (d3_ActiveCamera + 0x50);
			world[2] += *(float*) (d3_ActiveCamera + 0x54);
			d3_SetNodePosition(v6, world);
			if (*(unsigned char*) (*(int*) d3_CurrentFloor * v37 + *(int*) (d3_CurrentFloor + 0x14) + v34) == v36 &&
				plt_CheckZoneAvailability(v40, v34, v37, (unsigned char) ((char*) v26)[0x42]) != 0) {
				v16 = v25;
				v1 = 1;
				d3_SetSubtreeColor(v6, 0, 0, 0);
			}
			else {
				v16 = v25;
				v1 = 0;
				d3_SetSubtreeColor(v6, 0xc0, 0x40, 0x40);
			}
		}
		else {
			if (v1) {
				d3_SetSubtreeColor(v6, 0, 0, 0);
			}
			else {
				d3_SetSubtreeColor(v6, 0xc0, 0x40, 0x40);
			}
		}
		v4 = v26;
		if (io_LeftButtonClicked && v18 != 0xffffffff && v1) {
			v20 = cm_SendChainRecordLookup(*(unsigned int*) (gebaeude + 1), v34, v37, *v26, 0, 0xffffffff);
			v17 = cm_GetCommandStatus(v20);
			while (!v17) {
				main_RunFrameLoop(0, 0x677c7);
				v17 = cm_GetCommandStatus(v20);
			}
			v17 = cm_GetCommandResult(v20);
			if (v17) {
				v39 = (int) eval_ObjektPreis2Credits(*v4, 100);
				v3 = ((int) v39 * 0.5);
				if (v3 <= 0x400) {
					v3 = 0x400;
				}
				cm_RequestMoveCredits(
					0xffffffff,
					*(unsigned int*) (gm_LocalPlayerSlot * 0x21c + gm_EntityIdField),
					gm_ActiveTownIndex,
					v3
				);
				init_SetPflanzenMap(v17, 0);
				v17 = *(int*) ((char*) v17 + 0x14);
				if (v17) {
					place[0] = world[0];
					place[1] = world[1] - 60.0;
					place[2] = world[2];
					d3_SetNodePosition(v17, place);
					d3_AnimateObjectTransform(v17, world, v17 + 0x84, 0x32, 0x20);
				}
			}
		}
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonClicked) {
			v17 = 0;
			if (v16 > 0) {
				do {
					if (d2_CurrentElementId == v8[v17]) {
						v23 = *(int*) (v35 * 4 + (char*) d2_RadioGroupItems);
						break;
					}
					v17 += 1;
				} while (v17 < v16);
			}
		}
		if (io_LastKeyScancode == 'N') {
			v23 += 1;
			if (v23 > v16 - 1) {
				v23 = 0;
			}
			d2_SelectRadioGroup(v24, v23);
		}
		else if (io_LastKeyScancode == 'J') {
			v23 -= 1;
			if (v23 < 0) {
				v23 = v16 - 1;
			}
			d2_SelectRadioGroup(v24, v23);
		}
		v23 = *(int*) (v35 * 4 + (char*) d2_RadioGroupItems);
		if (v23 != v33) {
			v4 = (unsigned short*) plt_FindPlantInfo(v7[v23]);
			v26 = v4;
			if (v6) {
				d3_DestroyObject(v6);
			}
			sprintf(v14, "%svegetation/*pfl_%s_04.ogr", d3_GroupsPath, &v4[1]);
			v6 = ((int (*)(char* a, int b, int c)) d3_LoadObjectFile)(v14, 0, 0);
			if (!v6) {
				sprintf(v15, "ob_HandleBepflanzung(): Could not load 3D-Objekt-roup '%s'...", v14);
				ReportClientMessage(v15);
				d2_DialogCloseRequested = 1;
			}
			else {
				memset(color, 0, 4);
				color[2] = 1;
				color[0] = 0xdc;
				((D3_OBJECT_VIEW_TL*) v6)->zusatz_flag.u8 = ((D3_OBJECT_VIEW_TL*) v6)->zusatz_flag.u8 & 0x7f;
				d3_VisitObjectAttachments(v6, (int) color);
				((D3_OBJECT_VIEW_TL*) v6)->zusatz_flag.u8 = ((D3_OBJECT_VIEW_TL*) v6)->zusatz_flag.u8 | 0x80;
			}
			v33 = v23;
		}
		if (!main_RunFrameLoop((void*) ob_HandleBepflanzung, 0x677cf)) {
			if (v6) {
				d3_DestroyObject(v6);
			}
			d2_ClearRadioGroup(v24);
			if (d2_InfoPanelFormId != -1) {
				d2_SetFormVisibility(d2_InfoPanelFormId, 1);
			}
			d2_DestroyForm(v38);
			return;
		}
	}
}
