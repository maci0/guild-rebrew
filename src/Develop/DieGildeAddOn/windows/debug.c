/* clang-format off */
#include <stdio.h>
#include "Units/units_storage.h"
#include "Units/d3/d3_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/windows/windows_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_header.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_04.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_03.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include <string.h>
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/season_slots.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/entity.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */

#if !defined(REBREW_GOLD)

#define HOUSES 768

typedef struct {
	unsigned short x0;
	char pad2[0x2e];
	char name[0x148];
	int x178;
	char pad17c[0xa0];
} Player;

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x5c];
	int used;
	char pad60[0x290];
	void* ent;
} Ctl_5b4c80;

/* SIZE 0x21c */
typedef struct {
	unsigned short slot;
	char pad2[0x21a];
} Ent_5b4c80;

typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char b;
} Rgb5b4f;

/* SIZE 0x1c */
typedef struct {
	int type;
	char pad4[0x18];
} Cell5b4f;

typedef struct {
	char pad0[0x20];
	int n;
	Cell5b4f* cells;
	unsigned char* data;
} Map5b4f;

typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char b;
} Rgb5b52;

/* SIZE 0x1c */
typedef struct {
	int type;
	char pad4[0x18];
} Cell5b52;

typedef struct {
	char pad0[0x20];
	int n;
	Cell5b52* cells;
	unsigned char* data;
} Map5b52;

