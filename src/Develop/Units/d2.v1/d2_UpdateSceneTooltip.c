#include "Develop/DieGildeAddOn/game/client_data.h"
extern int d2_HoverLatchedFlag, d2_SceneTooltipFormId, io_MiddleButtonHeld, CursorOsBypass,
	d2_MouseX, d2_MouseY, d2_CurrentElementId, d2_SuppressOverlay;
void d2_DestroyForm(int); void io_SetMouseCursorPos(int, int);
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
int d2_ShowContactTooltip(int);
#if defined(REBREW_GOLD)
extern char * sv_HoveredObjekt;
extern unsigned char * lpGebaeudeINST;
extern unsigned short * lpObjekteINST;
extern char * lpObjektePROT;
int d2_CreatePersonTooltip(int*);
#define D2_SHOW_PERSON_TOOLTIP d2_CreatePersonTooltip
#define D2_CTRL_ASSOC_OBJ(idx) (*(unsigned short**) ((char*) d2_Controls + (idx) * 0x2ec + 0x2e8))
#define D2_FORM_STRIDE 684
#else
int d2_ShowPersonTooltip(int*);
#define D2_SHOW_PERSON_TOOLTIP d2_ShowPersonTooltip
#define D2_CTRL_ASSOC_OBJ(idx) (*(unsigned short**)&((D2_CONTROL_TL*)d2_Controls)[(idx)].associated_object)
#define D2_FORM_STRIDE 700
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x576320: addresses read from its body (D18) */
#define ADDR_774A24 0x71db44
#elif defined(REBREW_GOLD)
#define ADDR_774A24 0x6f266c
#else
#define ADDR_774A24 0x774a24
#endif
#if defined(REBREW_GOLD)
#define ADDR_774A28 0x6f2670
#define ADDR_6A99EC 0x62a8d0
#define ADDR_6A99F0 0x62a8d4
#define ADDR_7F4CA0 0x770b80
#define ADDR_85A09F 0x7d5f7f
#else
#define ADDR_774A28 0x774a28
#define ADDR_6A99EC 0x6a99ec
#define ADDR_6A99F0 0x6a99f0
#define ADDR_7F4CA0 0x7f4ca0
#define ADDR_85A09F 0x85a09f
#endif
/* ADDRESS: GOLDTL 0x00590670 */
/* ADDRESS: GOLDDE 0x00576320 */
void d2_UpdateSceneTooltip(void)
{
	int vZero;
	int v3;
	int addr;
	int v4;
	int tooltipWindow;
	unsigned short* p;
	unsigned short* q;
	int v7;
	int v6;
	char* objekteProt;
	unsigned char b;
	v3 = d2_HoverLatchedFlag;
	vZero = 0;
	v4 = vZero;
	tooltipWindow = d2_SceneTooltipFormId;
	v6 = vZero;
	p = 0;
	v7 = vZero;
	if (v3 == -1 && *(int*) ADDR_6A99EC != -1) {
		goto destroy_first;
	}
	if (*(int*) ADDR_774A24 != vZero && io_MiddleButtonHeld == vZero && tooltipWindow != -1) {
	destroy_first:
		d2_DestroyForm(d2_SceneTooltipFormId);
		d2_SceneTooltipFormId = -1;
		*(int*) ADDR_6A99F0 = -1;
		*(int*) ADDR_6A99EC = -1;
		*(int*) ADDR_774A24 = 0;
		v7 = 0;
		CursorOsBypass = 1;
		io_SetMouseCursorPos(d2_MouseX, d2_MouseY);
		v3 = d2_HoverLatchedFlag;
		tooltipWindow = d2_SceneTooltipFormId;
	}
	if (*(int*) &d2_HoveredSceneObject != 0 && *(int*) ADDR_774A24 != *(int*) &d2_HoveredSceneObject &&
		io_MiddleButtonHeld != 0) {
		v4 = 0;
		if (*(int*) &sv_HoveredObjekt == 0) {
			v7 = *(int*) &d2_HoveredSceneObject;
		}
		else {
			v4 = *(unsigned short*) sv_HoveredObjekt;
			if (v4 == 0) {
				v7 = *(int*) &d2_HoveredSceneObject;
			}
		}
		*(int*) ADDR_774A24 = *(int*) &d2_HoveredSceneObject;
		*(int*) ADDR_6A99EC = -1;
	}
	objekteProt = *(char**) &lpObjektePROT;
	if (v3 != -1 && v3 != *(int*) ADDR_6A99EC) {
		q = D2_CTRL_ASSOC_OBJ(d2_CurrentElementId);
		if (q != 0) {
			if ((unsigned int) q >= ADDR_7F4CA0 && (unsigned int) q < ADDR_85A09F + 1) {
				p = q;
				if (*q == 0xffff) {
					p = 0;
				}
			}
			else if ((unsigned int) q >= (unsigned int) *(int*) &lpGebaeudeINST &&
					 (unsigned int) q < (unsigned int) (*(int*) &lpGebaeudeINST + 0xa900)) {
				v6 = *(unsigned char*) q;
				if (v6 >= 0x58) {
					v6 = 0;
				}
			}
			else if ((unsigned int) q >= (unsigned int) *(int*) &lpGebaeudePROT &&
					 (unsigned int) q < (unsigned int) (*(int*) &lpGebaeudePROT + 0xca78)) {
				v6 = ((int) q - *(int*) &lpGebaeudePROT) / 0x24d;
			}
			else if ((unsigned int) q >= (unsigned int) *(int*) &lpObjekteINST &&
					 (unsigned int) q < (unsigned int) (*(int*) &lpObjekteINST + 0x14f218)) {
				v4 = *q;
				if (v4 >= 0x2dc) {
					v4 = 0;
				}
			}
			else if ((unsigned int) q >= (unsigned int) objekteProt &&
					 (unsigned int) q < (unsigned int) objekteProt + 0xb9dc) {
				v4 = ((int) q - (int) objekteProt) / 0x41;
			}
		}
		else if (v3 >= 0xdf && v3 < 0x427) {
			v4 = v3 - 0xdf;
		}
		else if (v3 >= 0x427 && v3 < 0x47f) {
			v6 = v3 - 0x427;
		}
		*(int*) ADDR_774A24 = 0;
	}
	if (v4 != 0 || v6 != 0 || v7 != 0 || p != 0) {
		if (tooltipWindow != -1) {
			d2_DestroyForm(tooltipWindow);
			d2_SceneTooltipFormId = -1;
			objekteProt = *(char**) &lpObjektePROT;
			tooltipWindow = -1;
			v3 = d2_HoverLatchedFlag;
			*(int*) ADDR_6A99F0 = -1;
		}
		if (v4 != 0) {
			objekteProt += v4 * 64;
			addr = (int) objekteProt + v4;
			b = *(unsigned char*) addr;
			if (b != 0x20 && b != 0x17 && b != 0x25 && b != 0x27) {
				tooltipWindow = d2_OpenObjektUpgradeTooltip(v4);
			}
			else {
				tooltipWindow = d2_ShowObjectTooltip(v4);
			}
			goto store_tooltip;
		}
		if (v6 != 0) {
			tooltipWindow = d2_CreateGebaeudeTooltip(v6);
			goto store_tooltip;
		}
		if (v7 != 0) {
			tooltipWindow = d2_ShowContactTooltip(v7);
			goto store_tooltip;
		}
		if (p != 0) {
			tooltipWindow = D2_SHOW_PERSON_TOOLTIP((int*) p);
			goto store_tooltip;
		}
		goto after_store;
	store_tooltip:
		v3 = d2_HoverLatchedFlag;
		d2_SceneTooltipFormId = tooltipWindow;
	after_store:
		if (tooltipWindow != -1) {
			*(int*) ADDR_6A99EC = v3;
			*(int*) ADDR_6A99F0 = *(int*) (tooltipWindow * D2_FORM_STRIDE + (unsigned long) &d2_FormPageWindows);
			if (io_MiddleButtonHeld != 0) {
				CursorOsBypass = 0;
			}
		}
		else {
			*(int*) ADDR_6A99EC = -1;
			*(int*) ADDR_774A24 = 0;
		}
	}
	if (tooltipWindow != -1) {
		d2_SuppressOverlay = 1;
		*(int*) ADDR_774A28 = 1;
		d2_BringFormToFront(tooltipWindow);
		return;
	}
	if (*(int*) ADDR_774A28 == 0) {
		return;
	}
	d2_SuppressOverlay = 0;
	*(int*) ADDR_774A28 = 0;
}
