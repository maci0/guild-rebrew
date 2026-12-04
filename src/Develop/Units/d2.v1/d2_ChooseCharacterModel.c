#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/ch_character_record.h"
extern int io_RightButtonReleased, d2_CurrentElementId, g_7e2468;
extern char str_empty[], g_7e23e8;
void __cdecl ch_SetVisible(void* obj, int value);
void __cdecl ch_SetToDummy(void* obj, void* dev);
void __cdecl ch_DestroyCharacter(void* obj);
void* __cdecl ch_CreateAtPosition(char* name, void* pos);
void __cdecl ch_CreateAction(void* obj, int mode, int value);
void* __cdecl evt_LoadGfxScript(char* script);
void __cdecl evt_CallScriptFunction(void* obj, int argc, ...);
void* __cdecl d3_FindSceneObject(void* dev, int flags, void* ptr, char* name);
void __cdecl d3_TransformPoint(void* dev, void* pos, void* out);
int __cdecl d2_CreateElement(int x, int y, int a3);
void __cdecl d2_DestroyElement(int kind);
int __cdecl gm_FindHeadIconIndex(char* name);
int __cdecl main_RunFrameLoop(int task, int time);

#if defined(REBREW_GOLD)
int __cdecl d2_CreateElementAt(short, short, int);
void __cdecl d2_DestroyGuiElement(int);
char* __cdecl d3_FindSceneObjectGold(char*, int, char*, char*);
#define d3_FindSceneObject d3_FindSceneObjectGold
#define d2_CreateElement d2_CreateElementAt
#define d2_DestroyElement d2_DestroyGuiElement
#define evt_CallScriptFunction ((void (__cdecl*)(void*, int, ...))0x429ab0)
#define d2_Controls (*(char**)0xf8f080)
#define d2_UiScale (*(float*)0x5fe708)
#define io_RightButtonReleased (*(int*)0x14673a0)
#define io_LastKeyScancode (*(char*)0x1468410)
#define d2_CurrentElementId (*(int*)0x5fe710)
#define d2_DialogButtonAction (*(int*)0xf8a668)
#define d2_DialogCloseRequested (*(int*)0x6f22a0)
#define g_7e2468 (*(int*)0x75e628)
#define g_7e23e8 (*(char*)0x75e5a8)
#define str_empty ((char*)0x631090)
#define MODEL_CONTROL_VALUE(id) (((D2_CONTROL_GOLD*)d2_Controls)[id].value_04c)
#define MODEL_CONTROL_FLAGS(id) (((D2_CONTROL_GOLD*)d2_Controls)[id].flags_1c0)
#define MODEL_SELECTION_CALLBACK 0x534ba0
#define MODEL_SELECTION_NAME ((char*)0x75e5f5)
#define MODEL_SELECTION_FLAG_OFFSET 0x211
#define MODEL_SELECTION_FLAG_MASK 0xfb
#else
#define MODEL_CONTROL_VALUE(id) (((D2_CONTROL_TL*)d2_Controls)[id].value_05c)
#define MODEL_CONTROL_FLAGS(id) (((D2_CONTROL_TL*)d2_Controls)[id].flags_1d0)
#if defined(REBREW_GOLDDE)
#define MODEL_SELECTION_CALLBACK 0x522eb0
#define MODEL_SELECTION_NAME ((char*)0x78a7b5)
#else
#define MODEL_SELECTION_CALLBACK 0x53b6b0
#define MODEL_SELECTION_NAME ((char*)0x7e2435)
#endif
#define MODEL_SELECTION_FLAG_OFFSET 0x215
#define MODEL_SELECTION_FLAG_MASK 0xfe
#endif

