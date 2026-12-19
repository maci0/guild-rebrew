#include "Develop/DieGildeAddOn/game/ch_character_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
extern char d2_MenuPlayerSetup[];
extern int io_RightButtonReleased, d2_CurrentElementId, d2_PlayerHeadIcon;
extern char str_empty[], d2_PlayerGender;
void ch_SetVisible(void* obj, int value);
void ch_SetToDummy(void* obj, void* dev);
void ch_DestroyCharacter(void* obj);
void* ch_CreateAtPosition(char* name, void* pos);
void ch_CreateAction(void* obj, int mode, int value);
void* evt_LoadGfxScript(char* script);
void evt_CallScriptFunction(void* obj, int argc, ...);
void* d3_FindSceneObject(void* rootObj, int flags, void* ptr, char* name);
void d3_TransformPoint(void* dev, void* pos, void* out);
int d2_CreateElement(int x, int y, int resourceId);
void d2_DestroyElement(int kind);
int gm_FindHeadIconIndex(char* name);
int main_RunFrameLoop(int handler_fn, int flags);

#if defined(REBREW_GOLD)
int d2_CreateElementAt(short, short, int);
void d2_DestroyGuiElement(int);
char* d3_FindSceneObjectGold(char* rootObj, int flags, char* matchPtr, char* matchName);
#define d3_FindSceneObject d3_FindSceneObjectGold
#define d2_CreateElement d2_CreateElementAt
#define d2_DestroyElement d2_DestroyGuiElement
#define evt_CallScriptFunction ((void (*)(void*, int, ...)) 0x429ab0)
#define d2_Controls (*(char**) 0xf8f080)
#define d2_UiScale (*(float*) 0x5fe708)
#define io_RightButtonReleased (*(int*) 0x14673a0)
#define io_LastKeyScancode (*(char*) 0x1468410)
#define d2_CurrentElementId (*(int*) 0x5fe710)
#define d2_DialogButtonAction (*(int*) 0xf8a668)
#define d2_DialogCloseRequested (*(int*) 0x6f22a0)
#define d2_PlayerHeadIcon (*(int*) 0x75e628)
#define d2_PlayerGender (*(char*) 0x75e5a8)
#define str_empty ((char*) 0x631090)
#define MODEL_CONTROL_VALUE(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].value_04c)
#define MODEL_CONTROL_FLAGS(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].flags_1c0)
#define MODEL_SELECTION_NAME ((char*) 0x75e5f5)
#define MODEL_SELECTION_FLAG_OFFSET 0x211
#define MODEL_SELECTION_FLAG_MASK 0xfb
#else
#define MODEL_CONTROL_VALUE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_05c)
#define MODEL_CONTROL_FLAGS(id) (((D2_CONTROL_TL*) d2_Controls)[id].flags_1d0)
#define MODEL_SELECTION_NAME (d2_MenuPlayerSetup + 0x55)
#define MODEL_SELECTION_FLAG_OFFSET 0x215
#define MODEL_SELECTION_FLAG_MASK 0xfe
#endif
int d2_ChooseCharacterModel(void);
#define MODEL_SELECTION_CALLBACK ((int) d2_ChooseCharacterModel)

