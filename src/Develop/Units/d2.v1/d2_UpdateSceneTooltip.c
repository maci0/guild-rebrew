#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"

extern int d2_HoverLatchedFlag;
extern int d2_SceneTooltipFormId;
extern int d2_SceneTooltipWindowId;
extern int d2_SceneTooltipEntityId;
extern int d2_TooltipHoveredObject;
extern int d2_SceneTooltipVisible;
extern char d2_FormPageWindows[];
extern int io_MiddleButtonHeld;
extern int CursorOsBypass;
extern int d2_HoveredSceneObject;
extern unsigned short* sv_HoveredObjekt;
extern int d2_CurrentElementId;
extern char gm_EntitySlotTable[];
extern unsigned char g_entity_base[];
extern unsigned char* lpObjektePROT;
extern unsigned char* lpGebaeudeINST;
extern unsigned char* lpGebaeudePROT;
extern unsigned char* lpObjekteINST;
extern int d2_SuppressOverlay;

void d2_DestroyForm(int);
void io_SetMouseCursorPos(int, int);
int d2_OpenObjektUpgradeTooltip(int);
int d2_ShowObjectTooltip(int);
int d2_CreateGebaeudeTooltip(int);
int d2_ShowContactTooltip(int);
void d2_BringFormToFront(int);
#if defined(REBREW_GOLD)
extern short g_f8a674;
extern short g_f8a676;
int d2_CreatePersonTooltip(unsigned short*);
#define d2_ShowPersonTooltip d2_CreatePersonTooltip
#define TOOLTIP_MOUSE_X g_f8a674
#define TOOLTIP_MOUSE_Y g_f8a676
#else
extern int g_100f1e8;
extern int g_100f1ec;
int d2_ShowPersonTooltip(unsigned short*);
#define TOOLTIP_MOUSE_X g_100f1e8
#define TOOLTIP_MOUSE_Y g_100f1ec
#endif
/* ADDRESS: GOLDTL 0x00590670 */
/* ADDRESS: GOLDDETL 0x00576320 */
/* ADDRESS: GOLDDE 0x00587e00 */
void d2_UpdateSceneTooltip(void)
{
	int v6;
	int v7;
	unsigned short* p;
	unsigned short* q;
	int v4;
	unsigned char* def;

	v6 = 0;
	p = 0;
	v7 = 0;
	v4 = 0;
	if ((d2_HoverLatchedFlag == -1 && d2_SceneTooltipEntityId != -1) ||
		(d2_TooltipHoveredObject != 0 && io_MiddleButtonHeld == 0 && d2_SceneTooltipFormId != -1)) {
		d2_DestroyForm(d2_SceneTooltipFormId);
		d2_SceneTooltipFormId = -1;
		d2_SceneTooltipWindowId = -1;
		d2_SceneTooltipEntityId = -1;
		d2_TooltipHoveredObject = 0;
		v7 = 0;
		CursorOsBypass = 1;
		io_SetMouseCursorPos(TOOLTIP_MOUSE_X, TOOLTIP_MOUSE_Y);
	}
	if (d2_HoveredSceneObject != 0 && d2_TooltipHoveredObject != d2_HoveredSceneObject && io_MiddleButtonHeld != 0) {
		v4 = sv_HoveredObjekt != 0 ? *sv_HoveredObjekt : 0;
		if (v4 == 0) {
			v7 = d2_HoveredSceneObject;
		}
		d2_TooltipHoveredObject = d2_HoveredSceneObject;
		d2_SceneTooltipEntityId = -1;
	}
	if (d2_HoverLatchedFlag != -1 && d2_HoverLatchedFlag != d2_SceneTooltipEntityId) {
		q = ((D2_GUI_CONTROL*) d2_Controls)[d2_CurrentElementId].associated_object;
		if (q != 0) {
			if ((unsigned int) q >= (unsigned int) gm_EntitySlotTable &&
				(unsigned int) q < (unsigned int) g_entity_base) {
				p = q;
				if (*q == 0xffff) {
					p = 0;
				}
			}
			else if (
				(unsigned int) q >= (unsigned int) lpGebaeudeINST &&
				(unsigned int) q < (unsigned int) lpGebaeudeINST + 0xa900
			) {
				v6 = *(unsigned char*) q;
				if (v6 >= 0x58) {
					v6 = 0;
				}
			}
			else if (
				(unsigned int) q >= (unsigned int) lpGebaeudePROT &&
				(unsigned int) q < (unsigned int) lpGebaeudePROT + 0xca78
			) {
				v6 = ((int) q - (int) lpGebaeudePROT) / 0x24d;
			}
			else if (
				(unsigned int) q >= (unsigned int) lpObjekteINST &&
				(unsigned int) q < (unsigned int) lpObjekteINST + 0x14f218
			) {
				v4 = *q;
				if (v4 >= 0x2dc) {
					v4 = 0;
				}
			}
			else if (
				(unsigned int) q >= (unsigned int) lpObjektePROT &&
				(unsigned int) q < (unsigned int) lpObjektePROT + 0xb9dc
			) {
				v4 = ((int) q - (int) lpObjektePROT) / 0x41;
			}
		}
		else if (d2_HoverLatchedFlag >= 0xdf && d2_HoverLatchedFlag < 0x427) {
			v4 = d2_HoverLatchedFlag - 0xdf;
		}
		else if (d2_HoverLatchedFlag >= 0x427 && d2_HoverLatchedFlag < 0x47f) {
			v6 = d2_HoverLatchedFlag - 0x427;
		}
		d2_TooltipHoveredObject = 0;
	}
	if (v4 != 0 || v6 != 0 || v7 != 0 || p != 0) {
		if (d2_SceneTooltipFormId != -1) {
			d2_DestroyForm(d2_SceneTooltipFormId);
			d2_SceneTooltipFormId = -1;
			d2_SceneTooltipWindowId = -1;
		}
		if (v4 != 0) {
			def = lpObjektePROT + v4 * 0x41;
			if (*def == 0x20 || *def == 0x17 || *def == 0x25 || *def == 0x27) {
				d2_SceneTooltipFormId = d2_ShowObjectTooltip(v4);
			}
			else {
				d2_SceneTooltipFormId = d2_OpenObjektUpgradeTooltip(v4);
			}
		}
		else if (v6 != 0) {
			d2_SceneTooltipFormId = d2_CreateGebaeudeTooltip(v6);
		}
		else if (v7 != 0) {
			d2_SceneTooltipFormId = d2_ShowContactTooltip(v7);
		}
		else if (p != 0) {
			d2_SceneTooltipFormId = d2_ShowPersonTooltip(p);
		}
		if (d2_SceneTooltipFormId != -1) {
			d2_SceneTooltipEntityId = d2_HoverLatchedFlag;
			d2_SceneTooltipWindowId = *(int*) (d2_FormPageWindows + d2_SceneTooltipFormId * D2_FORM_SIZE);
			if (io_MiddleButtonHeld != 0) {
				CursorOsBypass = 0;
			}
		}
		else {
			d2_SceneTooltipEntityId = -1;
			d2_TooltipHoveredObject = 0;
		}
	}
	if (d2_SceneTooltipFormId != -1) {
		d2_SuppressOverlay = 1;
		d2_SceneTooltipVisible = 1;
		d2_BringFormToFront(d2_SceneTooltipFormId);
		return;
	}
	if (d2_SceneTooltipVisible != 0) {
		d2_SuppressOverlay = 0;
		d2_SceneTooltipVisible = 0;
	}
}
