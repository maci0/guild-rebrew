#include <string.h>
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
extern char* d3_ActiveCamera;
extern char* g_7f3b24;
extern char* g_7f3ee0;
extern char* lpObjektePROT;
extern unsigned char* lpGebaeudePROT;
extern unsigned char* d2_InteriorBuilding;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
extern unsigned char d3_CurrentSeason;

extern void* __cdecl gm_QueryEntities(int list, int a, int b, ...);
extern void* __cdecl gm_NextEntityQueryMatch(void);
extern int __cdecl gm_IsRawItem(int handle);
extern int __cdecl gm_GetEntityUiFlags(int a, void* table, void* record, int mode);
extern void __cdecl d3_SetSubtreeVisible(char* record, int mode);
extern char __cdecl d3_ComputeObjectBoundingSphere(char* record, char* scene, float* out, float* value);
extern double dbl_1_5;
extern void* __cdecl evt_LoadGfxScript(char* name);
extern int __cdecl evt_CallScriptFunction(char* handle, int a, ...);
extern void __cdecl SelectTextureSet(char* record, int target, char mode, int flag);

/* ADDRESS: GOLDTL 0x005156a0 */
/* ADDRESS: GOLDDE 0x00500110 */
void __cdecl d3_UpdateBuildingSlotVisibility(char* record)
{
	char* list;
	unsigned char* entry;
	unsigned char* proto;
	OBJECT_INSTANCE* slot;
	unsigned short* item;
	char* table;
	unsigned int id;
	int k0;
	unsigned int id2;
	char k1;
	int idx;
	float buf[4];

	slot = 0;
	id = ((D3_OBJECT_VIEW_TL*) record)->f_48.u32 & 0xffffff;
	k0 = record[0x4b];
	if (g_7f3b24 != 0)
		list = (char*) *(int*) (g_7f3b24 + 0x14);
	else
		list = (char*) *(int*) (g_7f3ee0 + 0x5d);
	if (k0 == 1) {
		entry = (unsigned char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id];
		if (*entry == 2)
			goto label_59eb;
		if (*entry == 0x1d)
			goto label_5a7a;
		if (*entry == 0x21 || *entry == 6)
			goto label_59eb;
		slot = gm_QueryEntities((int) list, 1, 0, id);
		if (slot == 0)
			goto label_59eb;
		slot->f_18.u32 = 0;
		table = ((D3_OBJECT_VIEW_TL*) record)->eltern.p;
		if (table != 0) {
			id2 = ((D3_OBJECT_VIEW_TL*) table)->f_48.u32 & 0xffffff;
			k1 = table[0x4b];
			if (k1 == 1) {
				unsigned short* other;

				other = gm_QueryEntities((int) list, 1, 0, id2);
				if (other != 0) {
					d3_SetSubtreeVisible(record, 1);
					((D3_OBJECT_VIEW_TL*) record)->f_204.p = (char *) slot;
					((D3_OBJECT_VIEW_TL*) record)->unbekannt_220.u32 = 0;
					slot->f_18.p = record;
					if (gm_IsRawItem(slot->type.u16) != 0) {
						item = gm_QueryEntities((int) list, 1, 4, *entry);
						while (item != 0) {
							unsigned short itemId;
							unsigned short slotId;

							itemId = *item;
							slotId = slot->type.u16;
							if (itemId != slotId) {
								BUILDING_PROTOTYPE* row;
								int best;
								int second;
								int i;

								best = -1;
								second = -1;
								row = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) g_7f3ee0];
								for (i = 0; i < row->component_count; i++) {
									if ((row->components[i] & 0x7fff) != 0) {
										if (itemId == (row->components[i] & 0x7fff))
											best = i;
										else if (slotId == (row->components[i] & 0x7fff))
											second = i;
									}
								}
								if (best != -1 && best > second)
									d3_SetSubtreeVisible(record, 0);
							}
							item = gm_NextEntityQueryMatch();
						}
					}
					proto = (unsigned char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*other];
					if (gm_IsRawItem(slot->type.u16) != 0) {
						item = gm_QueryEntities((int) list, 1, 4, *proto);
						while (item != 0) {
							if (*item > *other)
								d3_SetSubtreeVisible(record, 0);
							item = gm_NextEntityQueryMatch();
						}
					}
				} else {
					d3_SetSubtreeVisible(record, 0);
					((D3_OBJECT_VIEW_TL*) record)->f_204.u32 = 0;
				}
			} else {
				d3_SetSubtreeVisible(record, 1);
				((D3_OBJECT_VIEW_TL*) record)->f_204.p = (char *) slot;
				((D3_OBJECT_VIEW_TL*) record)->unbekannt_220.u32 = 0;
				slot->f_18.p = record;
				if (gm_IsRawItem(slot->type.u16) != 0) {
					item = gm_QueryEntities((int) list, 1, 4, *entry);
					while (item != 0) {
						if (*item > slot->type.u16)
							d3_SetSubtreeVisible(record, 0);
						item = gm_NextEntityQueryMatch();
					}
				}
			}
		} else {
			proto = (unsigned char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id];
			d3_SetSubtreeVisible(record, 1);
			((D3_OBJECT_VIEW_TL*) record)->f_204.p = (char *) slot;
			if (*proto != 0x1d)
				((D3_OBJECT_VIEW_TL*) record)->unbekannt_220.u32 = 0;
			slot->f_18.p = record;
			if (gm_IsRawItem(slot->type.u16) != 0) {
				item = gm_QueryEntities((int) list, 1, 4, *proto);
				while (item != 0) {
					if (*item > slot->type.u16)
						d3_SetSubtreeVisible(record, 0);
					item = gm_NextEntityQueryMatch();
				}
			}
		}
		goto label_5aab;
