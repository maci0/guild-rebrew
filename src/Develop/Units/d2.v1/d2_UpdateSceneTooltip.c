#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/client_data.h"
extern int d2_HoverLatchedFlag, d2_SceneTooltipFormId, io_MiddleButtonHeld, CursorOsBypass, d2_MouseX, d2_MouseY,
	d2_CurrentElementId, d2_SuppressOverlay;
void d2_DestroyForm(int);
void io_SetMouseCursorPos(int, int);
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
int d2_ShowContactTooltip(char* name);
#if defined(REBREW_GOLD)
extern char* sv_HoveredObjekt;
extern unsigned char* lpGebaeudeINST;
extern unsigned short* lpObjekteINST;
extern char* lpObjektePROT;
int d2_CreatePersonTooltip(int*);
#define D2_SHOW_PERSON_TOOLTIP d2_CreatePersonTooltip
#define D2_CTRL_ASSOC_OBJ(idx) (*(unsigned short**) ((char*) d2_Controls + (idx) * 0x2ec + 0x2e8))
#define D2_FORM_STRIDE 684
#else
int d2_ShowPersonTooltip(int*);
#define D2_SHOW_PERSON_TOOLTIP d2_ShowPersonTooltip
#define D2_CTRL_ASSOC_OBJ(idx) (*(unsigned short**) &((D2_CONTROL_TL*) d2_Controls)[(idx)].associated_object)
#define D2_FORM_STRIDE 700
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
#define ADDR_7F4CA0 ((int) gm_EntitySlotTable)
#if defined(REBREW_GOLD)
#define ADDR_774A24 0x6f266c
#define ADDR_774A28 0x6f2670
#define ADDR_6A99EC 0x62a8d0
#define ADDR_6A99F0 0x62a8d4
#define ADDR_85A09F 0x7d5f7f
extern short g_f8a674;
extern short g_f8a676;
#define TOOLTIP_MOUSE_X g_f8a674
#define TOOLTIP_MOUSE_Y g_f8a676
#else
#if defined(REBREW_GOLDDETL)
#define ADDR_774A24 0x71db44
#define ADDR_774A28 0x71db48
#define ADDR_6A99EC 0x653b90
#define ADDR_6A99F0 0x653b94
#define ADDR_85A09F 0x80213f
#else
#define ADDR_774A24 0x774a24
#define ADDR_774A28 0x774a28
#define ADDR_6A99EC 0x6a99ec
#define ADDR_6A99F0 0x6a99f0
#define ADDR_85A09F 0x85a09f
#endif
#define TOOLTIP_MOUSE_X d2_MouseX
#define TOOLTIP_MOUSE_Y d2_MouseY
#endif
void d2_UpdateSceneTooltip(void)
{
	int latched_hover_id;
	int item_id;
	int tooltipWindow;
	unsigned short* p;
	unsigned short* q;
	int contact_name;
	int building_prototype_index;
	char* objekteProt;
	unsigned char b;
	latched_hover_id = d2_HoverLatchedFlag;
	tooltipWindow = d2_SceneTooltipFormId;
	item_id = 0;
	building_prototype_index = 0;
	p = 0;
	contact_name = 0;
	if (latched_hover_id == -1 && *(int*) ADDR_6A99EC != -1) {
		goto destroy_first;
	}
	if (*(int*) ADDR_774A24 != 0 && io_MiddleButtonHeld == 0 && tooltipWindow != -1) {
	destroy_first:
		d2_DestroyForm(d2_SceneTooltipFormId);
		d2_SceneTooltipFormId = -1;
		*(int*) ADDR_6A99F0 = -1;
		*(int*) ADDR_6A99EC = -1;
		*(int*) ADDR_774A24 = 0;
		contact_name = 0;
		CursorOsBypass = 1;
		io_SetMouseCursorPos(TOOLTIP_MOUSE_X, TOOLTIP_MOUSE_Y);
		latched_hover_id = d2_HoverLatchedFlag;
		tooltipWindow = d2_SceneTooltipFormId;
	}
	if (*(int*) &d2_HoveredSceneObject != 0 && *(int*) ADDR_774A24 != *(int*) &d2_HoveredSceneObject &&
		io_MiddleButtonHeld != 0) {
		item_id = 0;
		if (*(int*) &sv_HoveredObjekt == 0) {
			contact_name = *(int*) &d2_HoveredSceneObject;
		}
		else {
			item_id = *(unsigned short*) sv_HoveredObjekt;
			if (item_id == 0) {
				contact_name = *(int*) &d2_HoveredSceneObject;
			}
		}
		*(int*) ADDR_774A24 = *(int*) &d2_HoveredSceneObject;
		*(int*) ADDR_6A99EC = -1;
	}
	objekteProt = *(char**) &lpObjektePROT;
	if (latched_hover_id != -1 && latched_hover_id != *(int*) ADDR_6A99EC) {
		q = D2_CTRL_ASSOC_OBJ(d2_CurrentElementId);
		if (q != 0) {
			if ((unsigned int) q >= ADDR_7F4CA0 && (unsigned int) q < ADDR_85A09F + 1) {
				p = q;
				if (*q == 0xffff) {
					p = 0;
				}
			}
			else if (
				(unsigned int) q >= (unsigned int) *(int*) &lpGebaeudeINST &&
				(unsigned int) q < (unsigned int) (*(int*) &lpGebaeudeINST + 0xa900)
			) {
				building_prototype_index = *(unsigned char*) q;
				if (building_prototype_index >= 0x58) {
					building_prototype_index = 0;
				}
			}
			else if (
				(unsigned int) q >= (unsigned int) *(int*) &lpGebaeudePROT &&
				(unsigned int) q < (unsigned int) (*(int*) &lpGebaeudePROT + 0xca78)
			) {
				building_prototype_index = ((int) q - *(int*) &lpGebaeudePROT) / 0x24d;
			}
			else if (
				(unsigned int) q >= (unsigned int) *(int*) &lpObjekteINST &&
				(unsigned int) q < (unsigned int) (*(int*) &lpObjekteINST + 0x14f218)
			) {
				item_id = *q;
				if (item_id >= 0x2dc) {
					item_id = 0;
				}
			}
			else if (
				(unsigned int) q >= (unsigned int) objekteProt && (unsigned int) q < (unsigned int) objekteProt + 0xb9dc
			) {
				item_id = ((int) q - (int) objekteProt) / 0x41;
			}
		}
		else if (latched_hover_id >= 0xdf && latched_hover_id < 0x427) {
			item_id = latched_hover_id - 0xdf;
		}
		else if (latched_hover_id >= 0x427 && latched_hover_id < 0x47f) {
			building_prototype_index = latched_hover_id - 0x427;
		}
		*(int*) ADDR_774A24 = 0;
	}
	if (item_id != 0 || building_prototype_index != 0 || contact_name != 0 || p != 0) {
		if (tooltipWindow != -1) {
			d2_DestroyForm(tooltipWindow);
			d2_SceneTooltipFormId = -1;
			objekteProt = *(char**) &lpObjektePROT;
			tooltipWindow = -1;
			latched_hover_id = d2_HoverLatchedFlag;
			*(int*) ADDR_6A99F0 = -1;
		}
		if (item_id != 0) {
			b = *(unsigned char*) ((int) objekteProt + item_id * 64 + item_id);
			if (b != 0x20 && b != 0x17 && b != 0x25 && b != 0x27) {
				tooltipWindow = d2_OpenObjektUpgradeTooltip(item_id);
			}
			else {
				tooltipWindow = d2_ShowObjectTooltip(item_id);
			}
			goto store_tooltip;
		}
		if (building_prototype_index != 0) {
			tooltipWindow = d2_CreateGebaeudeTooltip(building_prototype_index);
			goto store_tooltip;
		}
		if (contact_name != 0) {
			tooltipWindow = d2_ShowContactTooltip((char*) contact_name);
			goto store_tooltip;
		}
		if (p != 0) {
			tooltipWindow = D2_SHOW_PERSON_TOOLTIP((int*) p);
			goto store_tooltip;
		}
		goto after_store;
	store_tooltip:
		latched_hover_id = d2_HoverLatchedFlag;
		d2_SceneTooltipFormId = tooltipWindow;
	after_store:
		if (tooltipWindow != -1) {
			*(int*) ADDR_6A99EC = latched_hover_id;
			*(int*) ADDR_6A99F0 = *(int*) (tooltipWindow * D2_FORM_STRIDE + (unsigned long) &d2_FormPageWindows);
			if (io_MiddleButtonHeld) {
				CursorOsBypass = 0;
			}
		}
		else {
			*(int*) ADDR_6A99EC = -1;
			*(int*) ADDR_774A24 = 0;
		}
	}
	if (tooltipWindow != -1) {
		*(int*) ADDR_774A28 = 1;
		d2_SuppressOverlay = 1;
		d2_BringFormToFront(tooltipWindow);
		return;
	}
	if (*(int*) ADDR_774A28 == 0) {
		return;
	}
	d2_SuppressOverlay = 0;
	*(int*) ADDR_774A28 = 0;
}
#else
extern int d2_HoverLatchedFlag;
extern int d2_SceneTooltipFormId;
extern int d2_SceneTooltipWindowId;
extern int d2_SceneTooltipEntityId;
extern int d2_TooltipHoveredObject;
extern int io_MiddleButtonHeld;
extern int CursorOsBypass;
extern int g_100f1e8;
extern int g_100f1ec;
extern int d2_HoveredSceneObject;
extern unsigned short *g_7746ac;
extern int d2_CurrentElementId;
extern char *d2_Controls;
extern unsigned char *lpObjektePROT;
extern unsigned char *lpGebaeudeINST;
extern unsigned char *lpGebaeudePROT;
extern unsigned char *lpObjekteINST;
extern int d2_SuppressOverlay;
extern int d2_SceneTooltipVisible;
extern int g_1038144;