/* ADDRESS: GOLDTL 0x0053b6b0 */
/* ADDRESS: GOLDDE 0x00522eb0 */
unsigned int __cdecl d2_ChooseCharacterModel(int jobCode)
{
	float pos[4];
	char name[0x20];
	char maenner[17][0x20] = {
		"patrizier_MANN2", "wirt_DICKER", "arbeiter_MANN", "wirt3_MANN",
		"wirt2_DICKER", "buerger_MANN", "buerger2_MANN", "domherr_KUTTE",
		"buerger3_DICKER", "patrizier_MANN2", "offizier_SOLDAT", "DIEB2_KUTTE",
		"raeubermeister_SOLDAT", "Nekromant_MEISTER", "zigeunermeister_MANN3",
		"schneider3_DICKER"
	};
	char frauen[17][0x20] = {
		"patrizierin_FRAU", "handwerkerin3_FRAU", "handwerkerin2_FRAU",
		"handwerkerin_FRAU", "magd_FRAU", "buergerin3_FRAU", "Bauerin_FRAU",
		"minerin2_FRAU", "buergerin2_FRAU", "buergerin2_FRAU",
		"buergerin_FRAU", "arbeiterin_FRAU", "minerin_FRAU",
		"feldarbeiterin_FRAU", "zigeunerin_FRAU", "schneiderin3_FRAU"
	};
	void* view;
	void* obj;
	void* dev;
	int id1;
	int id2;
	int id3;
	int count;
	int count2;
	int idx;
	int prev = -1;
	int selected = 0;
	char* p;

	idx = gm_MapEntityStatRange(jobCode);

	dev = d3_FindSceneObject(0, 0x100, 0, "dummy_SPIELER");
	if (dev != 0) {
		d3_TransformPoint(dev, (char*) dev + 0x4c, pos);
	}

	id1 = d2_CreateElement((int) (d2_UiScale * 150.0f + d2_UiScale * 330.0f),
		(int) (d2_UiScale * 370.0f), 0x1a);
	MODEL_CONTROL_VALUE(id1) = 1;
	MODEL_CONTROL_FLAGS(id1) = 3;

	id2 = d2_CreateElement((int) (d2_UiScale * 330.0f),
		(int) (d2_UiScale * 370.0f), 0x1b);
	MODEL_CONTROL_VALUE(id2) = 1;
	MODEL_CONTROL_FLAGS(id2) = 3;

	id3 = d2_CreateElement((int) (d2_UiScale * 70.0f + d2_UiScale * 330.0f),
		(int) (d2_UiScale * 45.0f + d2_UiScale * 370.0f), 0x51b);
	MODEL_CONTROL_VALUE(id3) = 1;
	MODEL_CONTROL_FLAGS(id3) = 3;

	count = 0;
	if (maenner[0][0] != 0) {
		p = &maenner[0][0];
		do {
			p += 0x20;
			count += 1;
		} while (*p != 0);
	}
	count2 = 0;
	if (maenner[0][0] != 0) {
		p = &maenner[0][0];
		do {
			p += 0x20;
			count2 += 1;
		} while (*p != 0);
	}

	obj = 0;


	while (main_RunFrameLoop(MODEL_SELECTION_CALLBACK, 0x12d6)) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
			selected = 0;
		}
		if (io_LastKeyScancode != 'N'
			&& (d2_DialogButtonAction == -1 || d2_CurrentElementId != id1)) {
			if (io_LastKeyScancode != 'J'
				&& (d2_DialogButtonAction == -1 || d2_CurrentElementId != id2)) {
				if (io_LastKeyScancode == 0x1c
					|| (d2_DialogButtonAction != -1 && d2_CurrentElementId == id3)) {
					d2_DialogCloseRequested = 1;
					selected = 1;
				}
			} else {
				idx -= 1;
			}
		} else {
			idx += 1;
		}
		if (obj != 0) {
			((CH_CHARACTER_RECORD*) obj)->f_8c |= 8;
		}
		if (prev != idx) {
			view = evt_LoadGfxScript("Effekte/choose_character.esc");
			if (view != 0) {
				evt_CallScriptFunction(view, 6,
					(int) pos[0],
					(int) pos[1] + 0x14,
					(int) pos[2],
					0x28, 0x5a, str_empty);
			}
			if (obj != 0) {
				ch_CreateAction(obj, 0x38, 0);
				do {
					if (!main_RunFrameLoop(0, 0x12d6)) {
						break;
					}
				} while (((CH_CHARACTER_RECORD*) obj)->f_128.s32 != 0);
				ch_DestroyCharacter(obj);
			}
			if (g_7e23e8 == 0) {
				idx = idx % count;
				if (idx < 0) {
					idx = count - 1;
				}
				strcpy(name, maenner[idx]);
			} else {
				idx = idx % count2;
				if (idx < 0) {
					idx = count2 - 1;
				}
				strcpy(name, frauen[idx]);
			}
			obj = 0;
			strcpy(MODEL_SELECTION_NAME, name);
			g_7e2468 = gm_FindHeadIconIndex(name) + 0x639;
			obj = ch_CreateAtPosition(name, pos);
			ch_SetToDummy(obj, dev);
			ch_SetVisible(obj, 0);
			*(unsigned char*) (((CH_CHARACTER_RECORD*) obj)->f_34.s32 + MODEL_SELECTION_FLAG_OFFSET) &= MODEL_SELECTION_FLAG_MASK;
			((CH_CHARACTER_RECORD*) obj)->f_8c |= 8;
			ch_CreateAction(obj, 0x38, 1);
			prev = idx;
		}
	}
	if (obj != 0) {
		ch_DestroyCharacter(obj);
	}
	d2_DestroyElement(id2);
	d2_DestroyElement(id1);
	d2_DestroyElement(id3);
	return selected;
}
