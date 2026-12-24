#if defined(REBREW_GOLD)
#include <string.h>

extern char* g_76fa84;
extern char* d3_ViewedBuildingRecord;
extern char* lpObjektePROT;
extern char* lpGebaeudePROT;
extern char* d2_InteriorBuilding;
extern unsigned short gm_LocalPlayerSlot;
extern char* d3_ActiveCamera;
extern char d3_CurrentSeason;
extern double g_5eb8e8;

extern void* gm_QueryEntities(int list, int a, int b, ...);
extern void* gm_NextEntityQueryMatch(void);
extern int gm_IsRawItem(int i);
extern int gm_FindObjektPrototypeByName(char* name);
extern int gm_GetEntityUiFlags(int a, char* table, char* record, int mode);
extern void d3_SetSubtreeVisible(char* record, int mode);
extern void d3_InflateObject(char* object);
extern char d3_ComputeObjectBoundingSphere(char* obj, char* cam, float* center, float* radius);
extern void* evt_LoadGfxScript(char* name);
extern int evt_CallScriptFunction(void* handle, int a, ...);
extern void SelectTextureSet(char* record, int target, char mode, int flag);
/* ADDRESS: GOLD 0x00511f50 */
void d3_UpdateBuildingSlotVisibility(char* record)
{
	char* list;
	unsigned char* entry;
	unsigned char* proto;
	char* slot;
	unsigned short* item;
	char* table;
	unsigned int id;
	int k0;
	unsigned int id2;
	char k1;
	int idx;
	float buf[4];

	slot = 0;
	id = *(unsigned int*) (record + 0x48) & 0xffffff;
	k0 = record[0x4b];
	if (g_76fa84 != 0) {
		list = (char*) *(int*) (g_76fa84 + 0x14);
	}
	else {
		list = (char*) *(int*) (d3_ViewedBuildingRecord + 0x5d);
	}
	if (k0 == 1) {
		entry = (unsigned char*) (lpObjektePROT + id * 65);
		if (*entry != 2 && *entry != 0x1d && *entry != 0x21 && *entry != 6 &&
			(slot = gm_QueryEntities((int) list, 1, 0, id)) != 0) {
			*(unsigned int*) (slot + 0x18) = 0;
			table = *(char**) (record + 0x1f8);
			if (table != 0) {
				id2 = *(unsigned int*) (table + 0x48) & 0xffffff;
				k1 = table[0x4b];
				if (k1 == 1) {
					unsigned short* other;

					other = gm_QueryEntities((int) list, 1, 0, id2);
					if (other != 0) {
						d3_SetSubtreeVisible(record, 1);
						*(char**) (record + 0x200) = slot;
						*(unsigned int*) (record + 0x224) = 0;
						*(char**) (slot + 0x18) = record;
						if (gm_IsRawItem(*(unsigned short*) slot) != 0) {
							item = gm_QueryEntities((int) list, 1, 4, *entry);
							while (item != 0) {
								unsigned short itemId;
								unsigned short slotId;

								itemId = *item;
								slotId = *(unsigned short*) slot;
								if (itemId != slotId) {
									unsigned char* row;
									int best;
									int second;
									int i;

									best = -1;
									second = -1;
									row = (unsigned char*) (lpGebaeudePROT +
															*(unsigned char*) d3_ViewedBuildingRecord * 0x24d);
									for (i = 0; i < row[0x22]; i++) {
										if ((((unsigned short*) (row + 0x23))[i] & 0x7fff) != 0) {
											if (itemId == (((unsigned short*) (row + 0x23))[i] & 0x7fff)) {
												best = i;
											}
											else if (slotId == (((unsigned short*) (row + 0x23))[i] & 0x7fff)) {
												second = i;
											}
										}
									}
									if (best != -1 && best > second) {
										d3_SetSubtreeVisible(record, 0);
									}
								}
								item = gm_NextEntityQueryMatch();
							}
						}
						proto = (unsigned char*) (lpObjektePROT + *other * 65);
						if (gm_IsRawItem(*(unsigned short*) slot) != 0) {
							item = gm_QueryEntities((int) list, 1, 4, *proto);
							while (item != 0) {
								if (*item > *other) {
									d3_SetSubtreeVisible(record, 0);
								}
								item = gm_NextEntityQueryMatch();
							}
						}
					}
					else {
						d3_SetSubtreeVisible(record, 0);
						*(unsigned int*) (record + 0x200) = 0;
					}
				}
				else {
					d3_SetSubtreeVisible(record, 1);
					*(char**) (record + 0x200) = slot;
					*(unsigned int*) (record + 0x224) = 0;
					*(char**) (slot + 0x18) = record;
					if (gm_IsRawItem(*(unsigned short*) slot) != 0) {
						item = gm_QueryEntities((int) list, 1, 4, *entry);
						while (item != 0) {
							if (*item > *(unsigned short*) slot) {
								d3_SetSubtreeVisible(record, 0);
							}
							item = gm_NextEntityQueryMatch();
						}
					}
				}
			}
			else {
				unsigned short* item;

				proto = (unsigned char*) (lpObjektePROT + id * 65);
				d3_SetSubtreeVisible(record, 1);
				*(char**) (record + 0x200) = slot;
				if (*proto != 0x1d) {
					*(unsigned int*) (record + 0x224) = 0;
				}
				*(char**) (slot + 0x18) = record;
				if (gm_IsRawItem(*(unsigned short*) slot) != 0) {
					item = gm_QueryEntities((int) list, 1, 4, *proto);
					while (item != 0) {
						if (*item > *(unsigned short*) slot) {
							d3_SetSubtreeVisible(record, 0);
						}
						item = gm_NextEntityQueryMatch();
					}
				}
			}
		}
		else if (
			*entry != 0x1d && (slot = gm_QueryEntities(*(int*) (d3_ViewedBuildingRecord + 0x5d), 2, 6, 0, id)) != 0
		) {
			{
				d3_SetSubtreeVisible(record, 1);
				*(char**) (record + 0x200) = slot;
				if ((*entry == 6 || *entry == 2) && d2_InteriorBuilding != 0) {
					if (gm_GetEntityUiFlags(gm_LocalPlayerSlot, d3_ViewedBuildingRecord, slot, 0) & 0x4000) {
						*(unsigned int*) (record + 0x224) = 1;
					}
				}
				else {
					*(unsigned int*) (record + 0x224) = 0;
				}
				*(char**) (slot + 0x18) = record;
			}
		}
		else if (lpObjektePROT[id * 65] != 0x1d && lpObjektePROT[id * 65] != 0x21) {
			*(unsigned int*) (record + 0x200) = 0;
			do {
				if (*(int*) (record + 0x218) == 1) {
					break;
				}
				d3_SetSubtreeVisible(record, 0);
			} while (0);
		}
	label_5aab:
		if (slot != 0 && (*(unsigned char*) (slot + 0x13) & 0xa0) != 0) {
			if (*(int*) (record + 0x1cc) == 0) {
				d3_InflateObject(record);
			}
			if (*(int*) (record + 0x1ec) != 0) {
				float value;
				int scaled;
				void* handle;

				do {
					if (!d3_ComputeObjectBoundingSphere(record, d3_ActiveCamera, buf, &value)) {
						break;
					}
					scaled = (value * g_5eb8e8);
					handle = evt_LoadGfxScript("Effekte/upgrade2.esc");
					if (handle != 0) {
						evt_CallScriptFunction(
							handle,
							6,
							(int) buf[0],
							(int) buf[1],
							(int) buf[2],
							(int) value,
							scaled,
							record
						);
					}
				} while (0);
			}
			*(unsigned char*) (slot + 0x13) &= 0x5f;
		}
	}
	if (strncmp(record, "no_", 3) == 0) {
		idx = gm_FindObjektPrototypeByName(record + 6);
		if (idx != -1) {
			if (lpObjektePROT[idx * 65] == 2) {
				if (gm_QueryEntities(*(int*) (d3_ViewedBuildingRecord + 0x5d), 1, 0, idx) != 0) {
					d3_SetSubtreeVisible(record, 0);
				}
				else {
					d3_SetSubtreeVisible(record, 1);
				}
			}
			else {
				if (gm_QueryEntities((int) list, 1, 0, idx) != 0) {
					d3_SetSubtreeVisible(record, 0);
				}
				else {
					d3_SetSubtreeVisible(record, 1);
				}
			}
		}
	}
	else if (strncmp(record, "pfl_", 4) == 0 || strncmp(record, "vg_", 3) == 0) {
		if (*(int*) (record + 0x1cc) != 0) {
			SelectTextureSet(record, *(int*) (record + 0x1cc), d3_CurrentSeason, 1);
			return;
		}
		SelectTextureSet(record, *(int*) (record + 0x1ec) + 0xf4, d3_CurrentSeason, 1);
	}
}
#else
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view_tl.h"

