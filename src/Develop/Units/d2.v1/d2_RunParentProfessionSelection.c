/*
 * Parent-profession chooser of the "ChooseProfession" dialog chain.
 *
 * Entries 4 and 5 of the PARENT_PROFESSION_SLOTS table select the father and mother slot;
 * each of the six 48-byte rows below holds the relation named by the
 * ch_CreateCharacterAtSceneObject profession figures ("dummy_VATER", "dummy_MUTTER", the four
 * grandparent relations).  The candidate figure comes from the dialog at
 * 0x7746a0 and is stored in its +0x23c slot field once picked.
 */
/* clang-format off */
#include <string.h>

#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_dummy_NACHT_UND_NEBEL_MANN[27];
extern char str_dieb_MANN2[11];
extern char str_dummy_NACHT_UND_NEBEL_FRAU[27];
extern char str_dummy_HANDWERKSKUNST_MANN[26];
extern char str_handwerker_MANN[16];
extern char str_dummy_HANDWERKSKUNST_FRAU[26];
extern char str_dummy_KAMPF_MANN[17];
extern char str_dummy_VERHANDELN_MANN[22];
extern char str_buerger3_DICKER[16];
extern char str_dummy_VERHANDELN_FRAU[22];
extern char str_buergerin2_FRAU[16];
extern char str_dummy_RHETORIK_MANN[20];
extern char str_priester_KUTTE[15];
extern char str_dummy_RHETORIK_FRAU[20];
extern char str_Menu_CHOOSECITY_HEADER[23];
extern char str_Sky_Mittel_02[14];
extern char str_BLACK[6];
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */

extern int d2_DialogCloseRequested;
extern int sv_ClickedObjekt;
extern char d2_PlayerProfession;

typedef struct {
	float a;
	float b;
	float c;
} Vec3;

/* SIZE 0x240 */
typedef struct {
	char pad0[0x23c];
	int slot;
} Figure;

typedef void (*VirtFn)(int, int, int, int);