/* ADDRESS: GOLDTL 0x0053b6b0 */
/* ADDRESS: GOLDDETL 0x00522eb0 */
unsigned int d2_ChooseCharacterModel(int jobCode)
{
	int selected = 0;
	char name[0x30];
	int next_btn;
	int prev_btn;
	int confirm_btn;
	int prev_idx = -1;
	float pos[4];
	void* gfx_script;
	void* character = 0;
	char maenner[17][0x20] = {
		"patrizier_MANN2",
		"wirt_DICKER",
		"arbeiter_MANN",
		"wirt3_MANN",
		"wirt2_DICKER",
		"buerger_MANN",
		"buerger2_MANN",
		"domherr_KUTTE",
		"buerger3_DICKER",
		"patrizier_MANN2",
		"offizier_SOLDAT",
		"DIEB2_KUTTE",
		"raeubermeister_SOLDAT",
		"Nekromant_MEISTER",
		"zigeunermeister_MANN3",
		"schneider3_DICKER",
		""
	};
	char frauen[17][0x20] = {
		"patrizierin_FRAU",
		"handwerkerin3_FRAU",
		"handwerkerin2_FRAU",
		"handwerkerin_FRAU",
		"magd_FRAU",
		"buergerin3_FRAU",
		"Bauerin_FRAU",
		"minerin2_FRAU",
		"buergerin2_FRAU",
		"buergerin2_FRAU",
		"buergerin_FRAU",
		"arbeiterin_FRAU",
		"minerin_FRAU",
		"feldarbeiterin_FRAU",
		"zigeunerin_FRAU",
		"schneiderin3_FRAU",
		""
	};
	void* dummy_spieler;
	int maenner_count;
	int frauen_count;
	int idx;
	char* p;
	int i;
	char c;

	idx = gm_MapEntityStatRange(jobCode);

	dummy_spieler = d3_FindSceneObject(0, 0x100, 0, "dummy_SPIELER");
	if (dummy_spieler != 0) {
		d3_TransformPoint(dummy_spieler, (char*) dummy_spieler + 0x4c, pos);
	}

	next_btn = d2_CreateElement(
		(int) (*(volatile float*) &d2_UiScale * 150.0f + *(volatile float*) &d2_UiScale * 330.0f),
		(int) (*(volatile float*) &d2_UiScale * 370.0f),
		0x1a
	);
	MODEL_CONTROL_VALUE(next_btn) = 1;
	MODEL_CONTROL_FLAGS(next_btn) = 3;

	prev_btn = d2_CreateElement(
		(int) (*(volatile float*) &d2_UiScale * 330.0f),
		(int) (*(volatile float*) &d2_UiScale * 370.0f),
		0x1b
	);
	MODEL_CONTROL_VALUE(prev_btn) = 1;
	MODEL_CONTROL_FLAGS(prev_btn) = 3;

	confirm_btn = d2_CreateElement(
		(int) (*(volatile float*) &d2_UiScale * 70.0f + *(volatile float*) &d2_UiScale * 330.0f),
		(int) (*(volatile float*) &d2_UiScale * 45.0f + *(volatile float*) &d2_UiScale * 370.0f),
		0x51b
	);
	MODEL_CONTROL_VALUE(confirm_btn) = 1;
	MODEL_CONTROL_FLAGS(confirm_btn) = 3;

	maenner_count = 0;
	if (maenner[0][0] != 0) {
		p = &maenner[0][0];
		do {
			p += 0x20;
			maenner_count += 1;
		} while (*p != 0);
	}
	frauen_count = 0;
	if (maenner[0][0] != 0) {
		for (p = &maenner[0][0]; *p != 0; p += 0x20) {
			frauen_count += 1;
		}
	}

	while (main_RunFrameLoop(MODEL_SELECTION_CALLBACK, 0x12d6)) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
			selected = 0;
		}
		if (io_LastKeyScancode == 'N' || (d2_DialogButtonAction != -1 && d2_CurrentElementId == next_btn)) {
			idx += 1;
		}
		else if (io_LastKeyScancode == 'J' || (d2_DialogButtonAction != -1 && d2_CurrentElementId == prev_btn)) {
			idx -= 1;
		}
		else if (io_LastKeyScancode == 0x1c || (d2_DialogButtonAction != -1 && d2_CurrentElementId == confirm_btn)) {
			d2_DialogCloseRequested = 1;
			selected = 1;
		}
		if (character != 0) {
			((CH_CHARACTER_RECORD*) character)->f_8c |= 8;
		}
		if (prev_idx != idx) {
			gfx_script = evt_LoadGfxScript("Effekte/choose_character.esc");
			if (gfx_script != 0) {
				evt_CallScriptFunction(
					gfx_script,
					6,
					(int) pos[0],
					(int) pos[1] + 0x14,
					(int) pos[2],
					0x28,
					0x5a,
					str_empty
				);
			}
			if (character != 0) {
				ch_CreateAction(character, 0x38, 0);
				do {
					if (!main_RunFrameLoop(0, 0x12d6)) {
						break;
					}
				} while (((CH_CHARACTER_RECORD*) character)->f_128.s32 != 0);
				ch_DestroyCharacter(character);
			}
			if (d2_PlayerGender == 0) {
				idx = idx % maenner_count;
				if (idx < 0) {
					idx = maenner_count - 1;
				}
				strcpy(name, maenner[idx]);
			}
			else {
				idx = idx % frauen_count;
				if (idx < 0) {
					idx = frauen_count - 1;
				}
				strcpy(name, frauen[idx]);
			}
			i = 0;
			do {
				c = name[i];
				MODEL_SELECTION_NAME[i] = c;
				i++;
			} while (c != 0);
#if defined(REBREW_GOLD)
			MODEL_SELECTION_NAME[i] = 0;
#endif
			d2_PlayerHeadIcon = gm_FindHeadIconIndex(name) + 0x639;
			character = ch_CreateAtPosition(name, pos);
			ch_SetToDummy(character, dummy_spieler);
			ch_SetVisible(character, 0);
			*(unsigned char*) (((CH_CHARACTER_RECORD*) character)->f_34.s32 + MODEL_SELECTION_FLAG_OFFSET) &=
				MODEL_SELECTION_FLAG_MASK;
			((CH_CHARACTER_RECORD*) character)->f_8c |= 8;
			ch_CreateAction(character, 0x38, 1);
			prev_idx = idx;
		}
	}
	if (character != 0) {
		ch_DestroyCharacter(character);
	}
	d2_DestroyElement(prev_btn);
	d2_DestroyElement(next_btn);
	d2_DestroyElement(confirm_btn);
	return selected;
}