#include <string.h>
#ifdef REBREW_GOLD
typedef union SLOT_RECORD_FIELD {
	char* p;
	int s32;
	unsigned int u32;
} SLOT_RECORD_FIELD;

/* SIZE 0x228 */
typedef struct SLOT_RECORD_VIEW {
	char pad000[0x48];
	SLOT_RECORD_FIELD f_48;
	char pad04c[0x180];
	SLOT_RECORD_FIELD kontext;
	char pad1d0[0x1c];
	SLOT_RECORD_FIELD zeichendaten;
	char pad1f0[8];
	SLOT_RECORD_FIELD eltern;
	char pad1fc[4];
	SLOT_RECORD_FIELD item_instance;
	char pad204[0x14];
	SLOT_RECORD_FIELD flags2;
	char pad21c[8];
	SLOT_RECORD_FIELD pick_mask;
} SLOT_RECORD_VIEW;
#define SLOT_ITEM item_instance
#else
typedef D3_OBJECT_VIEW_TL SLOT_RECORD_VIEW;
#define SLOT_ITEM f_204
#endif
extern char* g_7f3b24;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
extern unsigned char d3_CurrentSeason;

extern void* gm_QueryEntities(int list, int arg_count, int filter_kind, ...);
extern void* gm_NextEntityQueryMatch(void);
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
extern void d3_SetSubtreeVisible(char* record, int mode);
extern void* evt_LoadGfxScript(char* name);
extern int evt_CallScriptFunction(char* handle, int a, ...);
extern void SelectTextureSet(char* record, int target, char mode, int flag);

