#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct TradeProto { unsigned char kind; unsigned char rest[0x24c]; } TradeProto;
extern int d2_CurrentWindowId;
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
extern int d2_ActiveRouteListHead;
extern int d2_RouteRadioSlotCount;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_RouteRadioGroupId;
extern int io_RightButtonReleased;
extern int g_14b5e9c;
extern int g_14b5ea4;
extern char* g_14b5e88;
extern char* g_14b5e8c;
extern char s_68170c[];
extern char s_681718[];
extern int d2_RadioSlots[];

void* __cdecl gm_SearchTable67(int);
char* __cdecl gm_FindRecordById(int);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetGroupVisibility(int, int);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_DestroyForm(int);
int __cdecl d2_GetControlValue(int);
void __cdecl d2_SetElementEnabled(int, int);
void __cdecl d2_SetForm(int, int);
int __cdecl d2_GetFormWindow(int, int);
int __cdecl d2_AddElementToWindow(int, int, int, int);
void __cdecl d2_SelectRadioGroup(int, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_CreateButtonRow(int, int, int*, int, ...);
char* __cdecl gm_QueryEntities(int, int, int, ...);
int __cdecl gm_GetStorageSlotCapacity(int, int);
int __cdecl d2_ShowTxt(int, int, char*, int);
void __cdecl d2_SetElementValue(int, ...);
int __cdecl main_RunFrameLoop(void*, int);
int __cdecl d2_CreateRouteWareSlot(unsigned short*, int, int, int, int, int, int, int*);
void __cdecl d2_DestroyElementTriple(int*);
void __cdecl d2_ResetElementTriple(char*);
int __cdecl m_UnlinkAndFreeNode(char*);
int __cdecl rt_CountRoutePoints(char*);
void __cdecl d2_ResetRouteRadioGroup(void);
void __cdecl d2_BuildRadioGroupFromSlots(void);
void __cdecl d2_AddRoutePointMarker(int*, char*, int, int);
int __cdecl d2_RunChooseRoutingGoodDialog(char*, int);
unsigned int __cdecl d2_ShowRoutingChooseGoodDialog(char*, int, unsigned int);
unsigned int __cdecl d2_ChooseRoutingGood(char*, int, unsigned int);
void __cdecl d2_ClearRoutePointSlot(int);
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
int __cdecl d2_GetWindowChildByIndex(int, int);
void __cdecl d2_SetFormVisible(int, int);
void __cdecl d2_ClearRouteMarkerSlot(int);
void __cdecl d2_ClearRouteMarkerGroup(void);
#define POINT_FORM_WINDOW d2_GetWindowChildByIndex
#define POINT_VISIBILITY d2_SetFormVisible
#define POINT_CLEAR_SLOT d2_ClearRouteMarkerSlot
#define POINT_CLEAR_GROUP d2_ClearRouteMarkerGroup
#define lpGebaeudePROT (*(unsigned char**)0x7e3f30)
#define s_681718 ((char*)0x602ab0)
#define s_68170c ((char*)0x602aa4)
#define g_14b5e9c (*(int*)0x144ad3c)
#define g_14b5ea4 (*(int*)0x144ad44)
#define g_14b5e88 (*(char**)0x144ad28)
#define g_14b5e8c (*(char**)0x144ad2c)
#define d2_ActiveRouteListHead (*(int*)0x6f0758)
#define d2_RouteRadioSlotCount (*(int*)0x6f0750)
#define d2_RouteRadioGroupId (*(int*)0x602a70)
#define d2_RadioSlots ((int*)0xf812a0)
#define POINT_FIELD(index, field, offset) (*(int*)(*(char**)0xf8f080 + (index)*0x2ec + (offset)))
#define POINT_WIDTH(index) (*(unsigned short*)(*(char**)0xf8f080 + (index)*0x2ec + 0x14))
#else
#define POINT_FORM_WINDOW d2_GetFormWindow
#define POINT_VISIBILITY d2_SetGroupVisibility
#define POINT_CLEAR_SLOT d2_ClearRoutePointSlot
#define POINT_CLEAR_GROUP d2_ResetRouteRadioGroup
#define POINT_FIELD(index, field, offset) (((D2_CONTROL_TL*)d2_Controls)[index].field)
#define POINT_WIDTH(index) (((D2_CONTROL_TL*)d2_Controls)[index].width)
#endif
/* ADDRESS: GOLDTL 0x004bf1b0 */
/* ADDRESS: GOLDDE 0x004acd30 */
void __cdecl d2_EditRoutePointDialog(int* route_point, int* uiContext)
{
	int counts[3] = { 1, 2, 3 };
	int ids[2];
	int icons[12];
	int labels[3];
	int nodeA[3][3];
	int nodeB[3][3];
	int* cur;
	int* node;
	char* rec;
	char* tbl;
	char* types;
	char* item;
	int h;
	int first;
	int value;
	int selA;
	int selB;
	int kind;
	int n;
	int i;
	int k;

	cur = 0;
	node = 0;
	tbl = gm_SearchTable67(route_point[1]);
	rec = gm_FindRecordById(route_point[0]);
	if (rec == 0 || tbl == 0) {
		return;
	}
	POINT_VISIBILITY(uiContext[0], 0);
	types = (char*)&((TradeProto*)lpGebaeudePROT)[*(unsigned char*)tbl];
	h = d2_LoadForm(0, 0, s_681718);
	d2_CenterDialogWindows(h);
	first = POINT_FORM_WINDOW(h, 2);
	POINT_FORM_WINDOW(h, 1);
	d2_SetForm(h, 1);
	io_AppendText(s_68170c, *(unsigned short*) (tbl + 0x27), tbl);
	d2_SetForm(h, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, ids, 2, g_14b5e9c, g_14b5ea4);
	selA = ids[0];
	selB = ids[1];
	
	n = counts[*(unsigned short*) rec - 0x134];
	item = gm_QueryEntities(*(int*) (rec + 0x14), 1, 0, 0x1dd);
	value = gm_GetStorageSlotCapacity((int) item, 0);
	icons[0] = -1;
	icons[1] = -1;
	icons[2] = -1;
	labels[0] = -1;
	labels[1] = -1;
	labels[2] = -1;
	for (k = 0; k < 3; k++) {
		d2_ResetElementTriple((char*) &nodeA[k][0]);
		d2_ResetElementTriple((char*) &nodeB[k][0]);
	}
	d2_AddElementToWindow(0x6e, 0x1a, *(unsigned short*) rec + 0x4ae, first);
	i = d2_ShowTxt(0x6e, 2, g_14b5e88, first);
	POINT_FIELD(i, value_06c, 0x5c) = 1;
	POINT_WIDTH(i) = 0xcd;
	d2_AddElementToWindow(0x6e, 0x88, *(unsigned short*) rec + 0x4ae, first);
	i = d2_ShowTxt(0x6e, 0x70, g_14b5e8c, first);
	POINT_FIELD(i, value_06c, 0x5c) = 1;
	POINT_WIDTH(i) = 0xcd;
	if (n > 0) {
		icons[3] = 0x51;
		icons[4] = 0;
		icons[5] = 0;
		icons[6] = 0x30;
		icons[7] = 0x71;
		icons[8] = 0;
		icons[9] = 0x11;
		icons[10] = 0x52;
		icons[11] = 0x93;
		for (i = 0; i < n; i++) {
			k = icons[3 + i + (*(unsigned short*) rec - 0x134) * 3] + 0x6e;
			icons[i] = d2_AddElementToWindow(k, 0x22, 0x525, first);
			POINT_FIELD(icons[i], value_05c, 0x4c) = 1;
			POINT_FIELD(icons[i], flags_1d0, 0x1c0) = 3;
			labels[i] = d2_AddElementToWindow(k, 0x90, 0x525, first);
			POINT_FIELD(labels[i], value_05c, 0x4c) = 1;
			POINT_FIELD(labels[i], flags_1d0, 0x1c0) = 3;
		}
	}
	while (main_RunFrameLoop(d2_EditRoutePointDialog, 0x657c7) != 0) {
		if (io_RightButtonReleased != 0 || (d2_DialogButtonAction != -1 && d2_CurrentElementId == selA)) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_ActiveRouteListHead != 0 && selB != -1
			&& rt_CountRoutePoints((char*) d2_ActiveRouteListHead) <= 1) {
			d2_SetElementEnabled(selB, 0);
		}
		else {
			d2_SetElementEnabled(selB, 1);
		}
		for (i = 0; i < 3; i++) {
			n = nodeA[i][1];
			if (n == -1 && route_point[2 + i * 2] != 0) {
				d2_CreateRouteWareSlot((unsigned short*) rec, (int) item, route_point[2 + i * 2], i, 0, 0, first, &nodeA[i][0]);
				k = route_point[3 + i * 2];
				if (k < 1) {
					k = 1;
				}
				n = nodeA[i][1];
				d2_SetElementValue(n, 1, value, k);
			}
			if (nodeA[i][2] != -1) {
				d2_SetElementValue(nodeA[i][2], 0, value, d2_GetControlValue(n));
			}
		}
		for (i = 0; i < 3; i++) {
			n = nodeB[i][1];
			if (n == -1 && route_point[8 + i * 2] != 0) {
				d2_CreateRouteWareSlot((unsigned short*) rec, (int) item, route_point[8 + i * 2], i, 0, 0x6e, first, &nodeB[i][0]);
				k = route_point[9 + i * 2];
				if (k < 1) {
					k = 1;
				}
				n = nodeB[i][1];
				d2_SetElementValue(n, 1, value, k);
			}
			if (nodeB[i][2] != -1) {
				d2_SetElementValue(nodeB[i][2], 0, value, d2_GetControlValue(n));
			}
		}
		if (d2_DialogButtonAction != -1) {
			for (i = 0; i < 3; i++) {
				if (icons[i] != -1 && icons[i] == d2_CurrentElementId) {
					cur = &route_point[2 + i * 2];
					node = &nodeA[i][0];
					kind = 1;
				}
			}
			for (i = 0; i < 3; i++) {
				if (labels[i] != -1 && labels[i] == d2_CurrentElementId) {
					cur = &route_point[8 + i * 2];
					node = &nodeB[i][0];
					kind = 2;
				}
			}
			if (cur != 0) {
				POINT_VISIBILITY(h, 0);
				if (kind == 1) {
					n = *cur;
					if (*types == 0x0a) {
						k = d2_ChooseRoutingGood(tbl, 1, n);
					}
					else {
						k = d2_ShowRoutingChooseGoodDialog(tbl, 1, n);
					}
					*cur = k;
					if (n != k) {
						d2_DestroyElementTriple(node);
					}
				}
				else {
					*cur = d2_RunChooseRoutingGoodDialog(rec, (int) d2_ActiveRouteListHead);
				}
				POINT_VISIBILITY(h, 1);
				cur = 0;
			}
			if (d2_CurrentElementId == selB) {
				k = d2_FindRadioSlotByValue(route_point);
				if (k != -1) {
					POINT_CLEAR_SLOT(k);
				}
				POINT_CLEAR_GROUP();
				d2_BuildRadioGroupFromSlots();
				if (route_point == (int*) d2_ActiveRouteListHead) {
					d2_ActiveRouteListHead = route_point[0xf];
				}
				m_UnlinkAndFreeNode((char*) route_point);
				for (i = 0; i < 8; i++) {
					if (d2_RadioSlots[i * 2] != -1) {
						POINT_CLEAR_SLOT(i);
					}
				}
				d2_RouteRadioSlotCount = 0;
				POINT_CLEAR_GROUP();
				route_point = (int*) d2_ActiveRouteListHead;
				while (route_point != 0) {
					d2_AddRoutePointMarker(uiContext, rec, d2_ActiveRouteListHead, (int) route_point);
					route_point = (int*) route_point[0xf];
				}
				d2_SelectRadioGroup(d2_RouteRadioGroupId, 0);
				d2_DialogCloseRequested = 1;
			}
		}
	}
	if (route_point != 0) {
		for (i = 0; i < 3; i++) {
			if (nodeA[i][1] != -1) {
				*(int*) ((char*) route_point + 0xc + i * 8) = d2_GetControlValue(nodeA[i][1]);
			}
		}
		for (i = 0; i < 3; i++) {
			if (nodeB[i][1] != -1) {
				*(int*) ((char*) route_point + 0x24 + i * 8) = d2_GetControlValue(nodeB[i][1]);
			}
		}
	}
	d2_DestroyForm(h);
	POINT_VISIBILITY(uiContext[0], 1);
}
unsigned char _dpad_772908[1032];