extern char* d2_SmapDebugObjects[];
extern int d2_SmapDebugObjectCount;
int d2_CreateWindow(int, int, int, int, int);
void d2_SetElementFont(int, int);
void d3_EnumObjectsUniverse(char* scene, int node, int flags, void* callback, int context);
int io_AppendText(char*, ...);
void d3_TransformPoint(char*, char*, float*);
int main_RunFrameLoop(void*, int);
int d2_UpdateWindowDrag(char*);
void d2_CloseWindow(int);
int d3sm_GetMemorySize(int);
float eval_ObjektPreis2Credits(int id, int pct);
int d2_LoadForm(int, int, char*);
int d2_GetWindowListItem(int, int, int);
void d2_SetForm(int, int);
void cm_SendCopyEntityData(void*);
void cm_EnqueueStagedPacket(void*);
void cut_ExecuteCutscene(void*);
void gm_AddTime(void*, int, int, int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
int gm_RandomMod(unsigned short);
int he_StartHandlungSearch(int, int, int);
int he_fn_Handlung(void);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int gm_LookupSpecialObject(int);
void d2_SetFormVisibility(int, int);
void* d2_OpenTargetPicker(void*, char*, int, int);
void cm_SendLogAction(char*);
void cm_SendTraceEnd(char*);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_RequestChangeAttribute(void);
void cm_RequestAllocSpieler(char, int, int, short, int, char, char, char);
int d2_CreateChildWindow(int x, int y, int cx, int cy, int flags, int win);
void d2_CenterForm(int, int);
void* gm_FindNextFilteredEntity(void);

#if !defined(REBREW_GOLDDETL)
int d2_SmapDebugObjectCount = 0;
char* d2_SmapDebugObjects[128];

/* ADDRESS: GOLDTL 0x005b3460 */
char d2_CollectDebugObject(int value)
{
	int count;

	count = d2_SmapDebugObjectCount;
	if (count < 0x80) {
		*(int*) (((int) d2_SmapDebugObjects) + count * 4) = value;
		d2_SmapDebugObjectCount = count + 1;
		return 1;
	}
	return 0;
}

void d2_ShowSmapDiagnostics(void)
{
	int w;
	int x;
	int y;
	int z;
	float v[4];
	char buf[0x80];
	int i;
	char* map;
	char* e;
	int c;
	D2_WIN* win;

	w = d2_CreateWindow(0x20, 0x60, 0x280, 0x190, 0x414);
	d2_SetElementFont(((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[w].slot, 0x54);
	d2_SmapDebugObjectCount = 0;
	d3_EnumObjectsUniverse(((char*) d3_ActiveScene), 0, 0x100, (void*) d2_CollectDebugObject, 0);
	io_AppendText("Dummy\t\t\t\t\t\t\t\t\t\tInfo$A");
	io_AppendText("========================================$A");
	for (i = 0; i < d2_SmapDebugObjectCount; i++) {
		memset(buf, 0, sizeof(buf));
		d2_CurrentWindowId = w;
		map = *(char**) (((char*) d3_ActiveScene) + 0xb0);
		e = d2_SmapDebugObjects[i];
		d3_TransformPoint(e, e + 0x4c, v);
		if (map != 0 && d3sm_3D2SuperMap((float*) map, v, &x, &y, (float*) &z)) {
			c = *(int*) (*(char**) (map + 0x24) + (*(int*) (map + 0x20) * y + x) * 28);
			if (c == 0 || c == 10) {
				strcat(buf, "smap-pos is blocked  ");
			}
		}
		else {
			strcat(buf, "No smap or pos out of range  ");
		}
		io_AppendText("%s:$6T%s$A", d2_SmapDebugObjects[i], buf);
	}
	if (main_RunFrameLoop((void*) d2_ShowSmapDiagnostics, 0x657c7) != 0) {
		win = &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[w];
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
			d2_UpdateWindowDrag((char*) win);
		} while (main_RunFrameLoop((void*) d2_ShowSmapDiagnostics, 0x657c7) != 0);
	}
	d2_CloseWindow(w);
}
#endif

void d2_ShowScriptMemory(void)
{
	D2_WIN* w;
	char buf[0x100];
	int h;
	int total;
	int i;
	EVT_SCRIPT_RECORD* e;

	h = d2_CreateWindow(0x20, 0x60, 0x280, 0x190, 0x414);
	d2_SetElementFont(((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[h].slot, 0x54);
	while (main_RunFrameLoop((void*) d2_ShowScriptMemory, 0x657c7) != 0) {
		w = &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[h];
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		d2_CurrentWindowId = h;
		io_AppendText("$C");
		io_AppendText("Scripts running no:%i$N", evt_CountActiveScripts());
		io_AppendText("Id       Name     \t\t\t      FunctionCnt  VarCnt   UsedMem$A");
		io_AppendText("============================================================$A");
		total = 0;
		for (i = 0; i < 128; i++) {
			e = (EVT_SCRIPT_RECORD*) (evt_ScriptSlots + i * 0xc98);
			if ((((char*) e)[0] != 0 && e->f_100 != -1) || (e->f_124 & 1)) {
				sprintf(buf, "%i  %s   %i   %i   %i$A", e->f_100, e, e->f_110, e->f_114, evt_CalcScriptMemSize(e));
				io_AppendText(buf);
				total += evt_CalcScriptMemSize(e);
			}
		}
		io_AppendText("Total-Memory:%i$N", total);
		d2_UpdateWindowDrag((char*) w);
	}
	d2_CloseWindow(h);
}

void d2_ShowMemoryStats(void)
{
	D2_WIN* w;
	int h;
	int total;
	int n;
	int v;
	char* p;

	h = d2_CreateWindow(0x20, 0x60, 0x280, 0x190, 0x414);
	d2_SetElementFont(((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[h].slot, 0x54);
	while (main_RunFrameLoop((void*) d2_ShowMemoryStats, 0x657c7) != 0) {
		w = &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[h];
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		d2_CurrentWindowId = h;
		io_AppendText((char*) ((int) "$C"));
		io_AppendText("Memory used in this universe:$A");
		total = d3_GetSceneMemorySize(0x1ff, 0x80, 0);
		io_AppendText("Textures:$4T%i Bytes$A", total);
		v = d3_GetSceneMemorySize(0x1ff, 1, 0);
		total += v;
		io_AppendText("Object-Instances:$4T%i Bytes$A", v);
		v = d3_GetSceneMemorySize(0x1ff, 2, 0);
		total += v;
		io_AppendText("StockObjects:$4T%i Bytes$A", v);
		v = d3sm_GetMemorySize(*(int*) (((char*) d3_ActiveScene) + 0xb0));
		total += v;
		io_AppendText("Supermap:$4T%i Bytes$A", v);
		v = d3_GetTerrainMemorySize((D3_TERRAIN_TEX*) d3_CurrentFloor, 1);
		total += v;
		io_AppendText("Floor:$4T%i Bytes$A", v);
		v = d3_GetSceneMemorySize(0x1ff, 0x28, 0);
		total += v;
		io_AppendText("Animations:$4T%i Bytes$A", v);
		n = 0;
		for (p = (*(char**) ((char*) d3_RootData.d3_AnimListEndSentinel + 0x160));
			 p != d3_SceneCtxData.d3_AnimListSentinel;
			 p = *(char**) (p + 0x160)) {
			n += d3_GetAnimSize(p);
		}
		io_AppendText("Animations total:$4T%i Bytes$A", n);
		io_AppendText("Total:$4T%i Bytes$2A", total);
		io_AppendText("Charactercount:$4T%i$A", ch_CountCharacters(-1, 1));
		io_AppendText("Playercount:$4T%i$A", gm_ActiveCharacterCount);
		io_AppendText("Objectcount:$4T%i$A", gm_ActiveObjectCount);
		d2_UpdateWindowDrag((char*) w);
	}
	d2_CloseWindow(h);
}

/* ADDRESS: GOLDTL 0x005b39c0 */
void d2_ShowLagerInventoryDebug(void)
{
	MARKET_STOCK_SLOT* stock_slot;
	char* town_slot_start;
	char* slot_cursor;
	char* town;
	int window_id;
	int slots_remaining;
	int object_id;
	char* prototype;
	int fourth_stat;
	int third_stat;
	D2_WIN* window;

	window_id = d2_CreateWindow(0x20, 0x60, 0x280, 0x190, 0x414);
	d2_SetElementFont(((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[window_id].slot, 0x54);
	if (main_RunFrameLoop((void*) d2_ShowLagerInventoryDebug, 0x657c7) != 0) {
		window = &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[window_id];
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
			d2_CurrentWindowId = window_id;
			io_AppendText(str_dollar_C);
			/* First stock slot + 0x1c. The linked market table is a stub. */
			town_slot_start = (char*) &spiel_MarketCoreArea.gm_SeasonTable + 0x10 + 0x1c;
			town = gm_TownBaseBlock.gm_TownTable;
			do {
				if (*town == 0) {
					break;
				}
				io_AppendText("$N%s:$A", town);
				io_AppendText("=================$A");
				slots_remaining = 0x55;
				slot_cursor = town_slot_start;
				do {
					stock_slot = (MARKET_STOCK_SLOT*) (slot_cursor - 0x1c);
					if (*(volatile unsigned short*) (slot_cursor - 0x1c) != 0 && stock_slot->active != 0) {
						object_id = stock_slot->objekt_id;
						prototype = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[object_id];
						third_stat = ((SEASON_SLOT*) stock_slot)->market_bought_count;
						fourth_stat = ((SEASON_SLOT*) stock_slot)->market_sold_count;

						io_AppendText(
							"%s:$3T %i $5T %2f$7T %T$9T %T  %i %i %i %i$A",
							prototype + 1,
							(int) stock_slot->basis,
							stock_slot->price_factor,
							(int) stock_slot->price,
							(int) eval_ObjektPreis2Credits(object_id, 100),
							stock_slot->unk_010,
							stock_slot->consumed_count,
							third_stat,
							fourth_stat
						);
					}
					slot_cursor += 0x80;
					slots_remaining--;
				} while (slots_remaining);
				town += 0x2f4;
				town_slot_start += 0x2a90;
			} while ((int) town < ((int) &gm_TownBaseBlock.gm_TownTable + 0xbd0));
			d2_UpdateWindowDrag((char*) window);
		} while (main_RunFrameLoop((void*) d2_ShowLagerInventoryDebug, 0x657c7) != 0);
	}
	d2_CloseWindow(window_id);
}

void d2_RunTheatreCutscenePicker(void)
{
	char msg[0xf8];
	char m[0x114];
	CM_CUTSCENE_HEADER* m_record = (CM_CUTSCENE_HEADER*) m;
	int types[3];
	int item[11];
	int i;
	int k;
	int p;
	BUILDING_RECORD* r;

	memset(msg, 0, sizeof(msg));
	item[7] = d2_LoadForm(0, 0, "misc\\theatre");
	d2_CenterDialogWindows(item[7]);
	d2_SetForm(item[7], 0);
	item[2] = d2_GetWindowListItem(item[7], 0, io_AppendText("%ia[Hochzeit]$N"));
	item[4] = d2_GetWindowListItem(item[7], 0, io_AppendText("%ia[Tod]$N"));
	item[8] = d2_GetWindowListItem(item[7], 0, io_AppendText("%ia[Pleite]$N"));
	item[9] = d2_GetWindowListItem(item[7], 0, io_AppendText("%ia[Hinrichtung]$N"));
	item[6] = d2_GetWindowListItem(item[7], 0, io_AppendText("%ia[Pacht]$N"));
	item[10] = d2_GetWindowListItem(item[7], 0, io_AppendText("%ia[Geburt]$N"));
	item[0] = d2_GetWindowListItem(item[7], 0, io_AppendText("%ia[Pest]$N"));
	item[1] = d2_GetWindowListItem(item[7], 0, io_AppendText("%ia[Brand]$N"));
	item[3] = d2_GetWindowListItem(item[7], 0, io_AppendText("%ia[Sturm]$N"));
	item[5] = d2_GetWindowListItem(item[7], 0, io_AppendText("%ia[Duell]$N"));
	while (main_RunFrameLoop((void*) d2_RunTheatreCutscenePicker, 0x657c7)) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			memset(m, 0, sizeof(m));
			k = d2_CurrentElementId;
			if (k == item[9]) {
				m[8] = 5;
				m[0x26] = 0x20;
				m_record->f_14 = -1;
				m[0x30] = 2;
				m_record->f_c =
					((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x34) = ((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[5].entity_id;
				*(int*) (m + 0x38) =
					((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				m[0x7c] = gm_RandomMod(5);
				i = 0;
				p = ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x166);
				while (p < ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x65566)) {
					if (*(char*) p == 0xd) {
						*(int*) (m + 0x3c) =
							((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id;
						break;
					}
					p += 0x21c;
					i++;
				}
				i = 0;
				p = ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x166);
				while (p < ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x65566)) {
					if (*(char*) p == 0xf) {
						*(int*) (m + 0x40) =
							((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id;
						break;
					}
					p += 0x21c;
					i++;
				}
				i = 0;
				p = ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x166);
				while (p < ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x65566)) {
					if (*(char*) p == 0xe) {
						*(int*) (m + 0x44) =
							((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id;
						break;
					}
					p += 0x21c;
					i++;
				}
				*(pos14_7f4c00*) &m[0x18] = *&gm_ClockTimestampNow;
				gm_AddTime(m + 0x18, 0, 0x1e, 0);
				cm_EnqueueStagedPacket(m);
			}
			else if (k == item[2]) {
				r = gm_StartFilteredEntitySearch(1, 5, 7);
				m[8] = 6;
				m[0x26] = 0x20;
				m_record->f_14 = r->entity_id.s32;
				m[0x30] = 2;
				m_record->f_c =
					((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x34) =
					((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x38) = *(int*) (((char*) &(
												  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
											  )[gm_LocalPlayerSlot]) +
											  0x658);
				cut_ExecuteCutscene(m);
			}
			else if (k == item[8]) {
				m[8] = 9;
				m[0x26] = 0x20;
				m_record->f_14 = -1;
				m[0x30] = 1;
				m_record->f_c =
					((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x34) =
					((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				cut_ExecuteCutscene(m);
			}
			else if (k == item[4]) {
				m[8] = 8;
				m[0x30] = 1;
				m_record->f_c =
					((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x34) =
					((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				m[0x26] = 0x20;
				m_record->f_14 = -1;
				cut_ExecuteCutscene(m);
				main_ExitGameLoopFlag = 0;
			}
			else if (k == item[10]) {
				memset(m, 0, sizeof(m));
				m[8] = 7;
				m[0x30] = 2;
				m_record->f_c =
					((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x34) =
					((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x38) =
					((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				*(pos14_7f4c00*) &m[0x18] = *&gm_ClockTimestampNow;
				m[0x26] = 0x20;
				m_record->f_14 = -1;
				cut_ExecuteCutscene(m);
				main_ExitGameLoopFlag = 0;
			}
			else if (k == item[6]) {
				types[0] = 0xb;
				types[1] = 0xd;
				types[2] = 0xc;
				i = 0;
				p = ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x2);
				while (i < 8 && p < ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x65402)) {
					if (*(char*) p == 6 || *(char*) p == 7 || *(char*) p == 5 || *(char*) p == 4) {
						*(int*) (m + 0x34 + i * 4) = *(int*) (p + 2);
						i++;
					}
					p += 0x21c;
				}
				r = gm_StartFilteredEntitySearch(1, 5, types[gm_RandomMod(3) & 0xffff]);
				if (r != 0) {
					m[8] = 0xa;
					m[0x26] = 0x22;
					m_record->f_14 = -1;
					m[0x30] = i;
					*(int*) (m + 0x80) = 0x3e80;
					m_record->f_c =
						((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
					*(int*) (m + 0x7c) = r->entity_id.s32;
					*(pos14_7f4c00*) &m[0x18] = *&gm_ClockTimestampNow;
					gm_AddTime(m + 0x18, 0, 0x1e, 0);
					cm_EnqueueStagedPacket(m);
				}
				main_ExitGameLoopFlag = 0;
			}
			else if (k == item[0]) {
				msg[4] = 0x59;
				((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_CityEntity + 4);
				((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
				*(pos14_7f4c00*) (msg + 0x28) = gm_ClockTimestampNow;
				msg[0x36] = 2;
				*(int*) (msg + 0x58) = (gm_RandomMod(3) & 0xffff) * 3;
				*(pos14_7f4c00*) (msg + 0x28) = gm_ClockTimestampNow;
				*(int*) (msg + 0x2e) = 0;
				if ((unsigned short) gm_ClockTimestampNow.b >= 0x17) {
					gm_AddTime(msg + 0x28, (gm_RandomMod(4) & 0xffff) + 7, (gm_RandomMod(2) & 0xffff) * 30, 0);
				}
				else {
					gm_AddTime(msg + 0x28, gm_RandomMod(4) & 0xffff, (gm_RandomMod(2) & 0xffff) * 30, 0);
				}
				cm_SendCopyEntityData(msg);
			}
			else if (k == item[1]) {
				msg[4] = 0x4e;
				((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_CityEntity + 4);
				((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
				msg[0x36] = 1;
				*(int*) (msg + 0x58) = -1;
				*(int*) (msg + 0x9c) = 0x7d0;
				*(pos14_7f4c00*) (msg + 0x28) = gm_ClockTimestampNow;
				*(int*) (msg + 0x2e) = 0;
				if ((unsigned short) gm_ClockTimestampNow.b >= 0x17) {
					gm_AddTime(msg + 0x28, (gm_RandomMod(4) & 0xffff) + 7, (gm_RandomMod(2) & 0xffff) * 30, 0);
				}
				else {
					gm_AddTime(msg + 0x28, gm_RandomMod(4) & 0xffff, (gm_RandomMod(2) & 0xffff) * 30, 0);
				}
				cm_SendCopyEntityData(msg);
			}
			else if (k == item[3]) {
				msg[4] = 0x50;
				((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_CityEntity + 4);
				((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
				*(pos14_7f4c00*) (msg + 0x28) = gm_ClockTimestampNow;
				msg[0x36] = 2;
				*(int*) (msg + 0x58) = -1;
				*(int*) (msg + 0x9c) = 0x3e8;
				if ((unsigned short) gm_ClockTimestampNow.b >= 0x17) {
					gm_AddTime(msg + 0x28, (gm_RandomMod(4) & 0xffff) + 7, (gm_RandomMod(2) & 0xffff) * 30, 0);
				}
				else {
					gm_AddTime(msg + 0x28, gm_RandomMod(4) & 0xffff, (gm_RandomMod(2) & 0xffff) * 30, 0);
				}
				cm_SendCopyEntityData(msg);
			}
			else if (k == item[5]) {
				memset(m, 0, sizeof(m));
				m[8] = 4;
				m[0x26] = 0x22;
				m_record->f_14 = -1;
				m[0x30] = 2;
				m_record->f_c =
					((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				((CM_CUTSCENE_PACKET_04*) m)->actor_entity_id =
					((EntityStruct*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
				k = 1;
				p = ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable));
				while (p < ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x65400)) {
					if (k >= 2) {
						break;
					}
					if (*(unsigned short*) p != 0xffff && *(char*) (p + 0x166) != 0 &&
						gm_LocalPlayerSlot != *(unsigned short*) p) {
						*(int*) (m + 0x34 + k * 4) = *(int*) (p + 4);
						k++;
					}
					p += 0x21c;
				}
				m[0x7c] = 0;
				*(pos14_7f4c00*) &m[0x18] = *&gm_ClockTimestampNow;
				gm_AddTime(m + 0x18, 0, 0x1e, 0);
				cm_EnqueueStagedPacket(m);
				d2_DialogCloseRequested = 2;
			}
		}
	}
	d2_DestroyForm(item[7]);
}

void d2_RunScrollPerga(void)
{
	d2_CreateScrollPerga();
	while (main_RunFrameLoop(d2_RunScrollPerga, 0x657c7) != 0) {
		d2_UpdateScrollPerga();
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyScrollPerga();
}

/* ADDRESS: GOLDTL 0x005b44b0 */
int he_CountActiveHandlungen(int* filter)
{
	int n;
	int ok;

	n = 0;
	if (filter != 0) {
		ok = he_StartHandlungSearch(1, 2, *(unsigned short*) filter);
	}
	else {
		ok = he_StartHandlungSearch(1, 2, 0xffff);
	}
	if (ok != 0) {
		do {
			n++;
		} while (he_fn_Handlung() != 0);
	}
	return n;
}

/* ADDRESS: GOLDTL 0x005b44f0 */
void d2_LeaveDebugCountersUnchanged(void)
{
}

void d2_ShowPlayerObjektCounts(void)
{
	int w;
	D2_WIN* win;
	int i;
	OBJECT_INSTANCE* e;
	int n;

	w = d2_CreateWindow(0x20, 0x60, 0x280, 0x190, 0x414);
	d2_SetElementFont(((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[w].slot, 0x54);
	if (main_RunFrameLoop((void*) d2_ShowPlayerObjektCounts, 0x657c7) != 0) {
		win = &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[w];
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
			d2_CurrentWindowId = w;
			io_AppendText("$C");
			for (i = 0; i < 768; i++) {
				if (((Player*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x0 != 0xffff) {
					n = 0;
					for (e = gm_QueryEntities(((Player*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x178, 1, 5);
						 e != 0;
						 e = gm_NextEntityQueryMatch()) {
						if (gm_LookupSpecialObject(e->type.u16) != 0 && e->f_21.s32 != 0) {
							if (n == 0) {
								io_AppendText(
									"$N%s:$A",
									((Player*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].name
								);
								io_AppendText("=================$A");
							}
							n++;
							io_AppendText("%s$3T %i$A", e->type.u16 * 2 + 0x9a8, e->f_1c.s32);
						}
					}
				}
			}
			d2_UpdateWindowDrag((char*) win);
		} while (main_RunFrameLoop((void*) d2_ShowPlayerObjektCounts, 0x657c7) != 0);
	}
	d2_CloseWindow(w);
}

/* ADDRESS: GOLDTL 0x005b4660 */
void d2_RunCharacterDebugDialog(ENTITY_SLOT* e)
{
	int flags;
	int hKill;
	int hChild;
	int hMarriage;
	int hShow;
	char names[15][0x20] = {
		"DUMMY_NPC",
		"MEISTER_NPC",
		"POLITICIAN_NPC",
		"AI_NPC",
		"NPC",
		"PLAYER",
		"REMOTE_PLAYER",
		"RELATIVE_PLAYER",
		"USED_PLAYER",
		"INVISIBLE_NPC",
		"ESKORTE",
		"RICHTER",
		"TMP_NPC",
		"PEST",
		"DEAD_PLAYER"
	};
	char buf[0x50];
	int dialog;
	int i;
	int a;
	int b;
	int d;
	void* p;

	flags = hud_State.main_LoopFlags;
	flags &= 0xffffffc7;
	dialog = d2_LoadForm(0, 0, "misc\\Messagebox_BIG");
	io_AppendText("$Z$[%1N4$]$N$L", e->entity_index.u16);
	io_AppendText("Mode:%s$A", names[e->entity_state.u8]);
	hKill = d2_GetWindowListItem(dialog, 0, io_AppendText("%it[Kill player]$A"));
	hShow = d2_GetWindowListItem(dialog, 0, io_AppendText("%it[Show He]$A"));
	hMarriage = d2_GetWindowListItem(dialog, 0, io_AppendText("%it[Marriage]$A"));
	hChild = d2_GetWindowListItem(dialog, 0, io_AppendText("%it[Get Child]$A"));
	d2_CenterDialogWindows(dialog);
	while (main_RunFrameLoop((void*) d2_RunCharacterDebugDialog, flags) != 0) {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == hKill) {
				gm_ApplyEntityHealthDelta(e->entity_index.u16, -2000);
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == hShow) {
				d2_SetFormVisibility(dialog, 0);
				d2_SetFormVisibility(dialog, 1);
			}
			else if (d2_CurrentElementId == hMarriage) {
				d2_SetFormVisibility(dialog, 0);
				if (e->spouse_entity_id == -1) {
					memset(buf, 0, 0x50);
					*(int*) (buf + 4) = e->gender.u8 ? 0x5409 : 0x540a;
					p = d2_OpenTargetPicker(buf, 0, 0, 0);
					if (p != 0) {
						cm_SendLogAction("marriage");
						cm_BeginPacketFieldDelta(p, ((ENTITY_SLOT*) p)->entity_id.s32);
						cm_AppendPacketFieldDelta(4, 1, 0x5c, ((char*) e) + 4);
						cm_RequestChangeAttribute();
						cm_BeginPacketFieldDelta((char*) e, e->entity_id.s32);
						cm_AppendPacketFieldDelta(4, 1, 0x5c, (char*) p + 4);
						cm_RequestChangeAttribute();
						cm_SendTraceEnd("marriage");
					}
				}
				d2_SetFormVisibility(dialog, 1);
			}
			else if (d2_CurrentElementId == hChild) {
				d2_SetFormVisibility(dialog, 0);
				if (e->spouse_entity_id != -1) {
					for (i = 3; i < 8; i++) {
						if (*(int*) (((char*) e) + 0x5c + i * 4) == -1) {
							if (e->gender.u8 == 0) {
								a = e->entity_id.s32;
								b = e->spouse_entity_id;
							}
							else {
								b = e->entity_id.s32;
								a = e->spouse_entity_id;
							}
							d = e->current_building.s32 ? *(int*) (e->current_building.s32 + 1) : -1;
							cm_RequestAllocSpieler(8, a, b, 0, d, 0, 0, 2);
							break;
						}
					}
				}
				d2_SetFormVisibility(dialog, 1);
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(dialog);
}

/* Modal two-column entity list: fills it once, then pumps the UI and opens
 * the entry the player picks. */
/* ADDRESS: GOLDTL 0x005b4c80 */
void d2_ShowCharacterActionDebug(void)
{
	int ids[0x300];
	D2_WIN* rp;
	int left;
	int win;
	int right;
	int fill;
	int saved;
	int n;
	int i;

	memset(ids, 0xff, sizeof(ids));
	fill = 1;
	left = d2_CreateChildWindow(0, 0, 0x140, 0x190, 0x10, win = d2_CreateWindow(0x20, 0x60, 0x280, 0x190, 0x414));
	right = d2_CreateChildWindow(0x140, 0, 0x140, 0x190, 0x10, win);
	d2_SetElementFont(((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[win].slot, 0x54);
	d2_SetElementFont(((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[left].slot, 0x54);
	d2_SetElementFont(((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[right].slot, 0x54);
	if (main_RunFrameLoop((void*) d2_ShowCharacterActionDebug, 0x657c7)) {
		rp = &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[right];
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
			if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				for (i = 0; i < 0x300; i++) {
					if (ids[i] != -1 && d2_CurrentElementId == ids[i]) {
						if (((D2_CONTROL_TL*) d2_GuiElementTable)[d2_CurrentElementId].associated_object != 0) {
							d2_RunCharacterDebugDialog(
								((D2_CONTROL_TL*) d2_GuiElementTable)[d2_CurrentElementId].associated_object
							);
						}
						break;
					}
				}
			}
			if (fill) {
				d2_CurrentWindowId = left;
				saved = *(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[left].pad3c[0x21c];
				io_AppendText((char*) ((int) "$C"));
				ids[0] = d2_GetWindowListItem(
					-1,
					d2_CurrentWindowId,
					io_AppendText((char*) ((int) "%ib[NIEMAND]$6THeCnt:%i$A"), 2, he_CountActiveHandlungen(0))
				);
				((D2_CONTROL_TL*) d2_GuiElementTable)[ids[0]].associated_object = 0;
				((D2_CONTROL_TL*) d2_GuiElementTable)[ids[0]].value_05c = 1;
				n = 1;
				for (i = 0; i < 0x300; i++) {
					if (n >= 0x40) {
						break;
					}
					ids[i] = -1;
					if (((Ent_5b4c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].slot != 0xffff) {
						ids[i] = d2_GetWindowListItem(
							-1,
							d2_CurrentWindowId,
							io_AppendText(
								(char*) ((int) "%it[%1N4]$6THeCnt:%i$A"),
								((Ent_5b4c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].slot,
								he_CountActiveHandlungen(
									(int*) &((Ent_5b4c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]
								)
							)
						);
						((D2_CONTROL_TL*) d2_GuiElementTable)[ids[i]].associated_object =
							&((Ent_5b4c80*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
						n++;
						((D2_CONTROL_TL*) d2_GuiElementTable)[ids[i]].value_05c = 1;
					}
					if (n >= 0x3f) {
						if (d2_CurrentWindowId == right) {
							break;
						}
						d2_CurrentWindowId = right;
						io_AppendText((char*) ((int) "$C"));
						n = 0;
					}
				}
				*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[left].pad3c[0x21c] = saved;
				fill = 0;
			}
			d2_UpdateWindowDrag((char*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[left]);
			d2_UpdateWindowDrag((char*) rp);
		} while (main_RunFrameLoop((void*) d2_ShowCharacterActionDebug, 0x657c7));
	}
	d2_CloseWindow(win);
	d2_CloseWindow(left);
	d2_CloseWindow(right);
}

void d2_RunSceneChecker(void)
{
	int frame;
	int h5;
	int h6;
	int h2;
	int h7;
	int h4;
	int h3;
	int h1;
	Rgb5b4f pal[256];
	int t;
	int d;
	Map5b4f* m;
	int i;
	int x;
	int y;
	int type;
	int v;
	int c;
	int k;

	frame = 0;
	t = hud_State.main_LoopFlags;
	d = d2_LoadForm(0, 0, "misc\\scenechecker");
	d2_CenterDialogWindows(d);
	d2_SetForm(d, 0);
	h1 = d2_GetWindowListItem(d, 0, io_AppendText("%ib Dummies checken...$N", 2));
	h2 = d2_GetWindowListItem(d, 0, io_AppendText("%ib Script-Info$N", 2));
	h3 = d2_GetWindowListItem(d, 0, io_AppendText("%ib Memory-Info$N", 2));
	h4 = d2_GetWindowListItem(d, 0, io_AppendText("%ib Market-Info$N", 2));
	h5 = d2_GetWindowListItem(d, 0, io_AppendText("%ib[Theatre]$N", 2));
	h6 = d2_GetWindowListItem(d, 0, io_AppendText("%ib[Show potions]$N", 2));
	h7 = d2_GetWindowListItem(d, 0, io_AppendText("%ib[Show player]$N", 2));
	while (main_RunFrameLoop(d2_RunSceneChecker, t) != 0) {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == h1) {
#if !defined(REBREW_GOLDDETL)
				d2_ShowSmapDiagnostics();
#endif
			}
			if (d2_CurrentElementId == h2) {
				d2_ShowScriptMemory();
			}
			if (d2_CurrentElementId == h3) {
				d2_ShowMemoryStats();
			}
			if (d2_CurrentElementId == h4) {
				d2_ShowLagerInventoryDebug();
			}
			if (d2_CurrentElementId == h5) {
				d2_SetFormVisibility(d, 0);
				d2_RunTheatreCutscenePicker();
				d2_SetFormVisibility(d, 1);
			}
			else if (d2_CurrentElementId == h6) {
				d2_SetFormVisibility(d, 0);
				d2_ShowPlayerObjektCounts();
				d2_SetFormVisibility(d, 1);
			}
			else if (d2_CurrentElementId == h7) {
				d2_SetFormVisibility(d, 0);
				d2_ShowCharacterActionDebug();
				d2_SetFormVisibility(d, 1);
			}
		}
		d2_SetForm(d, 1);
		m = *(Map5b4f**) (((char*) d3_ActiveScene) + 0xb0);
		if (m != 0 && frame % 128 == 0) {
			for (i = 0; i < 256; i++) {
				pal[i].r = i;
				pal[i].g = i;
				pal[i].b = i;
			}
			for (y = 0; y < m->n; y++) {
				for (x = 0; x < m->n; x++) {
					c = m->data[m->n * y + x];
					type = m->cells[m->n * y + x].type;
					if (type == 0 || type == 10 || type == 13) {
						v = pal[c].r + 0x20;
						if (v > 0xff) {
							k = 0xff;
						}
						else {
							k = v;
						}
						if (type != 13) {
							d2_Plot(x, y, k, 0, 0);
						}
						else {
							d2_Plot(x, y, k, 0, 0xff);
						}
					}
					else if (type == 11 || type == 12) {
						v = pal[c].r + 0x20;
						if (v > 0xff) {
							k = 0xff;
						}
						else {
							k = v;
						}
						if (type == 12) {
							d2_Plot(x, y, 0, k, 0);
						}
						else {
							d2_Plot(x, y, 0x60, k, 0);
						}
					}
					else {
						d2_Plot(x, y, pal[c].r, pal[c].g, pal[c].b);
					}
				}
			}
		}
		frame++;
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(d);
}

/* ADDRESS: GOLDTL 0x005b5290 */
void d2_ShowSupermap(Map5b52* m, int x0, int y0, int x1, int y1)
{
	int frame;
	int h;
	Rgb5b52 pal[256];
	int x;
	int y;
	int c;
	int type;
	int v;
	int k;

	frame = 0;
	h = d2_LoadForm(0, 0, "misc\\ShowSupermap");
	d2_CenterForm(h, 3);
	tb_TimerPaused = 1;
	ch_UpdateCharactersEnabled = 0;
	while (main_RunFrameLoop((void*) d2_ShowSupermap, 0x277c7) != 0) {
		d2_SetForm(h, 1);
		if (m != 0) {
			if (frame % 8 == 0) {
				for (c = 0; c < 256; c++) {
					pal[c].r = c;
					pal[c].g = c;
					pal[c].b = c;
				}
				for (y = 0; y < m->n; y++) {
					for (x = 0; x < m->n; x++) {
						c = m->data[m->n * y + x];
						type = m->cells[m->n * y + x].type;
						if (type == 0 || type == 10 || type == 13) {
							v = pal[c].r + 0x20;
							if (v > 0xff) {
								k = 0xff;
							}
							else {
								k = v;
							}
							if (type != 13) {
								d2_Plot(x, y, k, 0, 0);
							}
							else {
								d2_Plot(x, y, k, 0, 0xff);
							}
						}
						else if (type == 11 || type == 12) {
							v = pal[c].r + 0x20;
							if (v > 0xff) {
								k = 0xff;
							}
							else {
								k = v;
							}
							if (type == 12) {
								d2_Plot(x, y, 0, k, 0);
							}
							else {
								d2_Plot(x, y, 0x60, k, 0);
							}
						}
						else {
							d2_Plot(x, y, pal[c].r, pal[c].g, pal[c].b);
						}
					}
				}
				d2_Plot(x0, y0, 0xff, 0xff, 0xff);
				d2_Plot(x1, y1, 0xff, 0xff, 0xff);
				frame++;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
	tb_TimerPaused = 0;
	ch_UpdateCharactersEnabled = 1;
}

void d2_BroadcastCutscene0xa2(char* p)
{
	char msg[0x114];
	BUILDING_RECORD* e;
	char* par;
	int i;
	int n;

	e = gm_StartFilteredEntitySearch(1, 5, 0x10);
	if (e == 0) {
		return;
	}
	do {
		if (e->slot_index.s16 != *(short*) gm_CityEntity) {
			break;
		}
		gm_FindNextFilteredEntity();
	} while (1);
	par = (char*) gm_ResolveParentEntity((short*) p);
	memset(msg, 0, sizeof(msg));
	msg[8] = 3;
	msg[0x26] = 0xa2;
	((CM_CUTSCENE_PACKET_03*) msg)->f_14 = -1;
	msg[0x30] = 2;
	((CM_CUTSCENE_PACKET_03*) msg)->f_c =
		((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id;
	((CM_CUTSCENE_PACKET_03*) msg)->f_34 =
		((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[e->slot_index.u16].entity_id;
	((CM_CUTSCENE_PACKET_03*) msg)->f_38 = ((ENTITY_SLOT*) par)->entity_id.s32;
	msg[0x7c] = 9;
	for (i = 0; i < 16; i++) {
		((int*) (msg + 0xc0))[i] = -1;
		((int*) (msg + 0x80))[i] = -1;
	}
	for (i = 0; i < 3; i++) {
		if (p != 0 && i == 0) {
			((int*) (msg + 0x100))[i] = *(int*) (p + 2);
		}
		else {
			((int*) (msg + 0x100))[i] = -1;
		}
	}
	if (p[0x28] == 2) {
		gm_EquipDuelist(msg, 2);
		gm_EquipDuelist(msg, 1);
	}
	else {
		gm_EquipDuelist(msg, p[0x28]);
	}
	((CM_CUTSCENE_PACKET_03*) msg)->f_10c = e->entity_id.s32;
	n = 0;
	for (i = 0; i < HOUSES; i++) {
		if (n >= 4) {
			break;
		}
		if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_index != 0xffff &&
			(*(char**) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].ptr_16c) ==
				((char*) e)) {
			((int*) (msg + 0xc0))[n] =
				((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id;
			n++;
		}
	}
	((CM_CUTSCENE_PACKET_03*) msg)->f_18 = (*(int*) &gm_ClockTimestampNow);
	((CM_CUTSCENE_PACKET_03*) msg)->game_time_hour = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((CM_CUTSCENE_PACKET_03*) msg)->game_time_slice_dword = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((CM_CUTSCENE_PACKET_03*) msg)->game_time_tail_word = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	gm_AddTime(msg + 0x18, 0, 0xf, 0);
	cm_EnqueueStagedPacket(msg);
}
#endif