/* ADDRESS: GOLDTL 0x005156a0 */
/* ADDRESS: GOLDDE 0x00511f20 */
/* ADDRESS: GOLDDETL 0x00500110 */
void d3_UpdateBuildingSlotVisibility(char* record)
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
	id = ((SLOT_RECORD_VIEW*) record)->f_48.u32 & 0xffffff;
	k0 = record[0x4b];
	if (g_7f3b24 != 0) {
		list = (char*) *(int*) (g_7f3b24 + 0x14);
	}
	else {
		list = (char*) *(int*) (d3_ViewedBuildingRecord + 0x5d);
	}
	if (k0 == 1) {
		entry = (unsigned char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id];
		if (*entry == 2) {
			goto query_slot_entity;
		}
		if (*entry == 0x1d) {
			goto hide_unoccupied_slot;
		}
		if (*entry == 0x21 || *entry == 6) {
			goto query_slot_entity;
		}
		slot = gm_QueryEntities((int) list, 1, 0, id);
		if (slot == 0) {
			goto query_slot_entity;
		}
		slot->f_18.u32 = 0;
		table = ((SLOT_RECORD_VIEW*) record)->eltern.p;
		if (table != 0) {
			id2 = ((SLOT_RECORD_VIEW*) table)->f_48.u32 & 0xffffff;
			k1 = table[0x4b];
			if (k1 == 1) {
				unsigned short* other;

				other = gm_QueryEntities((int) list, 1, 0, id2);
				if (other != 0) {
					d3_SetSubtreeVisible(record, 1);
					((SLOT_RECORD_VIEW*) record)->SLOT_ITEM.p = (char*) slot;
					((SLOT_RECORD_VIEW*) record)->pick_mask.u32 = 0;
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
								row =
									&((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) d3_ViewedBuildingRecord];
								for (i = 0; i < row->component_count; i++) {
									if ((row->components[i] & 0x7fff) != 0) {
										if (itemId == (row->components[i] & 0x7fff)) {
											best = i;
										}
										else if (slotId == (row->components[i] & 0x7fff)) {
											second = i;
										}
									}
								}
								if (best != -1 && best > second) {
									d3_SetSubtreeVisible(record, 0);
								}
							}
							item = gm_NextEntityQueryMatch();
						}
					}
					proto = (unsigned char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*other];
					if (gm_IsRawItem(slot->type.u16) != 0) {
						item = gm_QueryEntities((int) list, 1, 4, *proto);
						while (item != 0) {
							if (*item > *other) {
								d3_SetSubtreeVisible(record, 0);
							}
							item = gm_NextEntityQueryMatch();
						}
					}
				}
				else {
					d3_SetSubtreeVisible(record, 0);
					((SLOT_RECORD_VIEW*) record)->SLOT_ITEM.u32 = 0;
				}
			}
			else {
				d3_SetSubtreeVisible(record, 1);
				((SLOT_RECORD_VIEW*) record)->SLOT_ITEM.p = (char*) slot;
				((SLOT_RECORD_VIEW*) record)->pick_mask.u32 = 0;
				slot->f_18.p = record;
				if (gm_IsRawItem(slot->type.u16) != 0) {
					item = gm_QueryEntities((int) list, 1, 4, *entry);
					while (item != 0) {
						if (*item > slot->type.u16) {
							d3_SetSubtreeVisible(record, 0);
						}
						item = gm_NextEntityQueryMatch();
					}
				}
			}
		}
		else {
			proto = (unsigned char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id];
			d3_SetSubtreeVisible(record, 1);
			((SLOT_RECORD_VIEW*) record)->SLOT_ITEM.p = (char*) slot;
			if (*proto != 0x1d) {
				((SLOT_RECORD_VIEW*) record)->pick_mask.u32 = 0;
			}
			slot->f_18.p = record;
			if (gm_IsRawItem(slot->type.u16) != 0) {
				item = gm_QueryEntities((int) list, 1, 4, *proto);
				while (item != 0) {
					if (*item > slot->type.u16) {
						d3_SetSubtreeVisible(record, 0);
					}
					item = gm_NextEntityQueryMatch();
				}
			}
		}
		goto play_slot_upgrade_effect;
	query_slot_entity:
		if (*entry != 0x1d) {
			slot = gm_QueryEntities((int) *(void**) (d3_ViewedBuildingRecord + 0x5d), 2, 6, 0, id);
			if (slot != 0) {
				d3_SetSubtreeVisible(record, 1);
				((SLOT_RECORD_VIEW*) record)->SLOT_ITEM.p = (char*) slot;
				if ((*entry == 6 || *entry == 2) && d2_InteriorBuilding != 0) {
					if (((int (*)(int a, void* table, void* record, int mode))
							 gm_GetEntityUiFlags)(gm_LocalPlayerSlot, d3_ViewedBuildingRecord, slot, 0) &
						0x4000) {
						((SLOT_RECORD_VIEW*) record)->pick_mask.u32 = 1;
						slot->f_18.p = record;
						goto play_slot_upgrade_effect;
					}
				}
				else {
					((SLOT_RECORD_VIEW*) record)->pick_mask.u32 = 0;
				}
				slot->f_18.p = record;
				goto play_slot_upgrade_effect;
			}
		}
	hide_unoccupied_slot:
		if (((OBJECT_PROTOTYPE*) lpObjektePROT)[id].kind != 0x1d &&
			((OBJECT_PROTOTYPE*) lpObjektePROT)[id].kind != 0x21) {
			((SLOT_RECORD_VIEW*) record)->SLOT_ITEM.u32 = 0;
			if (((SLOT_RECORD_VIEW*) record)->flags2.s32 != 1) {
				d3_SetSubtreeVisible(record, 0);
			}
		}
	play_slot_upgrade_effect:
		if (slot != 0 && (slot->f_13.u8 & 0xa0) != 0) {
#ifdef REBREW_GOLD
			if (((SLOT_RECORD_VIEW*) record)->kontext.s32 == 0) {
				d3_InflateObject(record);
			}
#endif
			if (((SLOT_RECORD_VIEW*) record)->zeichendaten.s32 != 0) {
				float value;
				int scaled;
				char* handle;

				if (d3_ComputeObjectBoundingSphere(record, d3_ActiveCamera, buf, &value)) {
					scaled = (value * 1.5);
					handle = evt_LoadGfxScript("Effekte/upgrade2.esc");
					if (handle != 0) {
						evt_CallScriptFunction(
							handle,
							6,
							(int) buf[0],
							(int) buf[1],
							(int) buf[2],
							(int) value,
							scaled,
							record
						);
					}
				}
			}
			slot->f_13.u8 &= 0x5f;
		}
	}
	if (strncmp(record, "no_", 3) == 0) {
		idx = gm_FindObjektPrototypeByName(record + 6);
		if (idx != -1) {
			if (((OBJECT_PROTOTYPE*) lpObjektePROT)[idx].kind == 2) {
				if (gm_QueryEntities(*(int*) (d3_ViewedBuildingRecord + 0x5d), 1, 0, idx) != 0) {
					d3_SetSubtreeVisible(record, 0);
				}
				else {
					d3_SetSubtreeVisible(record, 1);
				}
			}
			else {
				if (gm_QueryEntities((int) list, 1, 0, idx) != 0) {
					d3_SetSubtreeVisible(record, 0);
				}
				else {
					d3_SetSubtreeVisible(record, 1);
				}
			}
		}
	}
	else if (strncmp(record, "pfl_", 4) == 0 || strncmp(record, "vg_", 3) == 0) {
		if (((SLOT_RECORD_VIEW*) record)->kontext.s32 != 0) {
			SelectTextureSet(record, ((SLOT_RECORD_VIEW*) record)->kontext.s32, d3_CurrentSeason, 1);
			return;
		}
		SelectTextureSet(record, ((SLOT_RECORD_VIEW*) record)->zeichendaten.s32 + 0xf4, d3_CurrentSeason, 1);
	}
}
#endif