label_59eb:
		if (*entry != 0x1d) {
			slot = gm_QueryEntities((int) *(void**) (g_7f3ee0 + 0x5d), 2, 6, 0, id);
			if (slot != 0) {
				d3_SetSubtreeVisible(record, 1);
				((D3_OBJECT_VIEW_TL*) record)->f_204.p = (char *) slot;
				if ((*entry == 6 || *entry == 2) && d2_InteriorBuilding != 0) {
					if (gm_GetEntityUiFlags(gm_LocalPlayerSlot, g_7f3ee0, slot, 0) & 0x4000) {
						((D3_OBJECT_VIEW_TL*) record)->unbekannt_220.u32 = 1;
						slot->f_18.p = record;
						goto label_5aab;
					}
				} else {
					((D3_OBJECT_VIEW_TL*) record)->unbekannt_220.u32 = 0;
				}
				slot->f_18.p = record;
				goto label_5aab;
			}
		}
label_5a7a:
		if (((OBJECT_PROTOTYPE*) lpObjektePROT)[id].kind != 0x1d && ((OBJECT_PROTOTYPE*) lpObjektePROT)[id].kind != 0x21) {
			((D3_OBJECT_VIEW_TL*) record)->f_204.u32 = 0;
			if (((D3_OBJECT_VIEW_TL*) record)->flags2.s32 != 1)
				d3_SetSubtreeVisible(record, 0);
		}
label_5aab:
		if (slot != 0 && (slot->f_13.u8 & 0xa0) != 0) {
			if (((D3_OBJECT_VIEW_TL*) record)->zeichendaten.s32 != 0) {
				float value;
				int scaled;
				char* handle;

				if (d3_ComputeObjectBoundingSphere(record, d3_ActiveCamera, buf, &value)) {
					scaled = (value * dbl_1_5);
					handle = evt_LoadGfxScript("Effekte/upgrade2.esc");
					if (handle != 0)
						evt_CallScriptFunction(handle, 6, (int) buf[0], (int) buf[1],
							(int) buf[2], (int) value, scaled, record);
				}
			}
			slot->f_13.u8 &= 0x5f;
		}
	}
	if (strncmp(record, "no_", 3) == 0) {
		idx = gm_FindObjektPrototypeByName(record + 6);
		if (idx != -1) {
			if (((OBJECT_PROTOTYPE*) lpObjektePROT)[idx].kind == 2) {
				if (gm_QueryEntities(*(int*) (g_7f3ee0 + 0x5d), 1, 0, idx) != 0)
					d3_SetSubtreeVisible(record, 0);
				else
					d3_SetSubtreeVisible(record, 1);
			} else {
				if (gm_QueryEntities((int) list, 1, 0, idx) != 0)
					d3_SetSubtreeVisible(record, 0);
				else
					d3_SetSubtreeVisible(record, 1);
			}
		}
	} else if (strncmp(record, "pfl_", 4) == 0
			|| strncmp(record, "vg_", 3) == 0) {
		if (((D3_OBJECT_VIEW_TL*) record)->kontext.s32 != 0) {
			SelectTextureSet(record, ((D3_OBJECT_VIEW_TL*) record)->kontext.s32, d3_CurrentSeason, 1);
			return;
		}
		SelectTextureSet(record, ((D3_OBJECT_VIEW_TL*) record)->zeichendaten.s32 + 0xf4,
			d3_CurrentSeason, 1);
	}
}
