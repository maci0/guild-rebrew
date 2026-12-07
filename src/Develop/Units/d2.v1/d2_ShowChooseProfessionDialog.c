#include <string.h>

/* SIZE 0x2f4 */
struct gadget {
	char pad0[0x5c];
	int visible;
	char pad60[0x6c];
	char label[0x100];
	int font;
	int mode;
	char pad1d4[0x120];
};

#include "Develop/Units/d2.v1/d2_gui.h"
extern char* g_14a5ad8[];
extern int d2_CurrentWindowId;
extern char str_Menu_CHOOSEPROFESSION[];
extern int d2_DialogButtonAction;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char g_7e23e3;
#include "Develop/Units/d2.v1/client_dialog_state.h"

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_CreateRadioGroup(int);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
int main_RunFrameLoop(int (*)(int), int);
void d2_UpdateRadioGroup(int);
unsigned char gm_GetRangeStatId(int, int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
void d2_CenterTopLevelWindows(int);
void d2_FreeWindowSlot(int);
#define d2_CenterDialogWindows d2_CenterTopLevelWindows
#define d2_DestroyForm d2_FreeWindowSlot
#define d2_CreateRadioGroup ((int (*)(int))0x46c480)
#define d2_CurrentWindowId (*(int*)0x6ed938)
#define d2_Controls (*(char**)0xf8f080)
#define d2_DialogButtonAction (*(int*)0xf8a668)
#define d2_DialogCloseRequested (*(int*)0x6f22a0)
#define d2_CurrentElementId (*(int*)0x5fe710)
#define g_14a5ad8 ((char**)0x143a978)
#define str_Menu_CHOOSEPROFESSION ((char*)0x6250b4)
#define g_7e23e3 (*(char*)0x75e5a3)
#define PROFESSION_CONTROL_VALUE(id) (((D2_CONTROL_GOLD*)d2_Controls)[id].value_04c)
#define PROFESSION_CONTROL_FLAGS(id) (((D2_CONTROL_GOLD*)d2_Controls)[id].flags_1c0)
#define PROFESSION_CONTROL_LABEL(id) ((char*)&((D2_CONTROL_GOLD*)d2_Controls)[id] + 0xbc)
#define PROFESSION_CONTROL_COLOR(id) (*(int*)((char*)&((D2_CONTROL_GOLD*)d2_Controls)[id] + 0x1bc))
#else
#define PROFESSION_CONTROL_VALUE(id) (((D2_CONTROL_TL*)d2_Controls)[id].value_05c)
#define PROFESSION_CONTROL_FLAGS(id) (((D2_CONTROL_TL*)d2_Controls)[id].flags_1d0)
#define PROFESSION_CONTROL_LABEL(id) ((char*)&((D2_CONTROL_TL*)d2_Controls)[id] + 0xcc)
#define PROFESSION_CONTROL_COLOR(id) (((D2_CONTROL_TL*)d2_Controls)[id].value_1cc)
#endif

#if defined(REBREW_GOLD)
extern char g_6250b4[];
extern int g_6ed938;
struct control {
    char prefix[0x4c];
    int value;
    char padding[0x6c];
    char label[0x100];
    int color;
    int flags;
    char tail[0x128];
};

extern char *d2_Controls;
extern char *g_143a978[];
extern int g_f8a668;
extern int g_5fe710;
extern unsigned char g_75e5a3;
extern int g_6f22a0;

int fcn_0046c480(int);
void d2_AddToRadioGroup(int, int);
void d2_ClearRadioGroup(int);
#endif

/* ADDRESS: GOLDDE 0x00524540 */
/* ADDRESS: GOLD 0x00536240 */
int d2_ShowChooseProfessionDialog(int flags)
{
#if defined(REBREW_GOLD)
    int list;
    int result;
    int window;
    int entries[22];
    int i;
    int profession;
    int id;
    char *src;
    char *dst;
    char ch;
    int columns = 3;

    result = 0;
    entries[0] = 1;
    entries[1] = 2;
    entries[2] = columns;
    entries[3] = 4;
    entries[4] = 5;
    entries[5] = 6;
    entries[6] = 7;
    entries[7] = 11;
    entries[8] = 13;
    entries[9] = 14;
    entries[10] = 15;
    window = d2_LoadForm(0, 0, g_6250b4);
    d2_CenterTopLevelWindows(window);
    d2_SetForm(window, 0);
    io_AppendText((char *)0x1afa);
    list = fcn_0046c480(0);

    i = 0;
    do {
        profession = entries[i];
        id = d2_AddElementToWindow((i % columns) * 96 + 100,
                                  (i / columns * 5 + 5) * 16,
                                  profession + 0x5a1, g_6ed938);
        entries[i + 11] = id;
        ((struct control*) d2_Controls)[id].value = 1;
        ((struct control*) d2_Controls)[id].flags = columns;
        src = g_143a978[profession];
        dst = ((struct control*) d2_Controls)[id].label;
        do {
            ch = *src++;
            *dst++ = ch;
        } while (ch != 0);
        ((struct control*) d2_Controls)[id].color = 0x56;
        d2_AddToRadioGroup(list, id);
    } while (++i < 11);

    g_f8a668 = -1;
    while (main_RunFrameLoop(d2_ShowChooseProfessionDialog, flags)) {
        d2_UpdateRadioGroup(list);
        if (g_f8a668 != -1) {
            i = 0;
            do {
                if (g_5fe710 == entries[i + 11]) {
                    g_75e5a3 = gm_GetRangeStatId(entries[i], 1);
                    g_6f22a0 = 1;
                    result = 1;
                    break;
                }
            } while (++i < 11);
        }
    }
    d2_ClearRadioGroup(list);
    d2_FreeWindowSlot(window);
    return result;
#else
	int list;
	int result;
	int h;
	int types[11];
	int ids[11];
	int i;
	int t;
	int id;

	result = 0;
	types[0] = 1;
	types[1] = 2;
	types[2] = 3;
	types[3] = 4;
	types[4] = 5;
	types[5] = 6;
	types[6] = 7;
	types[7] = 0xb;
	types[8] = 0xd;
	types[9] = 0xe;
	types[10] = 0xf;
	h = d2_LoadForm(0, 0, str_Menu_CHOOSEPROFESSION);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	io_AppendText((char*) (0x1afa));
	list = d2_CreateRadioGroup(0);
	for (i = 0; i < 11; i++) {
		t = types[i];
		id = d2_AddElementToWindow((i % 3) * 0x60 + 0x64, (i / 3 * 5 + 5) * 0x10, t + 0x5a1, d2_CurrentWindowId);
		ids[i] = id;
		PROFESSION_CONTROL_VALUE(id) = 1;
		PROFESSION_CONTROL_FLAGS(id) = 3;
		strcpy(PROFESSION_CONTROL_LABEL(id), g_14a5ad8[t]);
		PROFESSION_CONTROL_COLOR(id) = 0x56;
		d2_AddToRadioGroup(list, id);
	}
	d2_DialogButtonAction = -1;
	while (main_RunFrameLoop(d2_ShowChooseProfessionDialog, flags) != 0) {
		d2_UpdateRadioGroup(list);
		if (d2_DialogButtonAction != -1) {
			for (i = 0; i < 11; i++) {
				if (d2_CurrentElementId == ids[i]) {
					(*(unsigned char*)&g_7e23e3) = gm_GetRangeStatId(types[i], 1);
					d2_DialogCloseRequested = 1;
					result = 1;
					break;
				}
			}
		}
	}
	d2_ClearRadioGroup(list);
	d2_DestroyForm(h);
	return result;
#endif
}