void d2_DestroyForm(int);
void io_SetMouseCursorPos(int, int);
int d2_OpenObjektUpgradeTooltip(int);
int d2_ShowObjectTooltip(int);
int d2_CreateGebaeudeTooltip(int);
int d2_ShowContactTooltip(int);
int d2_ShowPersonTooltip(unsigned short *);
void d2_BringFormToFront(int);
/* ADDRESS: GOLDTL 0x00590670 */
/* ADDRESS: GOLDDETL 0x00576320 */
/* ADDRESS: GOLDDE 0x00587e00 */
void d2_UpdateSceneTooltip(void)
{
    int v6;
    int v7;
    unsigned short *p;
    unsigned short *q;
    int v4;
    unsigned char *def;

    v6 = 0;
    p = 0;
    v7 = 0;
    v4 = 0;
    if ((d2_HoverLatchedFlag == -1 && d2_SceneTooltipEntityId != -1)
        || (d2_TooltipHoveredObject != 0 && io_MiddleButtonHeld == 0 && d2_SceneTooltipFormId != -1)) {
        d2_DestroyForm(d2_SceneTooltipFormId);
        d2_SceneTooltipFormId = -1;
        d2_SceneTooltipWindowId = -1;
        d2_SceneTooltipEntityId = -1;
        d2_TooltipHoveredObject = 0;
        v7 = 0;
        CursorOsBypass = 1;
        io_SetMouseCursorPos(g_100f1e8, g_100f1ec);
    }
    if (d2_HoveredSceneObject != 0 && d2_TooltipHoveredObject != d2_HoveredSceneObject && io_MiddleButtonHeld != 0) {
        v4 = 0;
        if (g_7746ac == 0 || (v4 = *g_7746ac) == 0)
            v7 = d2_HoveredSceneObject;
        d2_TooltipHoveredObject = d2_HoveredSceneObject;
        d2_SceneTooltipEntityId = -1;
    }
    if (d2_HoverLatchedFlag != -1 && d2_HoverLatchedFlag != d2_SceneTooltipEntityId) {
        q = *(unsigned short **)((char *)d2_Controls + d2_CurrentElementId * 0x2f4 + 0x2f0);
        if (q != 0) {
            if ((unsigned int)q >= 0x7f4ca0 && (unsigned int)q < 0x85a0a0) {
                p = q;
                if (*q == 0xffff)
                    p = 0;
            }
            else if ((unsigned int)q >= (unsigned int)lpGebaeudeINST
                     && (unsigned int)q < (unsigned int)lpGebaeudeINST + 0xa900) {
                v6 = *(unsigned char *)q;
                if (v6 >= 0x58)
                    v6 = 0;
            }
            else if ((unsigned int)q >= (unsigned int)lpGebaeudePROT
                     && (unsigned int)q < (unsigned int)lpGebaeudePROT + 0xca78) {
                v6 = ((int)q - (int)lpGebaeudePROT) / 0x24d;
            }
            else if ((unsigned int)q >= (unsigned int)lpObjekteINST
                     && (unsigned int)q < (unsigned int)lpObjekteINST + 0x14f218) {
                v4 = *q;
                if (v4 >= 0x2dc)
                    v4 = 0;
            }
            else if ((unsigned int)q >= (unsigned int)lpObjektePROT
                     && (unsigned int)q < (unsigned int)lpObjektePROT + 0xb9dc) {
                v4 = ((int)q - (int)lpObjektePROT) / 0x41;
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
            if (*def == 0x20 || *def == 0x17 || *def == 0x25 || *def == 0x27)
                d2_SceneTooltipFormId = d2_ShowObjectTooltip(v4);
            else
                d2_SceneTooltipFormId = d2_OpenObjektUpgradeTooltip(v4);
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
            d2_SceneTooltipWindowId = *(int *)((char *)&g_1038144 + d2_SceneTooltipFormId * 700);
            if (io_MiddleButtonHeld != 0)
                CursorOsBypass = 0;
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
#endif
