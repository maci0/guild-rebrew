#if defined(REBREW_GOLD)
#include <string.h>

typedef struct {
    int year;
    int hour;
    int slice;
    short tail;
    short pad;
} Time;

typedef struct {
    unsigned int field0;
    unsigned char field4;
    unsigned char pad5[3];
    int field8;
    int fieldc;
    unsigned char pad10[0x18];
    int field28;
    int field2c;
    int field30;
    short field34;
    unsigned char field36;
    unsigned char pad37;
    unsigned char pad38[0x20];
    int field58;
    int field5c;
    unsigned char rest[0x98];
} EntityData;

extern int d2_DialogButtonAction;
extern unsigned short gm_LocalPlayerSlot;
extern unsigned char g_slot_table[];
extern char gm_EntityIdField[];
extern int gm_CurrentYear;
extern int gm_GameTimeSliceDword;
extern unsigned short gm_GameTimeHour;
extern short gm_GameTimeTailWord;
extern int d2_DialogCloseRequested;
extern int io_RightButtonReleased;

int d2_LoadForm(short x, short y, char *name);
void d2_SetOverlayAnimation(int unused_arg, int resource_id);
void d2_CenterTopLevelWindows(int k);
int d2_SetForm(int k, int i);
int io_AppendText(char *format_selector, ...);
int d2_CheckActionBlocker(void *obj, int value);
void cm_RequestModifyHealth(int entityId, int delta);
void cm_SendCopyEntityData(char *packet);
void gm_AddTime(Time *clock, int hours_to_add, int minutes_to_add, int seconds_to_add);
void io_FormatTextBuffer(char *output, int format_selector, ...);
void fcn_00521180(char *text, int mode);
int main_RunFrameLoop(int handler_fn, unsigned int flags);
void d2_FreeWindowSlot(int index);
int fcn_005c9f40(unsigned short *param_1);
/* ADDRESS: GOLD 0x005c9f40 */
int d2_ShowIntimidationDialog(unsigned short *param_1)
{
    int form;
    Time time;
    EntityData data;
    char buffer[256];
    int result;

    result = 0;
    form = d2_LoadForm(0, 0, "privillegien\\furcht_einfloessen");
    d2_SetOverlayAnimation(0, 0);
    d2_CenterTopLevelWindows(form);
    d2_SetForm(form, 1);

    io_AppendText((char *)0x1d62, *param_1, *param_1, 2, *param_1);

    d2_DialogButtonAction = -1;
    for (;;) {
        if (d2_DialogButtonAction != -1) {
            if (d2_DialogButtonAction == 0) {
                if (d2_CheckActionBlocker(g_slot_table + (unsigned int)gm_LocalPlayerSlot * 0x21c, 2) != 0) {
                    cm_RequestModifyHealth(*(int *)(gm_EntityIdField + (unsigned int)gm_LocalPlayerSlot * 0x21c), -2);

                    memset(&data, 0, sizeof(data));
                    data.field8 = *(int *)(gm_EntityIdField + (unsigned int)gm_LocalPlayerSlot * 0x21c);
                    data.field28 = gm_CurrentYear;
                    data.field2c = *(int *)&gm_GameTimeHour;
                    data.field30 = gm_GameTimeSliceDword;
                    data.field34 = gm_GameTimeTailWord;
                    data.field4 = 0x4b;
                    data.field36 = 2;
                    data.field5c = *(int *)(param_1 + 2);
                    data.fieldc = *(int *)(gm_EntityIdField + (unsigned int)gm_LocalPlayerSlot * 0x21c);
                    data.field58 = *(int *)(gm_EntityIdField + (unsigned int)gm_LocalPlayerSlot * 0x21c);

                    cm_SendCopyEntityData((char *)&data);

                    time.year = gm_CurrentYear;
                    time.hour = *(int *)&gm_GameTimeHour;
                    time.slice = gm_GameTimeSliceDword;
                    time.tail = gm_GameTimeTailWord;

                    gm_AddTime(&time, 0x18, 0, 0);
                    io_FormatTextBuffer(buffer, 0x1d63, &time, *param_1);
                    fcn_00521180(buffer, 0);

                    d2_DialogCloseRequested = 4;
                    result = 1;
                }
            }
            else if (d2_DialogButtonAction == 1) {
                d2_DialogCloseRequested = 2;
            }
        }

        if (io_RightButtonReleased != 0) {
            d2_DialogCloseRequested = 1;
        }

        if (main_RunFrameLoop((int)fcn_005c9f40, 0x657c7) == 0) {
            break;
        }
    }

    d2_FreeWindowSlot(form);
    return result;
}
#else
/* clang-format off */
#include "Develop/client_types.h"


#include <string.h>
/* clang-format on */

/* SIZE 0xe */

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37[0x21];
	int x58;
	int x5c;
	char pad60[0x98];
} Packet;
/* SIZE 0xf8 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_CheckActionBlocker(char*, int);
int cm_SendCopyEntityData(Packet*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void io_FormatTextBuffer(void*, int, ...);
void d2_ShowModalMessageBox(char*, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x005b7a30 */
int d2_ShowIntimidationDialog(unsigned short* target)
{
	int dlg;
	pos14_7f4c00 nm;
	Packet pkt;
	char buf[0x100];
	int r;

	r = 0;
	dlg = d2_LoadForm(0, 0, "privillegien\\furcht_einfloessen");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1d62), *target, *target, 2, *target);
	d2_DialogButtonAction = -1;
	do {
		if (d2_DialogButtonAction != -1) {
			if (d2_DialogButtonAction == 2) {
				if (d2_CheckActionBlocker(
						((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
						2
					) != 0) {
					cm_RequestModifyHealth(
						*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
						-2
					);
					memset(&pkt, 0, sizeof(pkt));
					pkt.type = 0x4b;
					pkt.x8 = *&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
					pkt.xc = pkt.x8;
					pkt.name = (*&gm_GameTime);
					pkt.x36 = 2;
					pkt.x5c = *(int*) (target + 2);
					pkt.x58 = pkt.x8;
					cm_SendCopyEntityData(&pkt);
					nm = (*&gm_GameTime);
					gm_AddTime(&nm, 0x18, 0, 0);
					io_FormatTextBuffer(buf, 0x1d63, &nm, *target);
					d2_ShowModalMessageBox(buf, 0);
					d2_DialogCloseRequested = 4;
					r = 1;
				}
			}
			else if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 2;
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowIntimidationDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}
#endif
