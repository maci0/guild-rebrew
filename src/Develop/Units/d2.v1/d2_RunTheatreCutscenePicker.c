#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/client_types.h"








#include "Develop/DieGildeAddOn/game/building_record.h"
extern pos14_7f4c00 gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/entity.h"
extern char* gm_CityEntity;
extern int io_RightButtonReleased;
extern int d2_DialogCloseRequested;
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
extern int g_774954;
extern char gm_EntitySlotTable[];

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_DestroyForm(int);
int __cdecl d2_GetWindowListItem(int, int, int);
void __cdecl d2_SetForm(int, int);
void __cdecl cm_SendCopyEntityData(void*);
void __cdecl cm_EnqueueStagedPacket(void*);
void __cdecl cut_ExecuteCutscene(void*);
void __cdecl gm_AddTime(void*, int, int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(int, int);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
int __cdecl gm_RandomMod(unsigned short);

void __cdecl d2_RunTheatreCutscenePicker(void)
{
	char msg[0xf8];
	char m[0x114];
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
	while (main_RunFrameLoop(0x5b3b60, 0x657c7)) {
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			memset(m, 0, sizeof(m));
			k = d2_CurrentElementId;
			if (k == item[9]) {
				*(char*) (m + 8) = 5;
				*(char*) (m + 0x26) = 0x20;
				*(int*) (m + 0x14) = -1;
				*(char*) (m + 0x30) = 2;
				*(int*) (m + 0xc) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x34) = ((EntityStruct*) gm_EntitySlotTable)[5].entity_id;
				*(int*) (m + 0x38) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(char*) (m + 0x7c) = (char) gm_RandomMod(5);
				i = 0;
				p = 0x7f4e06;
				while (p < 0x85a206) {
					if (*(char*) p == 0xd) {
						*(int*) (m + 0x3c) = ((EntityStruct*) gm_EntitySlotTable)[i].entity_id;
						break;
					}
					p += 0x21c;
					i++;
				}
				i = 0;
				p = 0x7f4e06;
				while (p < 0x85a206) {
					if (*(char*) p == 0xf) {
						*(int*) (m + 0x40) = ((EntityStruct*) gm_EntitySlotTable)[i].entity_id;
						break;
					}
					p += 0x21c;
					i++;
				}
				i = 0;
				p = 0x7f4e06;
				while (p < 0x85a206) {
					if (*(char*) p == 0xe) {
						*(int*) (m + 0x44) = ((EntityStruct*) gm_EntitySlotTable)[i].entity_id;
						break;
					}
					p += 0x21c;
					i++;
				}
				*(pos14_7f4c00*) &m[0x18] = *(pos14_7f4c00*) &gm_GameTime;
				gm_AddTime(m + 0x18, 0, 0x1e, 0);
				cm_EnqueueStagedPacket(m);
			} else if (k == item[2]) {
				r = gm_StartFilteredEntitySearch(1, 5, 7);
				*(char*) (m + 8) = 6;
				*(char*) (m + 0x26) = 0x20;
				*(int*) (m + 0x14) = r->entity_id.s32;
				*(char*) (m + 0x30) = 2;
				*(int*) (m + 0xc) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x34) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x38) = *(int*) ((char*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 0x658);
				cut_ExecuteCutscene(m);
			} else if (k == item[8]) {
				*(char*) (m + 8) = 9;
				*(char*) (m + 0x26) = 0x20;
				*(int*) (m + 0x14) = -1;
				*(char*) (m + 0x30) = 1;
				*(int*) (m + 0xc) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x34) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				cut_ExecuteCutscene(m);
			} else if (k == item[4]) {
				*(char*) (m + 8) = 8;
				*(char*) (m + 0x30) = 1;
				*(int*) (m + 0xc) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x34) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(char*) (m + 0x26) = 0x20;
				*(int*) (m + 0x14) = -1;
				cut_ExecuteCutscene(m);
				g_774954 = 0;
			} else if (k == item[10]) {
				memset(m, 0, sizeof(m));
				*(char*) (m + 8) = 7;
				*(char*) (m + 0x30) = 2;
				*(int*) (m + 0xc) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x34) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x38) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(pos14_7f4c00*) &m[0x18] = *(pos14_7f4c00*) &gm_GameTime;
				*(char*) (m + 0x26) = 0x20;
				*(int*) (m + 0x14) = -1;
				cut_ExecuteCutscene(m);
				g_774954 = 0;
			} else if (k == item[6]) {
				types[0] = 0xb;
				types[1] = 0xd;
				types[2] = 0xc;
				i = 0;
				p = 0x7f4ca2;
				while (i < 8 && p < 0x85a0a2) {
					if (*(char*) p == 6 || *(char*) p == 7 || *(char*) p == 5 || *(char*) p == 4) {
						*(int*) (m + 0x34 + i * 4) = *(int*) (p + 2);
						i++;
					}
					p += 0x21c;
				}
				r = gm_StartFilteredEntitySearch(1, 5, types[gm_RandomMod(3) & 0xffff]);
				if (r != 0) {
					*(char*) (m + 8) = 0xa;
					*(char*) (m + 0x26) = 0x22;
					*(int*) (m + 0x14) = -1;
					*(char*) (m + 0x30) = (char) i;
					*(int*) (m + 0x80) = 0x3e80;
					*(int*) (m + 0xc) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
					*(int*) (m + 0x7c) = r->entity_id.s32;
					*(pos14_7f4c00*) &m[0x18] = *(pos14_7f4c00*) &gm_GameTime;
					gm_AddTime(m + 0x18, 0, 0x1e, 0);
					cm_EnqueueStagedPacket(m);
				}
				g_774954 = 0;
			} else if (k == item[0]) {
				*(char*) (msg + 4) = 0x59;
				*(int*) (msg + 8) = *(int*) (gm_CityEntity + 4);
				*(int*) (msg + 0xc) = -1;
				*(int*) (msg + 0x28) = gm_GameTime.a;
				*(int*) (msg + 0x2c) = gm_GameTimeHour;
				*(int*) (msg + 0x30) = gm_GameTimeSliceDword;
				*(unsigned short*) (msg + 0x34) = gm_GameTimeTailWord;
				*(char*) (msg + 0x36) = 2;
				*(int*) (msg + 0x58) = (gm_RandomMod(3) & 0xffff) * 3;
				*(int*) (msg + 0x30) = gm_GameTimeSliceDword;
				*(int*) (msg + 0x2c) = gm_GameTimeHour;
				*(int*) (msg + 0x2e) = 0;
				*(int*) (msg + 0x28) = gm_GameTime.a;
				*(unsigned short*) (msg + 0x34) = gm_GameTimeTailWord;
				if ((unsigned short) gm_GameTimeHour >= 0x17) {
					gm_AddTime(msg + 0x28, (gm_RandomMod(4) & 0xffff) + 7, (gm_RandomMod(2) & 0xffff) * 30, 0);
				} else {
					gm_AddTime(msg + 0x28, gm_RandomMod(4) & 0xffff, (gm_RandomMod(2) & 0xffff) * 30, 0);
				}
				cm_SendCopyEntityData(msg);
			} else if (k == item[1]) {
				*(char*) (msg + 4) = 0x4e;
				*(int*) (msg + 8) = *(int*) (gm_CityEntity + 4);
				*(int*) (msg + 0xc) = -1;
				*(int*) (msg + 0x28) = gm_GameTime.a;
				*(int*) (msg + 0x2c) = gm_GameTimeHour;
				*(int*) (msg + 0x30) = gm_GameTimeSliceDword;
				*(unsigned short*) (msg + 0x34) = gm_GameTimeTailWord;
				*(char*) (msg + 0x36) = 1;
				*(int*) (msg + 0x58) = -1;
				*(int*) (msg + 0x9c) = 0x7d0;
				*(int*) (msg + 0x2e) = 0;
				if ((unsigned short) gm_GameTimeHour >= 0x17) {
					gm_AddTime(msg + 0x28, (gm_RandomMod(4) & 0xffff) + 7, (gm_RandomMod(2) & 0xffff) * 30, 0);
				} else {
					gm_AddTime(msg + 0x28, gm_RandomMod(4) & 0xffff, (gm_RandomMod(2) & 0xffff) * 30, 0);
				}
				cm_SendCopyEntityData(msg);
			} else if (k == item[3]) {
				*(char*) (msg + 4) = 0x50;
				*(int*) (msg + 8) = *(int*) (gm_CityEntity + 4);
				*(int*) (msg + 0xc) = -1;
				*(int*) (msg + 0x2c) = gm_GameTimeHour;
				*(int*) (msg + 0x30) = gm_GameTimeSliceDword;
				*(char*) (msg + 0x36) = 2;
				*(int*) (msg + 0x58) = -1;
				*(int*) (msg + 0x9c) = 0x3e8;
				*(int*) (msg + 0x28) = gm_GameTime.a;
				*(unsigned short*) (msg + 0x34) = gm_GameTimeTailWord;
				if ((unsigned short) gm_GameTimeHour >= 0x17) {
					gm_AddTime(msg + 0x28, (gm_RandomMod(4) & 0xffff) + 7, (gm_RandomMod(2) & 0xffff) * 30, 0);
				} else {
					gm_AddTime(msg + 0x28, gm_RandomMod(4) & 0xffff, (gm_RandomMod(2) & 0xffff) * 30, 0);
				}
				cm_SendCopyEntityData(msg);
			} else if (k == item[5]) {
				memset(m, 0, sizeof(m));
				*(char*) (m + 8) = 4;
				*(char*) (m + 0x26) = 0x22;
				*(int*) (m + 0x14) = -1;
				*(char*) (m + 0x30) = 2;
				*(int*) (m + 0xc) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x34) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				k = 1;
				p = 0x7f4ca0;
				while (p < 0x85a0a0) {
					if (k >= 2) {
						break;
					}
					if (*(unsigned short*) p != 0xffff && *(char*) (p + 0x166) != 0
					    && gm_LocalPlayerSlot != *(unsigned short*) p) {
						*(int*) (m + 0x34 + k * 4) = *(int*) (p + 4);
						k++;
					}
					p += 0x21c;
				}
				*(char*) (m + 0x7c) = 0;
				*(pos14_7f4c00*) &m[0x18] = *(pos14_7f4c00*) &gm_GameTime;
				gm_AddTime(m + 0x18, 0, 0x1e, 0);
				cm_EnqueueStagedPacket(m);
				d2_DialogCloseRequested = 2;
			}
		}
	}
	d2_DestroyForm(item[7]);
}