int d3_ClearSceneObjectCache(void);
int d2_ClearStatusTextSlots(void);
int d3_SelectSceneContext(int, int);
Figure* ch_CreateCharacterAtSceneObject(char*, char*, int);
int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
void d3_InitSkyLayer(char*);
int d3_BlendSceneLightingPreset(unsigned int, float, float, int);
void d2_DestroyForm(int);
int main_RunFrameLoop(int, int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d3_FreeObjectAnimation(void*);
void d3_AnimateObjectTransform(char*, Vec3*, Vec3*, int, int);
char* d3_FindSceneObject(char*, int, char*, char*);
int d2_RunChooseTalentDialog(void);
int d2_ShowChooseProfessionDialog(int);
unsigned int d2_ChooseCharacterModel(int);
void d2_SetFormVisibility(int, int);
char* d2_StartScreenFade(int, int, int, int, char*, int, int);
int ch_DestroyCharacter(char*);
void* evt_FindScriptById(int);
int evt_RequestScriptExit(char*);
void gv_Free3Fields(void*);
void d3_DestroySkyLayer(void);

extern int d2_HistoryMessageBoxForm;
#define PARENT_PREVIOUS_FORM (d2_HistoryMessageBoxForm)

#if defined(REBREW_GOLDDETL)
#define PARENT_PROFESSION_SLOTS 0x78a340
#define PARENT_MODEL_NN_FRAU "zigeunerin_FRAU"
#define PARENT_MODEL_HW_FRAU "handwerkerin2_FRAU"
#define PARENT_MODEL_KAMPF_MANN "offizier_SOLDAT"
#define PARENT_MODEL_RH_FRAU "buergerin_FRAU"
#else
#define PARENT_PROFESSION_SLOTS 0x7e1fc0
#define PARENT_MODEL_NN_FRAU "zigeunerin_FRAU"
#define PARENT_MODEL_HW_FRAU "handwerkerin2_FRAU"
#define PARENT_MODEL_KAMPF_MANN "offizier_SOLDAT"
#define PARENT_MODEL_RH_FRAU "buergerin_FRAU"
#endif
/* ADDRESS: GOLDTL 0x0053c560 */
/* ADDRESS: GOLDDETL 0x00523d60 */
/* ADDRESS: GOLDDE 0x005359f0 */
int d2_RunParentProfessionSelection(void)
{
	int ret = 0;
	Figure* rhFrau;
	Figure* rhMann;
	Figure* hwMann;
	Figure* vhFrau;
	Figure* kampfMann;
	Figure* nnFrau;
	Figure* vhMann;
	Figure* hwFrau;
	char* spr = 0;
	Figure* nnMann;
	Vec3 parentB;
	int oldSound;
	Vec3 parentA;
	int mode;
	int i;
	char buf[6][48] = {
		"dummy_GROSSVATER_VAETERLICH",
		"dummy_GROSSMUTTER_VAETERLICH",
		"dummy_GROSSVATER_MUETTERLICH",
		"dummy_GROSSMUTTER_MUETTERLICH",
		"dummy_VATER",
		"dummy_MUTTER"
	};
	int flag = 1;
	int obj;
	Figure* obj2 = 0;
	char* found;
	int base;
	int sub;
	VirtFn fn;

	memset((void*) PARENT_PROFESSION_SLOTS, 0, 0x2c);
	memset((void*) PARENT_PROFESSION_SLOTS, -1, 0x18);
	d3_ClearSceneObjectCache();
	d2_ClearStatusTextSlots();
	d3_SelectSceneContext(1, 0);
	base = d3_ActiveScene;
	if (base != 0) {
		sub = *(int*) (base + 0x3c8);
		if (sub != 0) {
			fn = *(VirtFn*) (sub + 0x210);
			if (fn != 0) {
				fn(base, 4, sub + 0x214, 0);
			}
		}
	}
	oldSound = evt_LastGfxScriptId;
	if (d3_CurrentFloor != 0) {
		base = d3_CurrentFloor;
		*(unsigned char*) (base + 0x8036) = ((*(unsigned char*) (base + 0x8036) & 0xeb) | 8);
	}
	obj2 = (Figure*) (*(int*) (PARENT_PROFESSION_SLOTS + 0x18));
	nnMann = ch_CreateCharacterAtSceneObject(str_dummy_NACHT_UND_NEBEL_MANN, str_dieb_MANN2, (int) obj2);
	nnFrau = ch_CreateCharacterAtSceneObject(str_dummy_NACHT_UND_NEBEL_FRAU, (char*) PARENT_MODEL_NN_FRAU, 8);
	hwMann = ch_CreateCharacterAtSceneObject(str_dummy_HANDWERKSKUNST_MANN, str_handwerker_MANN, 1);
	hwFrau = ch_CreateCharacterAtSceneObject(str_dummy_HANDWERKSKUNST_FRAU, (char*) PARENT_MODEL_HW_FRAU, 7);
	kampfMann = ch_CreateCharacterAtSceneObject(str_dummy_KAMPF_MANN, (char*) PARENT_MODEL_KAMPF_MANN, 4);
	vhMann = ch_CreateCharacterAtSceneObject(str_dummy_VERHANDELN_MANN, str_buerger3_DICKER, 3);
	vhFrau = ch_CreateCharacterAtSceneObject(str_dummy_VERHANDELN_FRAU, str_buergerin2_FRAU, 5);
	rhMann = ch_CreateCharacterAtSceneObject(str_dummy_RHETORIK_MANN, str_priester_KUTTE, 2);
	rhFrau = ch_CreateCharacterAtSceneObject(str_dummy_RHETORIK_FRAU, (char*) PARENT_MODEL_RH_FRAU, 6);
	obj = d2_LoadForm((int) obj2, (int) obj2, str_Menu_CHOOSECITY_HEADER);
	d2_CenterForm(obj, 1);
	i = 4;
	d3_InitSkyLayer(str_Sky_Mittel_02);
	d3_BlendSceneLightingPreset(i, (int) obj2, 1.0f, 1);
	if (PARENT_PREVIOUS_FORM != -1) {
		d2_DestroyForm(PARENT_PREVIOUS_FORM);
		PARENT_PREVIOUS_FORM = -1;
	}
	d2_SuppressOverlay = (int) obj2;
	if (main_RunFrameLoop((int) d2_RunParentProfessionSelection, 0x12d6) != 0) {
		do {
			if (flag != (int) obj2) {
				i = 4;
				for (;;) {
					if (((int*) PARENT_PROFESSION_SLOTS)[i] == -1) {
						break;
					}
					i++;
					if (i >= 6) {
						break;
					}
				}
				if (i < 6) {
					d2_SetForm(obj, (int) obj2);
					io_AppendText(str_dollar_C);
					io_AppendText((char*) (0x1ae6), i + 0x1aea);
					if (i % 2) {
						parentA.a = *(float*) (d3_ActiveCamera + 0xfc);
						parentA.b = *(float*) (d3_ActiveCamera + 0x100);
						parentA.c = *(float*) (d3_ActiveCamera + 0x104);
						parentB.a = *(float*) (d3_ActiveCamera + 0x108);
						parentB.b = *(float*) (d3_ActiveCamera + 0x10c);
						parentB.c = *(float*) (d3_ActiveCamera + 0x110);
					}
					else {
						parentA.a = *(float*) (d3_ActiveCamera + 0xe4);
						parentA.b = *(float*) (d3_ActiveCamera + 0xe8);
						parentA.c = *(float*) (d3_ActiveCamera + 0xec);
						parentB.a = *(float*) (d3_ActiveCamera + 0xf0);
						parentB.b = *(float*) (d3_ActiveCamera + 0xf4);
						parentB.c = *(float*) (d3_ActiveCamera + 0xf8);
					}
					d3_FreeObjectAnimation(d3_ActiveCamera);
					d3_CameraAnimating = (int) obj2;
					d3_ActiveCameraAnimation = (int) obj2;
					d3_AnimateObjectTransform(d3_ActiveCamera, &parentA, &parentB, 0x50, 8);
				}
				flag = 0;
			}
			if (io_RightButtonReleased != (int) obj2) {
				d2_DialogCloseRequested = 1;
			}
			if (sv_ClickedObjekt != (int) obj2) {
				obj2 = (Figure*) *(int*) (sv_ClickedObjekt + 0x204);
				if (obj2 != 0) {
					if (obj2->slot == -1) {
						mode = 0;
						if (obj2 == nnMann || obj2 == nnFrau) {
							mode = 2;
						}
						else if (obj2 == vhMann || obj2 == vhFrau) {
							mode = 0;
						}
						else if (obj2 == kampfMann) {
							mode = 3;
						}
						else if (obj2 == rhMann || obj2 == rhFrau) {
							mode = 4;
						}
						else if (obj2 == hwMann || obj2 == hwFrau) {
							mode = 1;
						}
						if (i % 2) {
							if (obj2 == nnFrau || obj2 == vhFrau || obj2 == rhFrau || obj2 == hwFrau) {
								i = 5;
								goto slot_found;
							}
						}
						else if (
							obj2 == nnMann || obj2 == vhMann || obj2 == rhMann || obj2 == hwMann || obj2 == kampfMann
						) {
							i = 4;
						slot_found:
							((int*) PARENT_PROFESSION_SLOTS)[i] = mode;
							obj2->slot = i;
							found = d3_FindSceneObject(0, 0x100, 0, buf[i]);
							if (found != 0) {
								ch_QueueWalkToDummyRotate((char*) obj2, found);
							}
						}
					}
					flag = 1;
				}
			}
			obj2 = (Figure*) (*(int*) (PARENT_PROFESSION_SLOTS + 0x18));
			if (i >= 6) {
				d2_SetForm(obj, (int) obj2);
				io_AppendText(str_dollar_C);
				d2_SetFormVisibility(obj, (int) obj2);
				d3_FreeObjectAnimation(d3_ActiveCamera);
				d3_CameraAnimating = (int) obj2;
				d3_ActiveCameraAnimation = (int) obj2;
				d3_AnimateObjectTransform(
					d3_ActiveCamera,
					(Vec3*) (d3_ActiveCamera + 0x114),
					(Vec3*) (d3_ActiveCamera + 0x120),
					0x50,
					8
				);
				if (d2_RunChooseTalentDialog()) {
					if (d2_ShowChooseProfessionDialog(0xc6) &&
						d2_ChooseCharacterModel((unsigned char) d2_PlayerProfession)) {
						d2_DialogCloseRequested = 1;
						ret = 1;
					}
					else if (!ret) {
						d2_SetFormVisibility(obj, 1);
					}
				}
				else {
					d2_DialogCloseRequested = 1;
					ret = 0;
					d2_SetFormVisibility(obj, 1);
				}
			}
		} while (main_RunFrameLoop((int) d2_RunParentProfessionSelection, 0x12d6) != 0);
		if (ret == 1) {
			spr = d2_StartScreenFade((int) obj2, (int) obj2, d2_ViewportWidth, d2_ScreenHeight, str_BLACK, 0x5a, 1);
			while ((*(unsigned char*) spr & 4) == 0) {
				main_RunFrameLoop((int) obj2, 0xc6);
			}
		}
	}
	if (nnMann != (Figure*) obj2) {
		ch_DestroyCharacter((char*) nnMann);
	}
	if (nnFrau != (Figure*) obj2) {
		ch_DestroyCharacter((char*) nnFrau);
	}
	if (hwMann != (Figure*) obj2) {
		ch_DestroyCharacter((char*) hwMann);
	}
	if (hwFrau != (Figure*) obj2) {
		ch_DestroyCharacter((char*) hwFrau);
	}
	if (kampfMann != (Figure*) obj2) {
		ch_DestroyCharacter((char*) kampfMann);
	}
	if (vhMann != (Figure*) obj2) {
		ch_DestroyCharacter((char*) vhMann);
	}
	if (vhFrau != (Figure*) obj2) {
		ch_DestroyCharacter((char*) vhFrau);
	}
	if (rhFrau != (Figure*) obj2) {
		ch_DestroyCharacter((char*) rhFrau);
	}
	if (rhMann != (Figure*) obj2) {
		ch_DestroyCharacter((char*) rhMann);
	}
	if (obj != -1) {
		d2_DestroyForm(obj);
	}
	if (oldSound != -1) {
		found = evt_FindScriptById(oldSound);
		if (found != 0) {
			evt_RequestScriptExit(found);
		}
		evt_WaitForScriptExit(oldSound);
	}
	if (*(int*) (d3_ActiveScene + 0xb0) != 0) {
		gv_Free3Fields((void*) *(int*) (d3_ActiveScene + 0xb0));
		*(int*) (d3_ActiveScene + 0xb0) = 0;
	}
	d3_DestroySkyLayer();
	base = d3_ActiveScene;
	if (base != 0) {
		sub = *(int*) (base + 0x3c8);
		if (sub != 0) {
			fn = *(VirtFn*) (sub + 0x294);
			if (fn != 0) {
				fn(base, 5, sub + 0x298, 0);
			}
		}
	}
	d3_FreeObjectAnimation(d3_ActiveCamera);
	d3_CameraAnimating = (int) obj2;
	d3_ActiveCameraAnimation = (int) obj2;
	if (spr != 0) {
		d2_ReleaseOverlaySprite(spr);
	}
	return ret;
}
