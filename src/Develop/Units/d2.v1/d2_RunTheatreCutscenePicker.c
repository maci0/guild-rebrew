#include "Develop/DieGildeAddOn/command/cm_cutscene_header.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_04.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/entity.h"
#include "Develop/DieGildeAddOn/game/game_player.h"

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
int d2_GetWindowListItem(int, int, int);
void d2_SetForm(int, int);
void cm_SendCopyEntityData(void*);
void cm_EnqueueStagedPacket(void*);
void cut_ExecuteCutscene(void*);
void gm_AddTime(void*, int, int, int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(int, int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
int gm_RandomMod(unsigned short);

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
	while (main_RunFrameLoop(((int) d2_RunTheatreCutscenePicker), 0x657c7)) {
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			memset(m, 0, sizeof(m));
			k = d2_CurrentElementId;
			if (k == item[9]) {
				m[8] = 5;
				m[0x26] = 0x20;
				m_record->f_14 = -1;
				m[0x30] = 2;
				m_record->f_c = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x34) = ((EntityStruct*) gm_EntitySlotTable)[5].entity_id;
				*(int*) (m + 0x38) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				m[0x7c] = gm_RandomMod(5);
				i = 0;
				p = ((int) gm_EntitySlotTable + 0x166);
				while (p < ((int) &gm_EntitySlotTable + 0x65566)) {
					if (*(char*) p == 0xd) {
						*(int*) (m + 0x3c) = ((EntityStruct*) gm_EntitySlotTable)[i].entity_id;
						break;
					}
					p += 0x21c;
					i++;
				}
				i = 0;
				p = ((int) gm_EntitySlotTable + 0x166);
				while (p < ((int) &gm_EntitySlotTable + 0x65566)) {
					if (*(char*) p == 0xf) {
						*(int*) (m + 0x40) = ((EntityStruct*) gm_EntitySlotTable)[i].entity_id;
						break;
					}
					p += 0x21c;
					i++;
				}
				i = 0;
				p = ((int) gm_EntitySlotTable + 0x166);
				while (p < ((int) &gm_EntitySlotTable + 0x65566)) {
					if (*(char*) p == 0xe) {
						*(int*) (m + 0x44) = ((EntityStruct*) gm_EntitySlotTable)[i].entity_id;
						break;
					}
					p += 0x21c;
					i++;
				}
				*(pos14_7f4c00*) &m[0x18] = *&gm_GameTime;
				gm_AddTime(m + 0x18, 0, 0x1e, 0);
				cm_EnqueueStagedPacket(m);
			}
			else if (k == item[2]) {
				r = gm_StartFilteredEntitySearch(1, 5, 7);
				m[8] = 6;
				m[0x26] = 0x20;
				m_record->f_14 = r->entity_id.s32;
				m[0x30] = 2;
				m_record->f_c = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x34) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x38) =
					*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 0x658);
				cut_ExecuteCutscene(m);
			}
			else if (k == item[8]) {
				m[8] = 9;
				m[0x26] = 0x20;
				m_record->f_14 = -1;
				m[0x30] = 1;
				m_record->f_c = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x34) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				cut_ExecuteCutscene(m);
			}
			else if (k == item[4]) {
				m[8] = 8;
				m[0x30] = 1;
				m_record->f_c = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x34) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				m[0x26] = 0x20;
				m_record->f_14 = -1;
				cut_ExecuteCutscene(m);
				main_ExitGameLoopFlag = 0;
			}
			else if (k == item[10]) {
				memset(m, 0, sizeof(m));
				m[8] = 7;
				m[0x30] = 2;
				m_record->f_c = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x34) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (m + 0x38) = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(pos14_7f4c00*) &m[0x18] = *&gm_GameTime;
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
				p = ((int) gm_EntitySlotTable + 0x2);
				while (i < 8 && p < ((int) gm_EntitySlotTable + 0x65402)) {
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
					m_record->f_c = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
					*(int*) (m + 0x7c) = r->entity_id.s32;
					*(pos14_7f4c00*) &m[0x18] = *&gm_GameTime;
					gm_AddTime(m + 0x18, 0, 0x1e, 0);
					cm_EnqueueStagedPacket(m);
				}
				main_ExitGameLoopFlag = 0;
			}
			else if (k == item[0]) {
				msg[4] = 0x59;
				((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_CityEntity + 4);
				((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
				*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
				msg[0x36] = 2;
				*(int*) (msg + 0x58) = (gm_RandomMod(3) & 0xffff) * 3;
				*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
				*(int*) (msg + 0x2e) = 0;
				if ((unsigned short) gm_GameTime.b >= 0x17) {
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
				*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
				*(int*) (msg + 0x2e) = 0;
				if ((unsigned short) gm_GameTime.b >= 0x17) {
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
				*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
				msg[0x36] = 2;
				*(int*) (msg + 0x58) = -1;
				*(int*) (msg + 0x9c) = 0x3e8;
				if ((unsigned short) gm_GameTime.b >= 0x17) {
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
				m_record->f_c = ((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				((CM_CUTSCENE_PACKET_04*) m)->actor_entity_id =
					((EntityStruct*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				k = 1;
				p = ((int) gm_EntitySlotTable);
				while (p < ((int) gm_EntitySlotTable + 0x65400)) {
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
				*(pos14_7f4c00*) &m[0x18] = *&gm_GameTime;
				gm_AddTime(m + 0x18, 0, 0x1e, 0);
				cm_EnqueueStagedPacket(m);
				d2_DialogCloseRequested = 2;
			}
		}
	}
	d2_DestroyForm(item[7]);
}
