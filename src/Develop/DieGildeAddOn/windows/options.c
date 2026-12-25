/* clang-format off */
#define GetPrivateProfileIntA GetPrivateProfileIntA_in_header
#define GetPrivateProfileStringA GetPrivateProfileStringA_in_header
#define WritePrivateProfileStringA WritePrivateProfileStringA_in_header

#if defined(REBREW_GOLD)
#define d2_OpenFileSelector d2_OpenFileSelector_in_header
#endif
#include "Develop/Units/d2.v1/control_kinds.h"
#include "Develop/Units/d3/client_scene_loader.h"

#if !defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/client_game_tables.h"
#endif
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/vfs/vfs.h"
#include <stdio.h>
#include "Develop/DieGildeAddOn/command/command.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdlib.h>
#include "Develop/DieGildeAddOn/game/sound.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/d2.v1/d2_form_window.h"
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gold_gauge_calls.h"
#endif
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include <windows.h>
#undef GetPrivateProfileIntA
#undef GetPrivateProfileStringA
#undef WritePrivateProfileStringA

#if defined(REBREW_GOLD)
#undef d2_OpenFileSelector
#endif
/* clang-format on */

#if !defined(REBREW_GOLD)
#define FileSlot_d2_OpenFileSelector FileSlot
#endif

#if defined(REBREW_GOLD)
#define SELECT_CONTROL (d2_Controls + recs[i].id * 0x2ec)
#define SELECT_SHOWN (*(int*) (SELECT_CONTROL + 0x4c))
#define SELECT_VALUE (*(int*) (SELECT_CONTROL + 0x5c))
#define SELECT_WIDTH (*(short*) (SELECT_CONTROL + 0x14))
#define SELECT_FLAGS (*(int*) (SELECT_CONTROL + 0x1c0))
#define SELECT_WINDOW_WIDTH (*(short*) (d2_CurrentWindow + 8))
#endif

#if !defined(REBREW_GOLD)
#define SELECT_SHOWN (((D2_CONTROL_TL*) d2_Controls)[recs[i].id].value_05c)
#define SELECT_VALUE (((D2_CONTROL_TL*) d2_Controls)[recs[i].id].value_06c)
#define SELECT_WIDTH (((D2_CONTROL_TL*) d2_Controls)[recs[i].id].width)
#define SELECT_FLAGS (((D2_CONTROL_TL*) d2_Controls)[recs[i].id].flags_1d0)
#define SELECT_WINDOW_WIDTH (((Win*) d2_CurrentWindow)->fc)
#endif

#if defined(REBREW_GOLD)
#define CONFIRM_ACCEPT 0
#define CONFIRM_COUNT (*(short*) (d2_CurrentWindow + 0x1c))
#define CONFIRM_IDS (*(int**) (d2_CurrentWindow + 0x18))
#define CONFIRM_KIND (*(int*) ((char*) d2_Controls + id * 0x2ec + 0x18))
#endif

#if !defined(REBREW_GOLD)
#define CONFIRM_ACCEPT 2
#define CONFIRM_COUNT (((IdList*) d2_CurrentWindow)->count)
#define CONFIRM_IDS (((IdList*) d2_CurrentWindow)->ids)
#define CONFIRM_KIND (((D2_CONTROL_TL*) d2_Controls)[id].kind)
#endif

#if defined(REBREW_GOLD)
#define LOAD_MENU_HOVER_PARENT ((char*) ((GuiEnt*) d2_Controls)[((GuiWin*) d2_Windows)[d2_HoveredWindow].id].parent)
#define LOAD_MENU_WINDOW(slot) ((char*) &((GuiWin*) d2_Windows)[slot])
#endif

#if !defined(REBREW_GOLD)
/* Gold native hover test: window stride 0x3c4/id +0x26c, control stride 0x2ec/parent +0x30. */
#define LOAD_MENU_HOVER_PARENT                                                                                         \
	(*(char**) (&((D2_CONTROL_TL*) d2_Controls)[((D2_WIN*) d2_Windows)[d2_HoveredWindow].slot].parent))
#define LOAD_MENU_WINDOW(slot) ((char*) &((D2_WIN*) d2_Windows)[slot])
#endif

#if defined(REBREW_GOLD)
/* Gold hover/window accesses and state views verified at 0x005d4400. */
#define NETWORK_MENU_HOVER_PARENT ((char*) d2_Controls[((GuiWin*) d2_Windows)[d2_HoveredWindow].id].parent)
#define NETWORK_MENU_WINDOW(slot) ((char*) &((GuiWin*) d2_Windows)[slot])
#endif

#if !defined(REBREW_GOLD)
/* Gold hover/window accesses and state views verified at 0x005d4400. */
#define NETWORK_MENU_HOVER_PARENT                                                                                      \
	(*(char**) (&((D2_CONTROL_TL*) d2_Controls)[((D2_WIN*) d2_Windows)[d2_HoveredWindow].slot].parent))
#define NETWORK_MENU_WINDOW(slot) ((char*) &((D2_WIN*) d2_Windows)[slot])
#endif

#if defined(REBREW_GOLD)
/* Gold native bitmap-index/argument/state operands at 0x005d4610. */
#define SLOT_INPUT_BILD_INDEX(h) (d2_Controls[h].bild_offset)
#define SLOT_INPUT_ARG1 ((char*) ((char*) d2_InputFields + 0x10))
#define SLOT_INPUT_ARG2 ((char*) ((int) &d2_InputFields + 0x15c))
#endif

#if !defined(REBREW_GOLD)
/* Gold native bitmap-index/argument/state operands at 0x005d4610. */
#define SLOT_INPUT_BILD_INDEX(h) (*(int*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[h].value_088))
#define SLOT_INPUT_ARG1 d2_SlotInputArg1
#define SLOT_INPUT_ARG2 d2_SlotInputArg2
#endif

#if defined(REBREW_GOLD)
#define SAVE_MENU_COPY_PREVIEW(src) (g_766320 = *(src))
#define SAVE_MENU_WINDOW_STATE(id) (*(int*) (((int) d2_Windows + 0x250) + (id) * 0x3c4))
#define SAVE_MENU_HOVER_PARENT (d2_Controls[((GuiWin*) d2_Windows)[d2_HoveredWindow].id].parent)
#define SAVE_MENU_WINDOW(id) (&((GuiWin*) d2_Windows)[id])
#define SAVE_MENU_CONTROL_X(id) (d2_Controls[id].x)
#define SAVE_MENU_CONTROL_Y(id) (d2_Controls[id].y)
#endif

#if !defined(REBREW_GOLD)
/* Gold native window/control/state operands verified at 0x005d4720. */
#define SAVE_MENU_COPY_PREVIEW(src) ((*(Blob*) ls_SavePreviewPixels) = *(src))
#define SAVE_MENU_WINDOW_STATE(id) (*(int*) &((D2_WIN*) d2_Windows)[id].pad3c[0x224])
#define SAVE_MENU_HOVER_PARENT (((Ctl*) d2_Controls)[((D2_WIN*) d2_Windows)[d2_HoveredWindow].slot].f40)
#define SAVE_MENU_WINDOW(id) (&((D2_WIN*) d2_Windows)[id])
#define SAVE_MENU_CONTROL_X(id) (((Ctl*) d2_Controls)[id].f10)
#define SAVE_MENU_CONTROL_Y(id) (((Ctl*) d2_Controls)[id].f14)
#endif

#if defined(REBREW_GOLD)
/* Gold native window/control/string operands verified at 0x005d4a70. */
#define NETWORK_SAVE_WINDOW_STATE(id) (*(int*) ((char*) d2_Windows + 0x250 + (id) * 0x3c4))
#define NETWORK_SAVE_HOVER_PARENT (d2_Controls[((GuiWin*) d2_Windows)[d2_HoveredWindow].id].parent)
#define NETWORK_SAVE_WINDOW(id) (&((GuiWin*) d2_Windows)[id])
#define NETWORK_SAVE_CONTROL_X(id) (d2_Controls[id].x)
#define NETWORK_SAVE_CONTROL_Y(id) (d2_Controls[id].y)
#endif

#if !defined(REBREW_GOLD)
/* Gold native window/control/string operands verified at 0x005d4a70. */
#define NETWORK_SAVE_WINDOW_STATE(id) (*(int*) &((D2_WIN*) d2_Windows)[id].pad3c[0x224])
#define NETWORK_SAVE_HOVER_PARENT                                                                                      \
	((D2_WIN*) ((D2_CONTROL_TL*) d2_Controls)[((D2_WIN*) d2_Windows)[d2_HoveredWindow].slot].parent)
#define NETWORK_SAVE_WINDOW(id) (&((D2_WIN*) d2_Windows)[id])
#define NETWORK_SAVE_CONTROL_X(id) (((D2_CONTROL_TL*) d2_Controls)[id].x)
#define NETWORK_SAVE_CONTROL_Y(id) (((D2_CONTROL_TL*) d2_Controls)[id].y)
#endif
#define RED(c) ((unsigned char) (c))
#define GREEN(c) ((unsigned char) (((unsigned short) (c)) >> 8))
#define BLUE(c) ((unsigned char) ((c) >> 16))
#define ALPHA(c) ((unsigned char) ((c) >> 24))

#if !defined(REBREW_GOLD)
#define GFX_ADV_OFFSET_CHANNELS io_OptGfxOffsetChannels
#define GFX_ADV_SCALE_CHANNELS io_OptGfxScaleChannels
#define GFX_ADV_GAMMA_CHANNELS io_OptGfxGammaChannels
#define GFX_ADV_OFFSET_MASTER io_OptGfxOffsetMaster
#define GFX_ADV_SCALE_MASTER io_OptGfxScaleMaster
#define GFX_ADV_GAMMA_MASTER io_OptGfxGammaMaster
#endif
#define GFX_OPTIONS_FRAME_FLAGS (((int) &main_LoopFlags))
#define GFX_OPTIONS_WINDOW_ID (((int) &d2_CurrentWindowId))
#define GFX_OPTIONS_SCENE_DETAIL_SETTING (((int) d3_GfxDetails))
#define GFX_OPTIONS_TEXTURE_DETAIL_SETTING (((int) d3_GfxDetails + 0x1))
#define GFX_OPTIONS_LOD_SETTING (((int) d3_GfxDetails + 0x2))
#define GFX_OPTIONS_SHADOW_QUALITY_SETTING (((int) d3_GfxDetails + 0x3))
#define GFX_OPTIONS_FLOOR_MIPMAP_SETTING (((int) &d3_OptFloorMipmapping))
#define GFX_OPTIONS_CAMERA_LIMITS_SETTING (((int) &d3_OptCameraLimits))
#define GFX_OPTIONS_TERRAIN_DETAIL_SETTING (((int) &d3_TerrainDetailSetting))
#define GFX_OPTIONS_FOG_SETTING (((int) &d3_FogDensitySetting))
#define GFX_OPTIONS_RESOLUTION_LOCK (((int) &gm_InWorldHud))
#define GFX_OPTIONS_ACCEPT_TEXT (((int) txt_TextEntries + 0x7288))
#define GFX_OPTIONS_CANCEL_TEXT (((int) txt_TextEntries + 0x728c))

#if defined(REBREW_GOLD)
#define GFX_OPTIONS_ADVANCED_TEXT (0x0)
#endif

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
#define GFX_OPTIONS_CLOSE_INPUT (((int) &io_RightButtonReleased))
#endif
#define GFX_OPTIONS_CLOSE_KEY (((int) &io_LastKeyScancode))
#define GFX_OPTIONS_CLOSE_STATE (((int) &d2_DialogCloseRequested))
#define GFX_OPTIONS_SELECTED_ACTION (((int) &d2_CurrentElementId))
#define GFX_OPTIONS_RESET_STATE (((int) &main_QuitAppFlag))
#define GFX_OPTIONS_RELOAD_STATE (((int) &main_ExitGameLoopFlag))
#define GFX_OPTIONS_APPLY_STATE (((int) &main_PendingGfxApply))
#define GFX_OPTIONS_COMMON_STEP0 (((int) txt_TextEntries + 0x71c0))
#define GFX_OPTIONS_COMMON_STEP1 (((int) txt_TextEntries + 0x71c4))
#define GFX_OPTIONS_COMMON_STEP2 (((int) txt_TextEntries + 0x71c8))
#define GFX_OPTIONS_RESOLUTION_STEP0 (((int) txt_TextEntries + 0x71cc))
#define GFX_OPTIONS_RESOLUTION_STEP1 (((int) txt_TextEntries + 0x71d0))
#define GFX_OPTIONS_RESOLUTION_STEP2 (((int) txt_TextEntries + 0x71d4))
#define GFX_OPTIONS_TOGGLE_STEP0 (((int) txt_TextEntries + 0x71ec))
#define GFX_OPTIONS_TOGGLE_STEP1 (((int) txt_TextEntries + 0x71f0))
#define GFX_OPTIONS_RESOLUTION_LABEL (((int) txt_TextEntries + 0x719c))
#define GFX_OPTIONS_SCENE_DETAIL_LABEL (((int) txt_TextEntries + 0x71a0))
#define GFX_OPTIONS_TEXTURE_DETAIL_LABEL (((int) txt_TextEntries + 0x71a4))
#define GFX_OPTIONS_TERRAIN_DETAIL_LABEL (((int) txt_TextEntries + 0x71a8))
#define GFX_OPTIONS_FLOOR_MIPMAP_LABEL (((int) txt_TextEntries + 0x71ac))
#define GFX_OPTIONS_LOD_LABEL (((int) txt_TextEntries + 0x71b0))
#define GFX_OPTIONS_SHADOW_QUALITY_LABEL (((int) txt_TextEntries + 0x71b4))
#define GFX_OPTIONS_FOG_LABEL (((int) txt_TextEntries + 0x71b8))
#define GFX_OPTIONS_CAMERA_LIMITS_LABEL (((int) txt_TextEntries + 0x71bc))

#if defined(REBREW_GOLD)
#define GFX_OPTIONS_BUTTON_COUNT 2
#define GFX_OPTIONS_HAS_ADVANCED 0
#define GFX_OPTIONS_HIDE_CONTROL3 0
#define GFX_OPTIONS_RESOLUTION_LIMIT (dd_HasMode1152x864 ? 2 : (dd_HasMode1024x768 ? 1 : 0))
#endif

#if !defined(REBREW_GOLD)
#define GFX_OPTIONS_ADVANCED_TEXT (((int) "Gamma"))
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define GFX_OPTIONS_CLOSE_INPUT (((int) &io_ActiveCursorX + 0x20))
#endif

#if !defined(REBREW_GOLD)
#define GFX_OPTIONS_BUTTON_COUNT 3
#define GFX_OPTIONS_HAS_ADVANCED 1
#define GFX_OPTIONS_HIDE_CONTROL3 1
#define GFX_OPTIONS_RESOLUTION_LIMIT 2
#endif
#define GAME_OPTIONS_GROUNDPLAN_DIRTY ((int) &d2_GroundplanDirtyFlag)
#define GAME_OPTIONS_TEXT_TABLE ((int) txt_TextEntries + 0x71d8)

#if defined(REBREW_GOLDDE) || defined(REBREW_GOLDDETL)
#define TOWN_VIEW_MODAL_COUNT 3
#endif

#if !defined(REBREW_GOLDDE) && !defined(REBREW_GOLDDETL)
#define TOWN_VIEW_MODAL_COUNT 6
#endif

#if !defined(REBREW_GOLD)
#define ADDR_7EA3C0 ((int) ls_SavePreviewPixels)
#define ADDR_7766A1 ((int) msx_AudioVolumeSettings + 0x1)
#endif

typedef struct screen_size {
	int width;
	int height;
} ScreenSize;

/* SIZE 0x18 */
typedef struct {
	char* name;
	int pad[5];
} DirEntry;

typedef struct {
	char pad[0x100];
	int count;
	DirEntry* items;
} DirList;

/* SIZE 0x210 */
typedef struct {
	char pad[9];
	char name[0x100];
	char path[0x107];
} FileSlot;

typedef struct VFS_DIR VFS_DIR;

#if defined(REBREW_GOLD)
typedef short D2_TEXT_COORD;

typedef struct {
	int id;
	char pad4[5];
	char name[0x207];
} FileSlot_d2_OpenFileSelector;

#endif

#if !defined(REBREW_GOLD)
/* SIZE 0x210 */
typedef struct {
	int id;
	char pad4[5];
	char name[0x207];
} Rec;

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x18];
	int f18;
	char pad1c[0x40];
	int f5c;
	char pad60[0xc];
	int f6c;
	char pad70[0x160];
	int f1d0;
	char pad1d4[0x120];
} Slot;

/* SIZE 0x10 */
typedef struct {
	char pad0[0xc];
	int fc;
} Win;

#endif
typedef struct IdList {
	char pad0[0x28];
	int* ids;
	int count;
} IdList;

typedef struct Obj2f4 {
	char pad0[0x20];
	int kind;
	char pad24[0x2f4 - 0x24];
} Obj2f4;

#if defined(REBREW_GOLD)
typedef struct {
	short state;
	char pad0[0x266];
	short font;
	char pad1[0x15a];
} SaveListWindowSlot;

#endif
typedef struct {
	char pad0[4];
	int txt_id;
	int win_id;
	char used;
	char pad1[0x0c];
	char label[0x80];
	char title[0x187];
} SaveSlotItem;

typedef struct {
	char pad0[0x109];
	char filename[0x107];
} SaveFileRec;

#if !defined(REBREW_GOLD)
typedef struct {
	unsigned char pad0[0x14];
	int state;
	unsigned char pad1[0x268];
	int font;
	unsigned char pad2[0x148];
} SaveListWindowSlot;

#endif
/* SIZE 0x220 */
typedef struct {
	int f0;
	int id;
	int slot;
	unsigned char used;
	char padd[0xc];
	char name[0x207];
} SaveItem;

#if defined(REBREW_GOLD)
/* Gold's window (0x3c4) and control (0x2ec) records, as the Gold native indexes them */
typedef struct {
	char pad0[0x26c];
	int id;
	char pad1[0x154];
} D2_LOADMENU_WIN_GOLD;

typedef struct {
	char pad0[0x30];
	void* parent;
	char pad1[0x2b8];
} D2_LOADMENU_CTL_GOLD;

#endif
/* SIZE 0x210 */
typedef struct {
	char pad0[9];
	char name[0x80];
	char text[0x187];
} Rec_d2_RunSaveGameDialog;

/* SIZE 0x220 */
typedef struct {
	char id;
	char pad1[3];
	int h;
	int f8;
	int padc;
	Rec_d2_RunSaveGameDialog rec;
} Slot_d2_RunSaveGameDialog;

#if !defined(REBREW_GOLD)
/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x10];
	int f10;
	int f14;
	char pad18[0x28];
	D2_WIN* f40;
	char pad44[0x2b0];
} Ctl;

#endif
/* SIZE 0x9600 */
typedef struct {
	int v[0x2580];
} Blob;

typedef struct VFS_FILE VFS_FILE;

/* SIZE 0x210 */
typedef struct {
	char pad0[9];
	char name[0x80];
	char text[0x187];
} Rec_d2_ShowNetworkLoadGame;

/* SIZE 0x220 */
typedef struct {
	char id;
	char pad1[3];
	int h;
	int window_id;
	int padc;
	Rec_d2_ShowNetworkLoadGame rec;
} Slot_d2_ShowNetworkLoadGame;

/* SIZE 0x7c */
typedef struct {
	int f0;
	char name[0x78];
} Msg;

#if defined(REBREW_GOLD)
typedef unsigned char Byte;

typedef struct {
	unsigned int height;
	unsigned int angle;
} CameraPair;

typedef struct {
	char pad[0x211];
	Byte flags;
} Visual;

typedef struct {
	char pad1[0x34];
	Visual* visual;
	char pad2[0x50];
	char* universe;
} Object;

#endif

#if !defined(REBREW_GOLD)
typedef struct Flags215 {
	char pad0[0x215];
	unsigned char lit : 1;
	unsigned char mirror : 1;
} Flags215;

/* SIZE 0x216 */
typedef struct Node {
	char pad0[0x34];
	Flags215* flags;
	char pad38[0x88 - 0x38];
	void* owner;
} Node;

#endif
enum {
	SOUND_TEXT_FIRST_FREQUENCY_STEP = 0x1c87,
	SOUND_TEXT_MASTER_VOLUME = 0x1c91,
	SOUND_TEXT_MUSIC_VOLUME,
	SOUND_TEXT_EFFECT_VOLUME,
	SOUND_TEXT_VOICE_VOLUME,
	SOUND_TEXT_MUSIC_FREQUENCY,
	SOUND_TEXT_OK = 0x1ca2,
	SOUND_TEXT_CANCEL
};

#if defined(REBREW_GOLD)
typedef struct {
	char pad0[0x10];
	int pitch;
	char pad1[8];
	unsigned short* bits;
} LockedSurface;

/* DDSURFACEDESC2. SIZE 0x7c */
typedef struct {
	unsigned int size;
	unsigned int flags;
	unsigned int height;
	unsigned int width;
	unsigned int pitch;
	unsigned int pad0[4];
	unsigned short* surface;
	unsigned int pad1[11];
	unsigned int bit_count;
	unsigned int red_mask;
	unsigned int green_mask;
	unsigned int blue_mask;
	unsigned int pad2[6];
} SurfaceDesc;

#endif

#if !defined(REBREW_GOLD)
/* SIZE 0x5c */
typedef struct {
	int pad0;
	int w;
	int h;
	int pad1[7];
	int fmt;
	int pad2[12];
} TexDesc;

/* SIZE 0x10 */
typedef struct {
	int left;
	int top;
	int right;
	int bottom;
} Rect;

typedef struct {
	char pad0[0x10];
	int pitch;
	char pad1[8];
	unsigned short* bits;
	char pad2[4];
	void* surf;
} Tex;

#endif
typedef struct {
	int type;
	char name[0x78];
} SaveReq;

/* SIZE 0x8 */
typedef struct {
	int id;
	int pad;
} Peer;

/* SIZE 0x7c */
typedef struct {
	int sender_entity_id;
	unsigned int save_header_crc;
	char pad[0x74];
} Hello;

struct VFS_DIR* vfs_FindPathNode(char* path, struct VFS_DIR* root);
extern char* d2_CurrentWindow;

#if defined(REBREW_GOLD)
extern int g_14673a0;
void d2_SetOverlayAnimation(int unused_arg, int resource_id);
void d2_SetLabelText(int index, char* text);
void d2_SetElementFont(int id, int value);
#endif

#if !defined(REBREW_GOLD)
void d2_SetOverlayAnimation(int, int);
void d2_SetLabelText(int, char*);
void d2_SetElementFont(int, int);
#endif
/* SIZE 0x2f4 */
extern char d2_ConfirmTextMsgBoxLock;
int d2_CreateRadioGroup(int n, ...);
void d2_UpdateRadioGroup(int);

#if defined(REBREW_GOLD)
extern char str_misc_Messagebox_VERY_BIG[];
extern char str_misc_Messagebox_BIG[];
extern char str_misc_Messagebox_Autosize[];
extern int g_6333fc;
extern char* g_6ed980;
extern int g_6ed938;
extern short g_766320[];
extern char* g_f8f080;
extern SaveListWindowSlot g_f8f134[];
int d2_CreateChildWindow(short, short, short, short, unsigned int, int);
int d2_AddWindowRawElement(int, int, int, int, void*, int);
int d2_AddElementToWindow(short, short, int, int);
#endif

#if !defined(REBREW_GOLD)
extern SaveListWindowSlot d2_WindowMetricsView[];
int d2_CreateChildWindow(int, int, int, int, int, int);
int d2_AddWindowBitmapElement(int, int, int, int, void*, int);
int d2_AddElementToWindow(int, int, int, int);
#endif
extern Win_1015f40 d2_Windows[0x60];
void d2_CenterForm(int, int);

#if defined(REBREW_GOLD)
/* ls_NetworkSavePath at GOLD 0x0075e360, declared as an array so strcpy compiles to Gold's indexed copy loop */
extern char g_75e360[];
#endif
extern char io_LastKeyScancode;
extern int tp_d2_SelectedControl;
extern char d2_SlotInputArg1[];
extern char d2_SlotInputArg2[];
extern char d2_InputFields[];
extern char ls_SaveSlotIndex;
VFS_FILE* vfs_LookupPath(char*, VFS_DIR*, VFS_DIR**);
int d2_OpenMessageBox(char*, int);
void d2_ShowStatusBanner(char*);
int cm_RequestSysMessage(int, Msg*);
__declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);
extern unsigned char d3_GfxDetails;
extern unsigned char io_OptGfxPreset;
extern unsigned char msx_AudioVolumeSettings[4];
extern char io_OptCityName[64];
extern int d2_HistorySpeedMode;
extern int d2_HistorySelectedMission;
extern int cm_StartingBonusChoices[7];
__declspec(dllimport) unsigned int __stdcall GetPrivateProfileIntA(const char*, const char*, int, const char*);
__declspec(dllimport) unsigned int __stdcall GetPrivateProfileStringA(
	const char*,
	const char*,
	const char*,
	char*,
	unsigned int,
	const char*
);

#if defined(REBREW_GOLD)
extern Byte g_6f35c5;
extern Byte g_6f35c6;
extern Byte g_6f35c7;
extern Byte g_63373c;
extern unsigned char g_fd7c4c[];
#endif
extern char d3_Universes[];

#if defined(REBREW_GOLD)
extern char d3_CameraPosPresets[];
extern char d3_CameraDirPresets[];
extern char d3_TraverseSceneObjects(char*, char*, unsigned int, void (*)(void));
extern void d3_InvalidateSceneRenderCache(Byte);
extern void d3_UpdateSceneDetailLevel(int, int);
extern void d3_SelectSceneContext(int, int);
extern void d3_SetTextureQuality(Byte, int, Byte, Byte, int);
#endif

#if !defined(REBREW_GOLD)
extern int rd_SupermapSceneSource;
void d3_UpdateSceneDetailLevel(int, int);
void d3_SelectSceneContext(int, int);
#endif
void msx_SetAmbientVolume(int);
void d2_CreateButtonRow(int, int, int*, int, ...);

#if !defined(REBREW_GOLD)
void d2_SetValueGaugeLabel(int, char*);
#endif
extern unsigned char dd_HasMode1024x768;
extern unsigned char dd_HasMode1152x864;
void d2_SetFormVisibility(int, int);
int sb_PlayVoice(char*, char*, int, int, int, int, int);
extern int d2_GroundplanDirtyFlag;
void* d2_StartScreenFade();

#if defined(REBREW_GOLD)
/* Channel masks of the current display mode. */
extern unsigned int dd_RedMask;
extern unsigned int dd_GreenMask;
extern unsigned int dd_BlueMask;
int d2_LockSurface(LockedSurface*);
#endif

#if !defined(REBREW_GOLD)
Tex* d2_CreateSurface(TexDesc*, int);
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
long __stdcall D3DXLoadSurfaceFromSurface(void*, void*, Rect*, void*, void*, Rect*, int, unsigned int);
void d2_LockSurface(Tex*);
void d2_ReleaseSurface(Tex*);
#endif
extern char str_empty[];
void cm_StepCommandQueue(void);
extern unsigned char gm_PlayerCount;
extern Peer ls_NetSavePeerChecksums[8];
void cm_SaveGameAndWait(int, char*);
extern void main_RunGameLoop(int skipBuildingInit);
void main_ExitToFrameHandler(int);
int cm_SendQuitGameCommand(void);

#if !defined(REBREW_GOLD)
void d2_PopulateSaveSlotList(int a, int b, SaveSlotItem* items, SaveFileRec* records, char* path, int mode);
void d2_RunPauseOptionsMenu(void);
#endif

/* The display modes that main_ResolutionIndex selects. */
ScreenSize main_ScreenSizes[3] = {{800, 600}, {1024, 768}, {1152, 864}};
int main_ScreenWidth = 800;
int main_ScreenHeight = 600;
unsigned char main_ResolutionIndex = 0;
char d2_ConfirmTextMsgBoxLock = 0;
unsigned char io_OptGfxPreset;
unsigned char d3_GfxDetails;
unsigned char d3_OptTextureScale;
unsigned char d3_OptLodHandling;
unsigned char d3_OptShadowDetail;
unsigned char d3_OptFloorMipmapping;
unsigned char d3_OptCameraLimits;
char d3_TerrainDetailSetting;
unsigned char d3_OptCharacterDetail;
int d3_FogDensitySetting;
float io_OptGfxOffsetChannels[3];
float io_OptGfxOffsetMaster;
float io_OptGfxScaleChannels[3];
float io_OptGfxScaleMaster;
float io_OptGfxGammaChannels[3];
float io_OptGfxGammaMaster;
unsigned char msx_AudioVolumeSettings[4];
unsigned char msx_AudioExtraSettings[4];
int io_OptGameSpeed;
unsigned char io_OptCameraSpeed;
unsigned int io_OptMouseSpeed;
unsigned int io_OptScrollSpeed;
unsigned char io_OptInvertMouse;
char io_OptNightWatchman[1];
unsigned char io_OptShowCursorTxt;
unsigned char io_OptShowGebInfo;
char io_OptCityName[64];
int d2_HistorySpeedMode;
int d2_HistoryMenuSelection;
int d2_HistorySelectedMission;
unsigned char io_OptPanelMode;
unsigned char io_OptHelpEvents;
unsigned char io_OptDifficultyLevel;
unsigned char io_OptHints;
unsigned char io_OptPanelHelp;

/* ADDRESS: GOLDDETL 0x005c0fd0 */
/* ADDRESS: GOLDDE 0x005d33b0 */
int vfs_ListFilesByExtension(char* dir, char* ext, FileSlot* output_slot)
{
	int match_count;
	int entry_index;
	char extension_buffer[0x20];
	DirList* list;
	DirEntry* entry;
	char* extension_dot;

	list = (DirList*) vfs_FindPathNode(dir, vfs_RootDir);
	if (list == 0) {
		return 0;
	}
	match_count = 0;
	for (entry_index = 0; entry_index < list->count; entry_index++) {
		entry = &list->items[entry_index];
		extension_dot = strrchr(entry->name, '.');
		if (extension_dot != 0) {
			strncpy(extension_buffer, extension_dot, 0x20);
		}
		if (strcmpi(extension_buffer, ext) == 0) {
			strcpy(output_slot->name, entry->name);
			sprintf(output_slot->path, "%s/%s", dir, entry->name);
			extension_dot = strrchr(output_slot->name, '.');
			if (extension_dot != 0) {
				*extension_dot = 0;
			}
			match_count++;
			output_slot++;
		}
	}
	return match_count;
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_Controls (*(char**) &d2_Controls)
#endif
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(short, short, char*)) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define vfs_ListFilesByExtension ((int (*)(char*, char*, FileSlot_d2_OpenFileSelector*)) vfs_ListFilesByExtension)
#endif
#if defined(REBREW_GOLD)
#define d2_ShowTxt ((int (*)(D2_TEXT_COORD, D2_TEXT_COORD, char*, int)) d2_ShowTxt)
#endif
#if defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(int, unsigned int)) main_RunFrameLoop)
#endif
#if defined(REBREW_GOLD)
#define d2_GetControlValue ((int (*)(int)) d2_GetControlValue)
#endif
#if !defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(int, int, char*)) d2_LoadForm)
#endif
#if !defined(REBREW_GOLD)
#define d2_CreateWindowScrollbar ((void (*)(int, int, int, int, int, int*, int*, int*)) d2_CreateWindowScrollbar)
#endif
#if !defined(REBREW_GOLD)
#define vfs_ListFilesByExtension ((int (*)(int, int, Rec*)) vfs_ListFilesByExtension)
#endif
#if !defined(REBREW_GOLD)
#define d2_GetControlValue ((int (*)(int)) d2_GetControlValue)
#endif
/* ADDRESS: GOLD 0x005d3600 */
/* ADDRESS: GOLDDE 0x005d34b0 */
int d2_OpenFileSelector(int wait, int mode, int title, char* a4, char* a5, char* out)
{
	int list;
	int field;
	int result;
	int flag;
	int ok;
	int w;
	int h;
	char buf[0x20];
	FileSlot_d2_OpenFileSelector recs[32];
	int dlg;
	int count;
	int i;

	list = -1;
	field = -1;
	ok = -1;
	result = 0;
	dlg = d2_LoadForm(0, 0, "menu\\fileselector");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) title);
	d2_SetForm(dlg, 0);
	d2_CreateWindowScrollbar(0x140, 0x100, d2_CurrentWindowId, d2_GetFormWindow(dlg, 1), 0x18, &w, &h, &field);
	memset(recs, 0, sizeof(recs));
	count = vfs_ListFilesByExtension(a4, a5, recs);
	flag = mode & 1;
	if (!flag) {
		d2_SetForm(dlg, 3);
		ok = d2_GetWindowListItem(dlg, 3, io_AppendText((char*) 0x1ccc));
		d2_SetForm(dlg, 0);
		list = d2_GetWindowListItem(dlg, 0, 0);
		d2_SetElementValue(list, txt_TextEntries[7373]);
	}
	d2_SetForm(dlg, 1);
	for (i = 0; i < count; i++) {
		recs[i].id = d2_ShowTxt(0, (short) (i * 24), recs[i].name, d2_CurrentWindowId);
		SELECT_SHOWN = 1;
		SELECT_VALUE = 1;
		SELECT_WIDTH = SELECT_WINDOW_WIDTH;
		SELECT_FLAGS = 3;
	}
	itoa(count, buf, 10);
	d2_SetLabelText(field, buf);
	d2_SetElementFont(field, 0x54);
	while (main_RunFrameLoop((int) d2_OpenFileSelector, wait) != 0) {
		if (g_14673a0 != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed != 0) {
			for (i = 0; i < count; i++) {
				if (d2_CurrentElementId == recs[i].id) {
					if (flag) {
						sprintf(out, "%s\\%s%s", a4, recs[i].name, a5);
						d2_DialogCloseRequested = 1;
						result = 1;
					}
					else {
						d2_SetElementValue(list, recs[i].name);
					}
					break;
				}
			}
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == ok) {
			if (!flag) {
				sprintf(out, "%s\\%s%s", a4, d2_GetControlValue(list), a5);
			}
			d2_DialogCloseRequested = 1;
			result = 1;
		}
	}
	d2_DestroyForm(dlg);
	return result;
}
#if !defined(REBREW_GOLD)
#undef d2_GetControlValue
#endif
#if !defined(REBREW_GOLD)
#undef vfs_ListFilesByExtension
#endif
#if !defined(REBREW_GOLD)
#undef d2_CreateWindowScrollbar
#endif
#if !defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef d2_GetControlValue
#endif
#if defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if defined(REBREW_GOLD)
#undef d2_ShowTxt
#endif
#if defined(REBREW_GOLD)
#undef vfs_ListFilesByExtension
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef d2_Controls
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_Controls (*(char**) &d2_Controls)
#endif
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(short, short, char*)) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define vfs_ListFilesByExtension ((int (*)(char*, char*, FileSlot_d2_OpenFileSelector*)) vfs_ListFilesByExtension)
#endif
#if defined(REBREW_GOLD)
#define d2_ShowTxt ((int (*)(D2_TEXT_COORD, D2_TEXT_COORD, char*, int)) d2_ShowTxt)
#endif
#if defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(int, unsigned int)) main_RunFrameLoop)
#endif
#if defined(REBREW_GOLD)
#define d2_GetControlValue ((int (*)(int)) d2_GetControlValue)
#endif
#if !defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(int, int, char*)) d2_LoadForm)
#endif
#if !defined(REBREW_GOLD)
#define d2_CreateWindowScrollbar ((void (*)(int, int, int, int, int, int*, int*, int*)) d2_CreateWindowScrollbar)
#endif
#if !defined(REBREW_GOLD)
#define vfs_ListFilesByExtension ((int (*)(int, int, Rec*)) vfs_ListFilesByExtension)
#endif
#if !defined(REBREW_GOLD)
#define d2_GetControlValue ((int (*)(int)) d2_GetControlValue)
#endif
/* ADDRESS: GOLDDETL 0x005c10d0 */
int d2_OpenFileSelector(int wait, int mode, int title, int a4, int a5, char* out)
{
	int list;
	int field;
	int result;
	int flag;
	int ok;
	int w;
	int h;
	char buf[0x20];
	Rec recs[32];
	int dlg;
	int count;
	int i;

	list = -1;
	field = -1;
	ok = -1;
	result = 0;
	dlg = d2_LoadForm(0, 0, "menu\\fileselector");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) (title));
	d2_SetForm(dlg, 0);
	d2_CreateWindowScrollbar(0x140, 0x100, d2_CurrentWindowId, d2_GetFormWindow(dlg, 1), 0x18, &w, &h, &field);
	memset(recs, 0, sizeof(recs));
	count = vfs_ListFilesByExtension(a4, a5, recs);
	flag = mode & 1;
	if (!flag) {
		d2_SetForm(dlg, 3);
		ok = d2_GetWindowListItem(dlg, 3, io_AppendText((char*) (0x1ccc)));
		d2_SetForm(dlg, 0);
		list = d2_GetWindowListItem(dlg, 0, 0);
		d2_SetElementValue(list, txt_TextEntries[7373]);
	}
	d2_SetForm(dlg, 1);
	for (i = 0; i < count; i++) {
		recs[i].id = d2_ShowTxt(0, (short) (i * 24), recs[i].name, d2_CurrentWindowId);
		SELECT_SHOWN = 1;
		SELECT_VALUE = 1;
		SELECT_WIDTH = SELECT_WINDOW_WIDTH;
		SELECT_FLAGS = 3;
	}
	itoa(count, buf, 10);
	d2_SetLabelText(field, buf);
	d2_SetElementFont(field, 0x54);
	while (main_RunFrameLoop((void*) d2_OpenFileSelector, wait) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed != 0) {
			for (i = 0; i < count; i++) {
				if (d2_CurrentElementId == recs[i].id) {
					if (flag) {
						sprintf(out, "%s\\%s%s", a4, recs[i].name, a5);
						d2_DialogCloseRequested = 1;
						result = 1;
					}
					else {
						d2_SetElementValue(list, recs[i].name);
					}
					break;
				}
			}
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == ok) {
			if (!flag) {
				sprintf(out, "%s\\%s%s", a4, d2_GetControlValue(list), a5);
			}
			d2_DialogCloseRequested = 1;
			result = 1;
		}
	}
	d2_DestroyForm(dlg);
	return result;
}
#if !defined(REBREW_GOLD)
#undef d2_GetControlValue
#endif
#if !defined(REBREW_GOLD)
#undef vfs_ListFilesByExtension
#endif
#if !defined(REBREW_GOLD)
#undef d2_CreateWindowScrollbar
#endif
#if !defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef d2_GetControlValue
#endif
#if defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if defined(REBREW_GOLD)
#undef d2_ShowTxt
#endif
#if defined(REBREW_GOLD)
#undef vfs_ListFilesByExtension
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef d2_Controls
#endif

#endif
/* ADDRESS: GOLDDETL 0x005c1410 */
/* ADDRESS: GOLDDE 0x005d3810 */
int d2_ConfirmTextIdMessageBox(int arg, unsigned int flags)
{
	int h;
	int wflags;
	int result;
	int start;
	int ctx;
	int i;
	int id;
	int* ids;

	start = gm_GameTicks;
	result = 0;
	if (d2_ConfirmTextMsgBoxLock) {
		return 0;
	}
	wflags = main_LoopFlags & ~0x38;
	if (flags & 2) {
		h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "misc\\Messagebox_Autosize");
	}
	else if (flags & 0x10) {
		h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "misc\\Messagebox_BIG");
	}
	else if (flags & 0x20) {
		h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "misc\\Messagebox_VERY_BIG");
	}
	else if (flags & 0x100) {
		h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "misc\\Messagebox_NONE_PERGA");
		d2_SetForm(h, 1);
	}
	else {
		h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "misc\\Messagebox");
	}
	if (flags & 8) {
		wflags = 0x717c6;
	}
	io_AppendText((char*) (arg));
	d2_CenterDialogWindows(h);
	d2_ConfirmTextMsgBoxLock = 1;
	ctx = d2_CreateRadioGroup(0);
	for (i = 0; i < CONFIRM_COUNT; i++) {
		ids = CONFIRM_IDS;
		id = ids[i];
		if (CONFIRM_KIND != d2_CONTROL_WINDOW) {
			d2_AddToRadioGroup(ctx, ids[i]);
		}
	}
	while (main_RunFrameLoop(d2_ConfirmTextIdMessageBox, wflags)) {
		d2_UpdateRadioGroup(ctx);
		if (flags & 0x40) {
			d2_BringFormToFront(h);
		}
		if (d2_DialogButtonAction != CONFIRM_ACCEPT) {
			if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
				result = 0;
			}
		}
		else {
			d2_DialogCloseRequested = 1;
			result = 1;
		}
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		if ((flags & 4) && (unsigned int) gm_GameTicks > (unsigned int) (start + 500)) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_ConfirmTextMsgBoxLock = 0;
	d2_ClearRadioGroup(ctx);
	d2_DestroyForm(h);
	return result;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x005e0060 */
int ls_FindEmptySavegameSlot(int count, char* base)
{
	int index;
	int* entry;

	index = 2;
	if (count <= 2) {
		return -1;
	}
	entry = (int*) (base + 0x448);
	do {
		if (*entry == -1) {
			return index;
		}
		index++;
		entry = (int*) ((char*) entry + 0x220);
	} while (index < count);
	return -1;
}

#endif
/* Stores a 0x210-byte save record in its slot (0x220 bytes per slot).
 * QUICKSAVE takes slot 1 and AUTOSAVE slot 0; any other name takes `slot`,
 * but slots 0 and 1 only accept their own name. Returns the slot, or -1 when
 * the name does not fit the slot or the slot is in use. */
/* ADDRESS: GOLD 0x005d3b50 */
/* ADDRESS: GOLDTL 0x005e0090 */
/* ADDRESS: GOLDDETL 0x005c15f0 */
/* ADDRESS: GOLDDE 0x005d3a00 */
int ls_AssignSavegameSlot(int count, unsigned char* slots, int slot, const void* record)
{
	const char* name = (const char*) record + 9;
	unsigned char* entry;
	int index;
	int r;
	if (strcmpi(name, "QUICKSAVE") == 0) {
		index = 1;
	}
	else if (strcmpi(name, "AUTOSAVE") == 0) {
		index = 0;
	}
	else {
		index = slot;
	}
	if (index == 0) {
		r = strcmpi(name, "AUTOSAVE");
	}
	else if (index == 1) {
		r = strcmpi(name, "QUICKSAVE");
	}
	else {
		if (index == -1) {
			goto done;
		}
		r = 0;
	}
	if (r != 0) {
		index = -1;
	}
	else {
		if (*(int*) (slots + 8 + index * 0x220) != -1) {
			return -1;
		}
		entry = slots + index * 0x220;
		entry[0] = (unsigned char) index;
		memcpy(entry + 0x10, record, 0x210);
	}
done:
	return index;
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define vfs_ListFilesByExtension ((int (*)(char*, char*, void*)) vfs_ListFilesByExtension)
#endif
#if defined(REBREW_GOLD)
#define vfs_Tfopen ((int (*)(char*, char*, int)) vfs_Tfopen)
#endif
#if defined(REBREW_GOLD)
#define ls_LoadSavegameHeader ((int (*)(int, char*)) ls_LoadSavegameHeader)
#endif
#if defined(REBREW_GOLD)
#define CloseVfsStream ((int (*)(int)) CloseVfsStream)
#endif
#if defined(REBREW_GOLD)
#define ls_AssignSavegameSlot ((int (*)(int, void*, int, void*)) ls_AssignSavegameSlot)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define d2_ShowTxt ((int (*)(int, int, char*, int)) d2_ShowTxt)
#endif
#if !defined(REBREW_GOLD)
#define vfs_ListFilesByExtension ((int (*)(char*, char*, void*)) vfs_ListFilesByExtension)
#endif
#if !defined(REBREW_GOLD)
#define vfs_Tfopen ((int (*)(char*, char*, int)) vfs_Tfopen)
#endif
#if !defined(REBREW_GOLD)
#define ls_LoadSavegameHeader ((int (*)(int, char*)) ls_LoadSavegameHeader)
#endif
#if !defined(REBREW_GOLD)
#define CloseVfsStream ((int (*)(int)) CloseVfsStream)
#endif
#if !defined(REBREW_GOLD)
#define ls_AssignSavegameSlot ((int (*)(int, void*, int, void*)) ls_AssignSavegameSlot)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetElementFont ((int (*)(int, int)) d2_SetElementFont)
#endif
/* ADDRESS: GOLD 0x005d3c00 */
/* ADDRESS: GOLDDE 0x005d3ab0 */
void d2_PopulateSaveSlotList(int a, int b, void* slots, void* files, char* path, int mode)
{
	SaveSlotItem* items = (SaveSlotItem*) slots;
	SaveFileRec* records = (SaveFileRec*) files;
	int i, count, file, index, element, x;
	char header[0xfc], empty[0x210], text[64];

	memset(items, 0, 0x2100);
	for (i = 0; i < 16; i++) {
		items[i].txt_id = -1;
		items[i].win_id = -1;
	}
	count = vfs_ListFilesByExtension(path, ".SAV", records);
	if (count > 16) {
		count = 16;
	}
	for (i = 0; i < count; i++) {
		file = vfs_Tfopen(records[i].filename, "rb", g_6333fc);
		if (!file) {
			continue;
		}
		if (!ls_LoadSavegameHeader(file, header) || (header[4] & 2)) {
			CloseVfsStream(file);
			continue;
		}
		CloseVfsStream(file);
		index = ls_AssignSavegameSlot(16, items, (unsigned char) header[0x6d], &records[i]);
		if (index == -1) {
			continue;
		}
		d2_SetForm(a, b);
		element =
			d2_CreateChildWindow(0, (short) (index * 130), (short) (*(short*) (g_6ed980 + 8) - 16), 0x82, 16, g_6ed938);
		items[index].win_id = element;
		g_f8f134[element].font = 0x54;
		element = d2_ShowTxt(0xa8, -2, header + 0x9c, g_6ed938);
		items[index].txt_id = element;
		d2_SetElementFont(element, 0x53);
		strcpy(items[index].title, header + 0x9c);
		items[index].used = 1;
		if (ls_FileVersion >= 0x10028) {
			for (x = 0; x < 120; x++) {
				g_766320[x * 160] = 0;
				g_766320[x * 160 + 159] = 0;
			}
			for (x = 0; x < 160; x++) {
				g_766320[x] = 0;
				g_766320[119 * 160 + x] = 0;
			}
			d2_AddWindowRawElement(0, 0, 160, 120, g_766320, g_6ed938);
		}
		*(int*) (g_f8f080 + items[index].txt_id * 0x2ec + 0x4c) = 1;
		*(short*) (g_f8f080 + items[index].txt_id * 0x2ec + 0x14) = *(short*) (g_6ed980 + 8) - 0xa0;
		*(int*) (g_f8f080 + items[index].txt_id * 0x2ec + 0x1c0) = 3;
		d2_CreateChildWindow(0xa4, 0x12, (short) (*(short*) (g_6ed980 + 8) - 0xb0), 0x6e, 16, g_6ed938);
		g_f8f134[g_6ed938].font = 0x54;
		g_f8f134[g_6ed938].state = 0;
		sprintf(text, "%i%c", *(int*) (header + 0x68), 0x11);
		io_AppendText(
			(char*) (0x1cc5),
			header + 5,
			*(int*) (header + 0x32) + 0x578,
			*(unsigned short*) (header + 0x36),
			*(int*) (header + 0x38) % 60
		);
		io_AppendText(
			(char*) (0x1cc6),
			(header[0x6c] ? 0x11e : 0x114) + (unsigned char) header[0x62],
			header + 0x40,
			(header[0x6c] ? 0x18f : 0x130) + (unsigned char) header[0x60],
			(header[0x6c] ? 0x27b : 0x253) + (unsigned char) header[0x61],
			text,
			txt_TextEntries[7308 + *(int*) (header + 0x98)]
		);
	}
	memset(g_766320, 0, 0x9600);
	for (i = 0; i < 16; i++) {
		if (items[i].win_id != -1) {
			continue;
		}
		memset(empty, 0, sizeof(empty));
		sprintf(empty + 9, txt_TextEntries[7368], i);
		index = ls_AssignSavegameSlot(16, items, i, empty);
		if (index == -1) {
			continue;
		}
		d2_SetForm(a, b);
		items[index].used = 0;
		element =
			d2_CreateChildWindow(0, (short) (index * 130), (short) (*(short*) (g_6ed980 + 8) - 16), 0x78, 16, g_6ed938);
		items[index].win_id = element;
		g_f8f134[element].font = 0x54;
		element = d2_ShowTxt(0xa8, 0, items[index].label, g_6ed938);
		items[index].txt_id = element;
		d2_SetElementFont(element, 0x53);
		d2_AddWindowRawElement(0, 0, 160, 120, g_766320, g_6ed938);
		d2_AddElementToWindow(0x3c, 0x20, 0x4fb, g_6ed938);
		*(int*) (g_f8f080 + items[index].txt_id * 0x2ec + 0x4c) = 1;
		*(short*) (g_f8f080 + items[index].txt_id * 0x2ec + 0x14) = *(short*) (g_6ed980 + 8) - 0xa0;
		*(int*) (g_f8f080 + items[index].txt_id * 0x2ec + 0x1c0) = 3;
		d2_CreateChildWindow(0xa4, 0x18, (short) (*(short*) (g_6ed980 + 8) - 0xb0), 0x60, 16, g_6ed938);
		g_f8f134[g_6ed938].font = 0x54;
		io_AppendText((char*) (0x1cc7));
	}
}
#if !defined(REBREW_GOLD)
#undef d2_SetElementFont
#endif
#if !defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if !defined(REBREW_GOLD)
#undef ls_AssignSavegameSlot
#endif
#if !defined(REBREW_GOLD)
#undef CloseVfsStream
#endif
#if !defined(REBREW_GOLD)
#undef ls_LoadSavegameHeader
#endif
#if !defined(REBREW_GOLD)
#undef vfs_Tfopen
#endif
#if !defined(REBREW_GOLD)
#undef vfs_ListFilesByExtension
#endif
#if defined(REBREW_GOLD)
#undef d2_ShowTxt
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef ls_AssignSavegameSlot
#endif
#if defined(REBREW_GOLD)
#undef CloseVfsStream
#endif
#if defined(REBREW_GOLD)
#undef ls_LoadSavegameHeader
#endif
#if defined(REBREW_GOLD)
#undef vfs_Tfopen
#endif
#if defined(REBREW_GOLD)
#undef vfs_ListFilesByExtension
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define vfs_ListFilesByExtension ((int (*)(char*, char*, void*)) vfs_ListFilesByExtension)
#endif
#if defined(REBREW_GOLD)
#define vfs_Tfopen ((int (*)(char*, char*, int)) vfs_Tfopen)
#endif
#if defined(REBREW_GOLD)
#define ls_LoadSavegameHeader ((int (*)(int, char*)) ls_LoadSavegameHeader)
#endif
#if defined(REBREW_GOLD)
#define CloseVfsStream ((int (*)(int)) CloseVfsStream)
#endif
#if defined(REBREW_GOLD)
#define ls_AssignSavegameSlot ((int (*)(int, void*, int, void*)) ls_AssignSavegameSlot)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define d2_ShowTxt ((int (*)(int, int, char*, int)) d2_ShowTxt)
#endif
#if !defined(REBREW_GOLD)
#define vfs_RootDir (*(int*) &vfs_RootDir)
#endif
#if !defined(REBREW_GOLD)
#define vfs_ListFilesByExtension ((int (*)(char*, char*, void*)) vfs_ListFilesByExtension)
#endif
#if !defined(REBREW_GOLD)
#define vfs_Tfopen ((int (*)(char*, char*, int)) vfs_Tfopen)
#endif
#if !defined(REBREW_GOLD)
#define ls_LoadSavegameHeader ((int (*)(int, char*)) ls_LoadSavegameHeader)
#endif
#if !defined(REBREW_GOLD)
#define CloseVfsStream ((int (*)(int)) CloseVfsStream)
#endif
#if !defined(REBREW_GOLD)
#define ls_AssignSavegameSlot ((int (*)(int, void*, int, void*)) ls_AssignSavegameSlot)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetElementFont ((int (*)(int, int)) d2_SetElementFont)
#endif
/* ADDRESS: GOLDTL 0x005e0140 */
/* ADDRESS: GOLDDETL 0x005c16a0 */
void d2_PopulateSaveSlotList(int a, int b, SaveSlotItem* items, SaveFileRec* records, char* path, int mode)
{
	int i, count, file, index, element, x;
	char header[0xfc], empty[0x210], text[64];

	memset(items, 0, 0x2100);
	for (i = 0; i < 16; i++) {
		items[i].txt_id = -1;
		items[i].win_id = -1;
	}
	count = vfs_ListFilesByExtension(path, ".SAV", records);
	if (count > 16) {
		count = 16;
	}
	for (i = 0; i < count; i++) {
		file = vfs_Tfopen(records[i].filename, "rb", vfs_RootDir);
		if (!file) {
			continue;
		}
		if (!ls_LoadSavegameHeader(file, header) || (header[4] & 2)) {
			CloseVfsStream(file);
			continue;
		}
		CloseVfsStream(file);
		index = ls_AssignSavegameSlot(16, items, (unsigned char) header[0x6d], &records[i]);
		if (index == -1) {
			continue;
		}
		d2_SetForm(a, b);
		element = d2_CreateChildWindow(
			0,
			(short) (index * 130),
			(short) (*(short*) ((int) d2_CurrentWindow + 0xc) - 16),
			0x82,
			16,
			d2_CurrentWindowId
		);
		items[index].win_id = element;
		d2_WindowMetricsView[element].font = 0x54;
		element = d2_ShowTxt(0xa8, -2, header + 0x9c, d2_CurrentWindowId);
		items[index].txt_id = element;
		d2_SetElementFont(element, 0x53);
		strcpy(items[index].title, header + 0x9c);
		items[index].used = 1;
		if (ls_FileVersion >= 0x10028) {
			for (x = 0; x < 120; x++) {
				ls_SavePreviewPixels[x * 160] = 0;
				ls_SavePreviewPixels[x * 160 + 159] = 0;
			}
			for (x = 0; x < 160; x++) {
				ls_SavePreviewPixels[x] = 0;
				ls_SavePreviewPixels[119 * 160 + x] = 0;
			}
			d2_AddWindowBitmapElement(0, 0, 160, 120, ls_SavePreviewPixels, d2_CurrentWindowId);
		}
		*(int*) (d2_Controls + items[index].txt_id * 0x2f4 + 0x5c) = 1;
		*(int*) (d2_Controls + items[index].txt_id * 0x2f4 + 0x18) = *(int*) ((int) d2_CurrentWindow + 0xc) - 0xa0;
		*(int*) (d2_Controls + items[index].txt_id * 0x2f4 + 0x1d0) = 3;
		d2_CreateChildWindow(
			0xa4,
			0x12,
			(short) (*(short*) ((int) d2_CurrentWindow + 0xc) - 0xb0),
			0x6e,
			16,
			d2_CurrentWindowId
		);
		d2_WindowMetricsView[d2_CurrentWindowId].font = 0x54;
		d2_WindowMetricsView[d2_CurrentWindowId].state = 0;
		sprintf(text, "%i%c", *(int*) (header + 0x68), 0x11);
		io_AppendText(
			(char*) (0x1cc5),
			header + 5,
			*(int*) (header + 0x32) + 0x578,
			*(unsigned short*) (header + 0x36),
			*(int*) (header + 0x38) % 60
		);
		io_AppendText(
			(char*) (0x1cc6),
			(header[0x6c] ? 0x11e : 0x114) + (unsigned char) header[0x62],
			header + 0x40,
			(header[0x6c] ? 0x18f : 0x130) + (unsigned char) header[0x60],
			(header[0x6c] ? 0x27b : 0x253) + (unsigned char) header[0x61],
			text,
			txt_TextEntries[0x1c8c + *(int*) (header + 0x98)]
		);
	}
	memset(ls_SavePreviewPixels, 0, 0x9600);
	for (i = 0; i < 16; i++) {
		if (items[i].win_id != -1) {
			continue;
		}
		memset(empty, 0, sizeof(empty));
		sprintf(empty + 9, txt_TextEntries[0x1cc8], i);
		index = ls_AssignSavegameSlot(16, items, i, empty);
		if (index == -1) {
			continue;
		}
		d2_SetForm(a, b);
		items[index].used = 0;
		element = d2_CreateChildWindow(
			0,
			(short) (index * 130),
			(short) (*(short*) ((int) d2_CurrentWindow + 0xc) - 16),
			0x78,
			16,
			d2_CurrentWindowId
		);
		items[index].win_id = element;
		d2_WindowMetricsView[element].font = 0x54;
		element = d2_ShowTxt(0xa8, 0, items[index].label, d2_CurrentWindowId);
		items[index].txt_id = element;
		d2_SetElementFont(element, 0x53);
		d2_AddWindowBitmapElement(0, 0, 160, 120, ls_SavePreviewPixels, d2_CurrentWindowId);
		d2_AddElementToWindow(0x3c, 0x20, 0x4fb, d2_CurrentWindowId);
		*(int*) (d2_Controls + items[index].txt_id * 0x2f4 + 0x5c) = 1;
		*(int*) (d2_Controls + items[index].txt_id * 0x2f4 + 0x18) = *(int*) ((int) d2_CurrentWindow + 0xc) - 0xa0;
		*(int*) (d2_Controls + items[index].txt_id * 0x2f4 + 0x1d0) = 3;
		d2_CreateChildWindow(
			0xa4,
			0x18,
			(short) (*(short*) ((int) d2_CurrentWindow + 0xc) - 0xb0),
			0x60,
			16,
			d2_CurrentWindowId
		);
		d2_WindowMetricsView[d2_CurrentWindowId].font = 0x54;
		io_AppendText((char*) (0x1cc7));
	}
}
#if !defined(REBREW_GOLD)
#undef d2_SetElementFont
#endif
#if !defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if !defined(REBREW_GOLD)
#undef ls_AssignSavegameSlot
#endif
#if !defined(REBREW_GOLD)
#undef CloseVfsStream
#endif
#if !defined(REBREW_GOLD)
#undef ls_LoadSavegameHeader
#endif
#if !defined(REBREW_GOLD)
#undef vfs_Tfopen
#endif
#if !defined(REBREW_GOLD)
#undef vfs_ListFilesByExtension
#endif
#if !defined(REBREW_GOLD)
#undef vfs_RootDir
#endif
#if defined(REBREW_GOLD)
#undef d2_ShowTxt
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef ls_AssignSavegameSlot
#endif
#if defined(REBREW_GOLD)
#undef CloseVfsStream
#endif
#if defined(REBREW_GOLD)
#undef ls_LoadSavegameHeader
#endif
#if defined(REBREW_GOLD)
#undef vfs_Tfopen
#endif
#if defined(REBREW_GOLD)
#undef vfs_ListFilesByExtension
#endif

#endif
#if defined(REBREW_GOLD)
/* Gold native hover test: window stride 0x3c4/id +0x26c, control stride 0x2ec/parent +0x30. */
#define d2_Controls ((char*) d2_Controls)
#endif
#if !defined(REBREW_GOLD)
#define d2_PopulateSaveSlotList ((void (*)(int, int, void*, void*, char*, int)) d2_PopulateSaveSlotList)
#endif
#if defined(REBREW_GOLD)
#define d2_CreateWindowScrollbar ((void (*)(int, int, int, int, int, int*, int*, int*)) d2_CreateWindowScrollbar)
#endif
#if !defined(REBREW_GOLD)
#define d2_CreateWindowScrollbar ((void (*)(int, int, int, int, int, int*, int*, int*)) d2_CreateWindowScrollbar)
#endif
/* ADDRESS: GOLDDETL 0x005c1c60 */
/* ADDRESS: GOLD 0x005d41d0 */
/* ADDRESS: GOLDDE 0x005d4080 */
int d2_ShowLoadGameMenu(void)
{
	int result;
	int style;
	int h;
	int c;
	int a;
	int b;
	char text[0x104];
	SaveItem items[16];
	char buf[0x4200];
	int i;

#if defined(REBREW_GOLD)
	result = 0;
	style = main_LoopFlags;
	h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "menu\\loadgame_new");
	d2_PositionFormWindows(h, 1);
	d2_CenterForm(h, 2);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(0, 2);
	io_AppendText((char*) (0x1c57));
	d2_SetForm(0, 0);
	d2_CreateWindowScrollbar(0x214, 0x168, d2_CurrentWindowId, d2_GetFormWindow(h, 1), 0x82, &b, &c, &a);
	d2_PopulateSaveSlotList(h, 1, items, buf, "gamedata/saves", 0);
	while (main_RunFrameLoop((void*) d2_ShowLoadGameMenu, style) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed != 0) {
			for (i = 0; i < 16; i++) {
				if (items[i].used != 0 && items[i].slot != -1 &&
					(d2_CurrentElementId == items[i].id || d2_HoveredWindow == items[i].slot ||
					 (d2_HoveredWindow != -1 &&
					  (char*) ((D2_LOADMENU_CTL_GOLD*)
								   d2_Controls)[((D2_LOADMENU_WIN_GOLD*) d2_Windows)[d2_HoveredWindow].id]
							  .parent == (char*) &((D2_LOADMENU_WIN_GOLD*) d2_Windows)[items[i].slot]))) {
					goto found;
				}
			}
			continue;
		found:
			if (gm_InWorldHud == 0 || d2_ConfirmTextIdMessageBox((int) txt_TextEntries[7369], 0x101) != 0) {
				sprintf(text, "Gamedata\\Saves\\%s.SAV", items[i].name);
				strcpy(g_75e360, text);
				(*(int*) &gm_ClientModeFlags) = 10;
				d2_DialogCloseRequested = 1;
				result = 1;
			}
		}
	}
	d2_DestroyForm(h);
	return result;
#else
	result = 0;
	style = main_LoopFlags;
	h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "menu\\loadgame_new");
	d2_PositionFormWindows(h, 1);
	d2_CenterForm(h, 2);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(0, 2);
	io_AppendText((char*) (0x1c57));
	d2_SetForm(0, 0);
	d2_CreateWindowScrollbar(0x214, 0x168, d2_CurrentWindowId, d2_GetFormWindow(h, 1), 0x82, &b, &c, &a);
	d2_PopulateSaveSlotList(h, 1, items, buf, "gamedata/saves", 0);
	while (main_RunFrameLoop(d2_ShowLoadGameMenu, style) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed != 0) {
			for (i = 0; i < 16; i++) {
				if (items[i].used != 0 && items[i].slot != -1 &&
					(d2_CurrentElementId == items[i].id || d2_HoveredWindow == items[i].slot ||
					 (d2_HoveredWindow != -1 && LOAD_MENU_HOVER_PARENT == LOAD_MENU_WINDOW(items[i].slot)))) {
					goto found;
				}
			}
			continue;
		found:
			if (gm_InWorldHud == 0 || d2_ConfirmTextIdMessageBox((int) txt_TextEntries[7369], 0x101) != 0) {
				sprintf(text, "Gamedata\\Saves\\%s.SAV", items[i].name);
				strcpy(ls_NetworkSavePath, text);
				(*(int*) &gm_ClientModeFlags) = 0xa;
				d2_DialogCloseRequested = 1;
				result = 1;
			}
		}
	}
	d2_DestroyForm(h);
	return result;
#endif
}
#if !defined(REBREW_GOLD)
#undef d2_CreateWindowScrollbar
#endif
#if defined(REBREW_GOLD)
#undef d2_CreateWindowScrollbar
#endif
#if !defined(REBREW_GOLD)
#undef d2_PopulateSaveSlotList
#endif
#if defined(REBREW_GOLD)
#undef d2_Controls
#endif

#if !defined(REBREW_GOLD)
#define d2_PopulateSaveSlotList ((void (*)(int, int, void*, void*, char*, int)) d2_PopulateSaveSlotList)
#endif
/* ADDRESS: GOLDDETL 0x005c1e90 */
/* ADDRESS: GOLDDE 0x005d42b0 */
int d2_RunLoadNetworkGameDialog(void)
{
	int result;
	int style;
	int h;
	int count_label_id;
	int down_button_id;
	int up_button_id;
	SaveItem items[16];
	char buf[0x4200];
	int i;

	result = 0;
	style = main_LoopFlags;
	h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "menu\\loadgame_new");
	d2_PositionFormWindows(h, 1);
	d2_CenterForm(h, 2);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(0, 2);
	io_AppendText((char*) (0x1c57));
	d2_SetForm(0, 0);
	D2_WINDOW_SCROLLBAR(
		0x214,
		0x168,
		d2_CurrentWindowId,
		D2_GET_FORM_WINDOW(h, 1),
		0x82,
		&down_button_id,
		&up_button_id,
		&count_label_id
	);
	d2_PopulateSaveSlotList(h, 1, items, buf, "gamedata/network", 1);
	while (main_RunFrameLoop(d2_RunLoadNetworkGameDialog, style) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed != 0) {
			for (i = 0; i < 16; i++) {
				if (items[i].used != 0 && items[i].slot != -1 &&
					(d2_CurrentElementId == items[i].id || d2_HoveredWindow == items[i].slot ||
					 (d2_HoveredWindow != -1 && NETWORK_MENU_HOVER_PARENT == NETWORK_MENU_WINDOW(items[i].slot)))) {
					goto found;
				}
			}
			continue;
		found:
			if (gm_InWorldHud == 0 || d2_ConfirmTextIdMessageBox((int) txt_TextEntries[7369], 0x101) != 0) {
				strcpy(ls_NetworkSavePath, items[i].name);
				d2_DialogCloseRequested = 1;
				result = 1;
			}
		}
	}
	d2_DestroyForm(h);
	return result;
}
#if !defined(REBREW_GOLD)
#undef d2_PopulateSaveSlotList
#endif

/* ADDRESS: GOLDDETL 0x005c20a0 */
/* ADDRESS: GOLDDE 0x005d44c0 */
int d2_EditSlotTextInput(int input_x, int input_y, char* text)
{
	int result;
	int input_control;

	result = 0;
	input_control = d2_OpenInputIcon(input_x, input_y, 0, d2_FontHeight, 1);
	d2_SetElementFont(input_control, 0x53);
	d2_SetElementValue(input_control, text);
	d2_SelectControl(input_control);
#if defined(REBREW_GOLD)
	{
		int* index;
		index = &d2_Controls[input_control].bild_offset;
		*(int*) (SLOT_INPUT_ARG1 + *index * 0x160) = 0x80;
		*(int*) (SLOT_INPUT_ARG2 + *index * 0x160) = 0x110;
	}
#else
	*(int*) (SLOT_INPUT_ARG1 + SLOT_INPUT_BILD_INDEX(input_control) * 0x160) = 0x80;
	*(int*) (SLOT_INPUT_ARG2 + SLOT_INPUT_BILD_INDEX(input_control) * 0x160) = 0x110;
#endif
	d2_SetBildArgument(input_control, 0x1f);
	while (main_RunFrameLoop(d2_EditSlotTextInput, main_LoopFlags) != 0) {
		if ((*(unsigned char*) &io_LastKeyScancode) == 0x1c) {
			strcpy(text, ((char* (*)(int) ) d2_GetControlValue)(input_control));
			d2_DialogCloseRequested = 1;
			result = 1;
		}
		if (io_RightButtonReleased != 0 || tp_d2_SelectedControl == 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyElement(input_control);
	return result;
}

#if !defined(REBREW_GOLD)
#define d2_PopulateSaveSlotList ((void (*)(int, int, void*, void*, char*, int)) d2_PopulateSaveSlotList)
#endif
#if defined(REBREW_GOLD)
#define g_766320 (*(Blob*) g_766320)
#endif
/* ADDRESS: GOLDDETL 0x005c21b0 */
/* ADDRESS: GOLD 0x005d4720 */
/* ADDRESS: GOLDDE 0x005d45d0 */
int d2_RunSaveGameDialog(Blob* src)
{
	int i;
	int form_id;
	int slot_list_window;
	int wait;
	int up_button_id;
	int down_button_id;
	int count_label_id;
	int st;
	char tmp[0x104];
	char buf[0x104];
	Slot_d2_RunSaveGameDialog slots[16];
	Rec_d2_RunSaveGameDialog recs[32];
	int flag;
	int h;

	wait = main_LoopFlags;
	form_id = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "menu\\loadgame_new");
	d2_PositionFormWindows(form_id, 1);
	d2_CenterForm(form_id, 2);
	d2_SetForm(form_id, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(0, 2);
	io_AppendText((char*) (0x1c58));
	d2_SetForm(0, 0);
	D2_WINDOW_SCROLLBAR(
		0x214,
		0x168,
		d2_CurrentWindowId,
		D2_GET_FORM_WINDOW(form_id, 1),
		0x82,
		&down_button_id,
		&up_button_id,
		&count_label_id
	);
	d2_PopulateSaveSlotList(form_id, 1, slots, recs, "gamedata/saves", 0);
	d2_SetElementEnabled(slots[0].h, 0);
	d2_SetElementEnabled(slots[1].h, 0);
	slot_list_window = D2_GET_FORM_WINDOW(form_id, 1);
	while (main_RunFrameLoop((void*) d2_RunSaveGameDialog, wait) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed != 0 && SAVE_MENU_WINDOW_STATE(slot_list_window) == 0) {
			for (i = 2; i < 16; i++) {
				if (d2_CurrentElementId != slots[i].h && d2_HoveredWindow != slots[i].f8) {
					if (d2_HoveredWindow == -1) {
						continue;
					}
					if (SAVE_MENU_HOVER_PARENT != SAVE_MENU_WINDOW(slots[i].f8)) {
						continue;
					}
				}
				flag = 0;
				sprintf(tmp, "Gamedata\\Saves\\%s.SAV", slots[i].rec.name);
				if (vfs_LookupPath(tmp, (VFS_DIR*) ((int) vfs_RootDir), (VFS_DIR**) &st)) {
					flag = 1;
				}
				d2_SetSlotVisibility(slots[i].h, 0);
				if (!d2_EditSlotTextInput(
						SAVE_MENU_CONTROL_X(slots[i].h),
						SAVE_MENU_CONTROL_Y(slots[i].h),
						slots[i].rec.text
					)) {
					d2_SetSlotVisibility(slots[i].h, 1);
					break;
				}
				if (!flag || d2_ConfirmTextIdMessageBox((int) txt_TextEntries[7371], 0x101)) {
					sprintf(buf, "Gamedata/saves/GILDE_SAVEGAME_%i.SAV", i);
					SAVE_MENU_COPY_PREVIEW(src);
					ls_SaveSlotIndex = i;
					h = d2_OpenMessageBox(txt_TextEntries[7370], 0);
					ls_SaveGame(buf, slots[i].rec.text, 1);
					d2_DestroyForm(h);
					d2_DialogCloseRequested = 1;
				}
				d2_SetSlotVisibility(slots[i].h, 1);
			}
		}
	}
	d2_DestroyForm(form_id);
	return 0;
}
#if defined(REBREW_GOLD)
#undef g_766320
#endif
#if !defined(REBREW_GOLD)
#undef d2_PopulateSaveSlotList
#endif

#if !defined(REBREW_GOLD)
#define d2_PopulateSaveSlotList ((void (*)(int, int, void*, void*, char*, int)) d2_PopulateSaveSlotList)
#endif
/* ADDRESS: GOLDDETL 0x005c24f0 */
/* ADDRESS: GOLDDE 0x005d4920 */
int d2_ShowNetworkLoadGame(const char* preview)
{
	int i;
	int form_id;
	int slot_list_window;
	int wait;
	int up_button_id;
	int down_button_id;
	int count_label_id;
	int st;
	Msg m;
	char tmp[0x104];
	Slot_d2_ShowNetworkLoadGame slots[16];
	Rec_d2_ShowNetworkLoadGame recs[32];
	int flag;

	(void) preview;

	wait = main_LoopFlags;
	form_id = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "menu\\loadgame_new");
	d2_PositionFormWindows(form_id, 1);
	d2_CenterForm(form_id, 2);
	d2_SetForm(form_id, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(0, 2);
	io_AppendText((char*) (0x1c58));
	d2_SetForm(0, 0);
	D2_WINDOW_SCROLLBAR(
		0x214,
		0x168,
		d2_CurrentWindowId,
		D2_GET_FORM_WINDOW(form_id, 1),
		0x82,
		&down_button_id,
		&up_button_id,
		&count_label_id
	);
	d2_PopulateSaveSlotList(form_id, 1, slots, recs, "gamedata/network", 1);
	d2_SetElementEnabled(slots[0].h, 0);
	slot_list_window = D2_GET_FORM_WINDOW(form_id, 1);
	while (main_RunFrameLoop((void*) d2_ShowNetworkLoadGame, wait) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed != 0 && NETWORK_SAVE_WINDOW_STATE(slot_list_window) == 0) {
			for (i = 2; i < 16; i++) {
				if (d2_CurrentElementId != slots[i].h && d2_HoveredWindow != slots[i].window_id) {
					if (d2_HoveredWindow == -1) {
						continue;
					}
					if (NETWORK_SAVE_HOVER_PARENT != NETWORK_SAVE_WINDOW(slots[i].window_id)) {
						continue;
					}
				}
				flag = 0;
				sprintf(tmp, "Gamedata\\network\\%s.SAV", slots[i].rec.name);
				if (vfs_LookupPath(tmp, (VFS_DIR*) ((int) vfs_RootDir), (VFS_DIR**) &st)) {
					flag = 1;
				}
				d2_SetSlotVisibility(slots[i].h, 0);
				if (!d2_EditSlotTextInput(
						NETWORK_SAVE_CONTROL_X(slots[i].h),
						NETWORK_SAVE_CONTROL_Y(slots[i].h),
						slots[i].rec.text
					)) {
					d2_SetSlotVisibility(slots[i].h, 1);
					break;
				}
				if (!flag || d2_ConfirmTextIdMessageBox((int) txt_TextEntries[7371], 0x101)) {
					if (!ls_CanSaveGame()) {
						d2_ShowStatusBanner(txt_TextEntries[7353]);
					}
					else {
						memset(&m, 0, sizeof(m));
						m.f0 = i;
						strcpy(m.name, slots[i].rec.text);
						cm_RequestSysMessage(0xf, &m);
					}
					d2_DialogCloseRequested = 1;
				}
				d2_SetSlotVisibility(slots[i].h, 1);
			}
		}
	}
	d2_DestroyForm(form_id);
	return 0;
}
#if !defined(REBREW_GOLD)
#undef d2_PopulateSaveSlotList
#endif

/* one per opponent */
/* ADDRESS: GOLDTL 0x005e12d0 */
/* ADDRESS: GOLDDETL 0x005c2830 */
/* ADDRESS: GOLD 0x005d4dc0 */
/* ADDRESS: GOLDDE 0x005d4c70 */
void io_SaveIniSettings(void)
{
	char decimal_value_text[32];
	itoa(d3_OptTextureScale, decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "texture_scale", decimal_value_text, io_GameIniPath);
	itoa((*(unsigned int*) &d3_GfxDetails & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "details", decimal_value_text, io_GameIniPath);
	itoa(d3_OptLodHandling, decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "lod_handling", decimal_value_text, io_GameIniPath);
	itoa(d3_OptShadowDetail, decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "shadow_detail", decimal_value_text, io_GameIniPath);
	itoa((*(unsigned int*) &d3_OptFloorMipmapping & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "floor_mipmapping", decimal_value_text, io_GameIniPath);
	itoa((*(unsigned int*) &io_OptGfxPreset & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "gfx_set", decimal_value_text, io_GameIniPath);
	itoa(d3_OptCameraLimits, decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "camera_limits", decimal_value_text, io_GameIniPath);
	itoa((unsigned char) d3_TerrainDetailSetting, decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "floor_lod", decimal_value_text, io_GameIniPath);
	itoa(d3_OptCharacterDetail, decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "character_detail", decimal_value_text, io_GameIniPath);
	itoa((d3_FogDensitySetting & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "fog_plane", decimal_value_text, io_GameIniPath);
	itoa((*(unsigned int*) &main_ResolutionIndex & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "cur_res", decimal_value_text, io_GameIniPath);
	itoa((int) (io_OptGfxOffsetChannels[0] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "brightness_r", decimal_value_text, io_GameIniPath);
	itoa((int) (io_OptGfxOffsetChannels[1] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "brightness_g", decimal_value_text, io_GameIniPath);
	itoa((int) (io_OptGfxOffsetChannels[2] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "brightness_b", decimal_value_text, io_GameIniPath);
	itoa((int) (io_OptGfxOffsetMaster * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "brightness_a", decimal_value_text, io_GameIniPath);
	itoa((int) (io_OptGfxScaleChannels[0] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "contrast_r", decimal_value_text, io_GameIniPath);
	itoa((int) (io_OptGfxScaleChannels[1] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "contrast_g", decimal_value_text, io_GameIniPath);
	itoa((int) (io_OptGfxScaleChannels[2] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "contrast_b", decimal_value_text, io_GameIniPath);
	itoa((int) (io_OptGfxScaleMaster * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "contrast_a", decimal_value_text, io_GameIniPath);
	itoa((int) (io_OptGfxGammaChannels[0] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "gamma_r", decimal_value_text, io_GameIniPath);
	itoa((int) (io_OptGfxGammaChannels[1] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "gamma_g", decimal_value_text, io_GameIniPath);
	itoa((int) (io_OptGfxGammaChannels[2] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "gamma_b", decimal_value_text, io_GameIniPath);
	itoa((int) (io_OptGfxGammaMaster * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "gamma_a", decimal_value_text, io_GameIniPath);
	itoa((*(unsigned int*) &msx_AudioVolumeSettings[0] & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Sound", "master_vol", decimal_value_text, io_GameIniPath);
	itoa(msx_AudioVolumeSettings[1], decimal_value_text, 10);
	WritePrivateProfileStringA("Sound", "sfx_vol", decimal_value_text, io_GameIniPath);
	itoa(msx_AudioVolumeSettings[2], decimal_value_text, 10);
	WritePrivateProfileStringA("Sound", "msx_vol", decimal_value_text, io_GameIniPath);
	itoa(msx_AudioVolumeSettings[3], decimal_value_text, 10);
	WritePrivateProfileStringA("Sound", "speech_vol", decimal_value_text, io_GameIniPath);
	itoa((*(unsigned int*) &msx_AudioExtraSettings[0] & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Sound", "msx_freq", decimal_value_text, io_GameIniPath);
	itoa(io_OptGameSpeed, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "speed", decimal_value_text, io_GameIniPath);
	itoa(io_OptMouseSpeed, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "mouse_speed", decimal_value_text, io_GameIniPath);
	itoa(io_OptScrollSpeed, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "scroll_speed", decimal_value_text, io_GameIniPath);
	itoa((*(unsigned int*) &io_OptCameraSpeed & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "camera_speed", decimal_value_text, io_GameIniPath);
	itoa((*(unsigned int*) &io_OptInvertMouse & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "invert_mouse", decimal_value_text, io_GameIniPath);
	itoa((unsigned char) io_OptNightWatchman[0], decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "nachtwaechter", decimal_value_text, io_GameIniPath);
	WritePrivateProfileStringA("Game", "stadt", io_OptCityName, io_GameIniPath);
	itoa(d2_HistorySpeedMode, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "historie", decimal_value_text, io_GameIniPath);
	itoa(d2_HistoryMenuSelection, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "mission", decimal_value_text, io_GameIniPath);
	itoa(d2_HistorySelectedMission, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "net_mission", decimal_value_text, io_GameIniPath);
	itoa(io_OptShowCursorTxt, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "show_cursor_txt", decimal_value_text, io_GameIniPath);
	itoa(io_OptShowGebInfo, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "show_geb_info", decimal_value_text, io_GameIniPath);
	itoa((*(unsigned int*) &io_OptPanelMode & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "panel_mode", decimal_value_text, io_GameIniPath);
	itoa(io_OptHelpEvents, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "help_events", decimal_value_text, io_GameIniPath);
	itoa(io_OptDifficultyLevel, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "difficulty", decimal_value_text, io_GameIniPath);
	itoa(io_OptHints, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "hints", decimal_value_text, io_GameIniPath);
	itoa((*(unsigned int*) &io_OptPanelHelp & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "panel_help", decimal_value_text, io_GameIniPath);
	itoa(cm_StartingBonusChoices[0], decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_a", decimal_value_text, io_GameIniPath);
	itoa(cm_StartingBonusChoices[1], decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_b", decimal_value_text, io_GameIniPath);
	itoa(cm_StartingBonusChoices[2], decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_c", decimal_value_text, io_GameIniPath);
	itoa(cm_StartingBonusChoices[3], decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_d", decimal_value_text, io_GameIniPath);
	itoa(cm_StartingBonusChoices[4], decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_e", decimal_value_text, io_GameIniPath);
	itoa(cm_StartingBonusChoices[5], decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_f", decimal_value_text, io_GameIniPath);
	itoa(cm_StartingBonusChoices[6], decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_g", decimal_value_text, io_GameIniPath);
}

/* ADDRESS: GOLDDETL 0x005c3200 */
/* ADDRESS: GOLDTL 0x005e1ca0 */
/* ADDRESS: GOLD 0x005d5790 */
/* ADDRESS: GOLDDE 0x005d5640 */
void io_LoadIniSettings(void)
{
	unsigned char resolution_index;
	unsigned int resolution_pair_offset;
	unsigned int percentage;
	d3_OptTextureScale = GetPrivateProfileIntA("Gfx", "texture_scale", 0, io_GameIniPath);
	d3_GfxDetails = GetPrivateProfileIntA("Gfx", "details", 0, io_GameIniPath);
	d3_OptLodHandling = GetPrivateProfileIntA("Gfx", "lod_handling", 0, io_GameIniPath);
	d3_OptShadowDetail = GetPrivateProfileIntA("Gfx", "shadow_detail", 0, io_GameIniPath);
	d3_OptFloorMipmapping = GetPrivateProfileIntA("Gfx", "floor_mipmapping", 0, io_GameIniPath);
	d3_OptCameraLimits = GetPrivateProfileIntA("Gfx", "camera_limits", 0, io_GameIniPath);
	d3_TerrainDetailSetting = GetPrivateProfileIntA("Gfx", "floor_lod", 0, io_GameIniPath);
	d3_OptCharacterDetail = GetPrivateProfileIntA("Gfx", "character_detail", 1, io_GameIniPath);
	*(unsigned char*) &d3_FogDensitySetting = GetPrivateProfileIntA("Gfx", "fog_plane", 0, io_GameIniPath);
	percentage = GetPrivateProfileIntA("Gfx", "brightness_r", 0, io_GameIniPath);
	io_OptGfxOffsetChannels[1] = GetPrivateProfileIntA(
									 "Gfx",
									 (io_OptGfxOffsetChannels[0] = percentage * 0.01f, "brightness_g"),
									 0,
									 io_GameIniPath
								 ) *
								 0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "brightness_b", 0, io_GameIniPath);
	io_OptGfxOffsetChannels[2] = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "brightness_a", 0x32, io_GameIniPath);
	io_OptGfxOffsetMaster = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "contrast_r", 100, io_GameIniPath);
	io_OptGfxScaleChannels[0] = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "contrast_g", 100, io_GameIniPath);
	io_OptGfxScaleChannels[1] = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "contrast_b", 100, io_GameIniPath);
	io_OptGfxScaleChannels[2] = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "contrast_a", 100, io_GameIniPath);
	io_OptGfxScaleMaster = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "gamma_r", 100, io_GameIniPath);
	io_OptGfxGammaChannels[0] = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "gamma_g", 100, io_GameIniPath);
	io_OptGfxGammaChannels[2] =
		GetPrivateProfileIntA("Gfx", (io_OptGfxGammaChannels[1] = percentage * 0.01f, "gamma_b"), 100, io_GameIniPath) *
		0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "gamma_a", 100, io_GameIniPath);
	io_OptGfxPreset =
		GetPrivateProfileIntA("Gfx", (io_OptGfxGammaMaster = percentage * 0.01f, "gfx_set"), 0, io_GameIniPath);
	resolution_index = GetPrivateProfileIntA("Gfx", "cur_res", 0, io_GameIniPath);
	main_ResolutionIndex = resolution_index;
	resolution_pair_offset = (*(unsigned int*) &main_ResolutionIndex & 255) * 8;
	main_ScreenWidth = *(unsigned int*) ((char*) main_ScreenSizes + resolution_pair_offset);
	main_ScreenHeight = *(unsigned int*) (((char*) main_ScreenSizes + 4) + resolution_pair_offset);
	msx_AudioVolumeSettings[0] = GetPrivateProfileIntA("Sound", "master_vol", 0, io_GameIniPath);
	msx_AudioVolumeSettings[1] = GetPrivateProfileIntA("Sound", "sfx_vol", 0, io_GameIniPath);
	msx_AudioVolumeSettings[2] = GetPrivateProfileIntA("Sound", "msx_vol", 0, io_GameIniPath);
	msx_AudioVolumeSettings[3] = GetPrivateProfileIntA("Sound", "speech_vol", 0, io_GameIniPath);
	msx_AudioExtraSettings[0] = GetPrivateProfileIntA("Sound", "msx_freq", 0, io_GameIniPath);
	io_OptGameSpeed = GetPrivateProfileIntA("Game", "speed", 0, io_GameIniPath);
	io_OptMouseSpeed = GetPrivateProfileIntA("Game", "mouse_speed", 0, io_GameIniPath);
	io_OptCameraSpeed = GetPrivateProfileIntA("Game", "camera_speed", 0, io_GameIniPath);
	io_OptScrollSpeed = GetPrivateProfileIntA("Game", "scroll_speed", 0, io_GameIniPath);
	io_OptInvertMouse = GetPrivateProfileIntA("Game", "invert_mouse", 0, io_GameIniPath);
	io_OptNightWatchman[0] = GetPrivateProfileIntA("Game", "nachtwaechter", 1, io_GameIniPath);
	io_OptShowCursorTxt = GetPrivateProfileIntA("Game", "show_cursor_txt", 1, io_GameIniPath);
	io_OptShowGebInfo = GetPrivateProfileIntA("Game", "show_geb_info", 1, io_GameIniPath);
	io_OptInvertMouse = 0;
	GetPrivateProfileStringA("Game", "stadt", "Augsburg", io_OptCityName, 0x40, io_GameIniPath);
	d2_HistorySpeedMode = GetPrivateProfileIntA("Game", "historie", 0, io_GameIniPath);
	d2_HistoryMenuSelection = GetPrivateProfileIntA("Game", "mission", 1, io_GameIniPath);
	d2_HistorySelectedMission = GetPrivateProfileIntA("Game", "net_mission", 1, io_GameIniPath);
	io_OptPanelMode = GetPrivateProfileIntA("Game", "panel_mode", 1, io_GameIniPath);
	io_OptHelpEvents = GetPrivateProfileIntA("Game", "help_events", 1, io_GameIniPath);
	io_OptDifficultyLevel = GetPrivateProfileIntA("Game", "difficulty", 1, io_GameIniPath);
	io_OptHints = GetPrivateProfileIntA("Game", "hints", 1, io_GameIniPath);
	io_OptPanelHelp = GetPrivateProfileIntA("Game", "panel_help", 1, io_GameIniPath);
	cm_StartingBonusChoices[0] = GetPrivateProfileIntA("Game", "opponent_a", 2, io_GameIniPath);
	cm_StartingBonusChoices[1] = GetPrivateProfileIntA("Game", "opponent_b", 2, io_GameIniPath);
	cm_StartingBonusChoices[2] = GetPrivateProfileIntA("Game", "opponent_c", 2, io_GameIniPath);
	cm_StartingBonusChoices[3] = GetPrivateProfileIntA("Game", "opponent_d", 2, io_GameIniPath);
	cm_StartingBonusChoices[4] = GetPrivateProfileIntA("Game", "opponent_e", 2, io_GameIniPath);
	cm_StartingBonusChoices[5] = GetPrivateProfileIntA("Game", "opponent_f", 2, io_GameIniPath);
	cm_StartingBonusChoices[6] = GetPrivateProfileIntA("Game", "opponent_g", 2, io_GameIniPath);
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_GfxDetails (*(int*) &d3_GfxDetails)
#endif
#if defined(REBREW_GOLD)
#define d3_OptFloorMipmapping (*(Byte*) &d3_OptFloorMipmapping)
#endif
#if defined(REBREW_GOLD)
#define d3_OptCameraLimits (*(Byte*) &d3_OptCameraLimits)
#endif
#if defined(REBREW_GOLD)
#define d3_OptCharacterDetail (*(Byte*) &d3_OptCharacterDetail)
#endif
#if defined(REBREW_GOLD)
#define ch_DefaultMirrorFlag (*(Byte*) &ch_DefaultMirrorFlag)
#endif
#if defined(REBREW_GOLD)
#define d2_InteriorBuilding (*(char**) &d2_InteriorBuilding)
#endif
#if defined(REBREW_GOLD)
#define ch_CharacterSlots (*(Object * (*) [768]) ch_CharacterSlots)
#endif
#if defined(REBREW_GOLD)
#define d3_ClearAuxSlotState ((void (*)(void)) d3_ClearAuxSlotState)
#endif
#if defined(REBREW_GOLD)
#define d3_CleanupObjectAuxSlots ((void (*)(void)) d3_CleanupObjectAuxSlots)
#endif
#if defined(REBREW_GOLD)
#define ch_SetLowPolyMode ((void (*)(Byte)) ch_SetLowPolyMode)
#endif
#if defined(REBREW_GOLD)
#define d3_SetFloorTextureMode ((void (*)(Byte)) d3_SetFloorTextureMode)
#endif
#if defined(REBREW_GOLD)
#define d3_SetHighlightMode ((void (*)(Byte)) d3_SetHighlightMode)
#endif
#if !defined(REBREW_GOLD)
#define d3_GfxDetails (*(int*) &d3_GfxDetails)
#endif
#if !defined(REBREW_GOLD)
#define d3_SetCameraHeightFraction ((void (*)(int)) d3_SetCameraHeightFraction)
#endif
/* ADDRESS: GOLD 0x005d5d90 */
/* ADDRESS: GOLDDE 0x005d5c40 */
void d3_ApplyGraphicsOptions(void)
{
	Byte shadowOption;
	unsigned int oldSize;
	unsigned int shadowSize;
	unsigned int modelDetail;
	Byte shadows;
	Byte modelOption;
	int context;
	Object** slot;
	Object* object;
	Visual* visual;
	unsigned int cameraIndex;

	shadowOption = g_6f35c7;
	oldSize = d3_ShadowTextureSize;
	modelDetail = 0;
	shadows = 0;
	shadowSize = oldSize;
	if (shadowOption == 0) {
		shadows = g_6f35c7;
		ch_DefaultMirrorFlag = 1;
		shadowSize = 32;
	}
	else if (shadowOption == 1) {
		ch_DefaultMirrorFlag = shadowOption;
		shadowSize = 32;
		shadows = 1;
	}
	else if (shadowOption == 2) {
		ch_DefaultMirrorFlag = 0;
		shadowSize = 64;
		shadows = 1;
	}

	if (shadowSize != d3_ShadowTextureSize) {
		d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 64, d3_ClearAuxSlotState);
		d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 64, d3_CleanupObjectAuxSlots);
		d3_ShadowTextureSize = shadowSize;
		if (shadowSize >= d3_ShadowMaxTextureSize) {
			d3_ShadowTextureSize = d3_ShadowMaxTextureSize;
		}
		d3_InvalidateSceneRenderCache(0);
	}

	d3_UpdateSceneDetailLevel(*(int*) g_fd7c4c, 0);
	modelOption = g_6f35c6;
	if (modelOption == 0) {
		modelDetail = 2;
	}
	else if (modelOption == 1) {
		modelDetail = 4;
	}

	if (modelDetail != d3_ModelDetailMode) {
		context = d3_CurrentContextIndex;
		d3_ModelDetailMode = modelDetail;
		d3_SelectSceneContext(0, 0);
		d3_ReloadSceneResources(64, 3, 0);
		d3_SelectSceneContext(context, 0);
	}

	d3_SetTextureQuality(d3_OptFloorMipmapping, 0, (Byte) (2 - g_6f35c5), shadows, 0);

	if (d2_VisitedBuilding == 0 && d2_InteriorBuilding == 0) {
		d3_FogDistanceScale = 1.0 - (float) (d3_FogDensitySetting & 255) * 0.01;
	}

	slot = ch_CharacterSlots;
	do {
		object = *slot;
		if (object != 0 && object->universe == d3_Universes) {
			visual = object->visual;
			visual->flags ^= ((ch_DefaultMirrorFlag << 3) ^ visual->flags) & 8;
		}
		++slot;
	} while ((long) slot < (long) (ch_CharacterSlots + 768));

	ch_SetLowPolyMode(d3_OptCharacterDetail);
	cameraIndex = (unsigned int) d3_OptCameraLimits << 3;
	*(CameraPair*) &d3_CameraMinHeight = *(CameraPair*) ((char*) d3_CameraPosPresets + cameraIndex);
	*(CameraPair*) &d3_CameraMaxHeight = *(CameraPair*) ((char*) d3_CameraDirPresets + cameraIndex);

	if (gm_InWorldHud != 0) {
		d3_SetCameraHeightFraction(d3_CameraPitchFraction);
	}

	if (g_63373c != d3_OptFloorMipmapping) {
		d3_SetFloorTextureMode(d3_OptFloorMipmapping);
	}

	context = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	d3_ReleaseUnusedSceneObjects();
	if ((*(unsigned char*) &d3_GfxDetails) == 0) {
		d3_SetHighlightMode(0);
	}
	else {
		d3_SetHighlightMode(1);
	}
	d3_SelectSceneContext(context, 1);
}
#if !defined(REBREW_GOLD)
#undef d3_SetCameraHeightFraction
#endif
#if !defined(REBREW_GOLD)
#undef d3_GfxDetails
#endif
#if defined(REBREW_GOLD)
#undef d3_SetHighlightMode
#endif
#if defined(REBREW_GOLD)
#undef d3_SetFloorTextureMode
#endif
#if defined(REBREW_GOLD)
#undef ch_SetLowPolyMode
#endif
#if defined(REBREW_GOLD)
#undef d3_CleanupObjectAuxSlots
#endif
#if defined(REBREW_GOLD)
#undef d3_ClearAuxSlotState
#endif
#if defined(REBREW_GOLD)
#undef ch_CharacterSlots
#endif
#if defined(REBREW_GOLD)
#undef d2_InteriorBuilding
#endif
#if defined(REBREW_GOLD)
#undef ch_DefaultMirrorFlag
#endif
#if defined(REBREW_GOLD)
#undef d3_OptCharacterDetail
#endif
#if defined(REBREW_GOLD)
#undef d3_OptCameraLimits
#endif
#if defined(REBREW_GOLD)
#undef d3_OptFloorMipmapping
#endif
#if defined(REBREW_GOLD)
#undef d3_GfxDetails
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_GfxDetails (*(int*) &d3_GfxDetails)
#endif
#if defined(REBREW_GOLD)
#define d3_OptFloorMipmapping (*(Byte*) &d3_OptFloorMipmapping)
#endif
#if defined(REBREW_GOLD)
#define d3_OptCameraLimits (*(Byte*) &d3_OptCameraLimits)
#endif
#if defined(REBREW_GOLD)
#define d3_OptCharacterDetail (*(Byte*) &d3_OptCharacterDetail)
#endif
#if defined(REBREW_GOLD)
#define ch_DefaultMirrorFlag (*(Byte*) &ch_DefaultMirrorFlag)
#endif
#if defined(REBREW_GOLD)
#define d2_InteriorBuilding (*(char**) &d2_InteriorBuilding)
#endif
#if defined(REBREW_GOLD)
#define ch_CharacterSlots (*(Object * (*) [768]) ch_CharacterSlots)
#endif
#if defined(REBREW_GOLD)
#define ch_SetLowPolyMode ((void (*)(Byte)) ch_SetLowPolyMode)
#endif
#if defined(REBREW_GOLD)
#define d3_SetHighlightMode ((void (*)(Byte)) d3_SetHighlightMode)
#endif
#if !defined(REBREW_GOLD)
#define d3_GfxDetails (*(int*) &d3_GfxDetails)
#endif
#if !defined(REBREW_GOLD)
#define d3_SetCameraHeightFraction ((void (*)(int)) d3_SetCameraHeightFraction)
#endif
/* ADDRESS: GOLDDETL 0x005c3800 */
void d3_ApplyGraphicsOptions(void)
{
	unsigned char hi;
	float c[3];
	float b[3];
	float a[3];
	int depth;
	int width;
	int saved;
	int i;
	float s;

	depth = 0;
	width = (*(int*) &d3_ShadowTextureSize);
	hi = 0;
	if (d3_OptShadowDetail == 0) {
		hi = d3_OptShadowDetail;
		ch_DefaultMirrorFlag = 1;
		width = 0x20;
	}
	else if (d3_OptShadowDetail == 1) {
		ch_DefaultMirrorFlag = d3_OptShadowDetail;
		width = 0x20;
		hi = 1;
	}
	else if (d3_OptShadowDetail == 2) {
		ch_DefaultMirrorFlag = 0;
		width = 0x40;
		hi = 1;
	}
	d3_UpdateSceneDetailLevel(rd_SupermapSceneSource, 0);
	if (d3_OptLodHandling == 0) {
		depth = 2;
	}
	else if (d3_OptLodHandling == 1) {
		depth = 4;
	}
	if (depth != d3_ModelDetailMode) {
		saved = d3_CurrentContextIndex;
		d3_ModelDetailMode = depth;
		d3_SelectSceneContext(0, 0);
		d3_ReloadSceneResources(0x40, 3, 0);
		d3_SelectSceneContext(saved, 0);
	}
	d3_ConfigureSceneRenderQuality(d3_OptFloorMipmapping, 0, 2 - d3_OptTextureScale, hi * width, 0);
	if ((*(int*) &d2_VisitedBuilding) == 0 && (*(int*) &d2_InteriorBuilding) == 0) {
		d3_FogDistanceScale = (1.0 - (d3_FogDensitySetting & 0xff) * 0.01);
	}
	for (i = 0; i < 768; i++) {
		if (((Node**) ch_CharacterSlots)[i] != 0 && ((Node**) ch_CharacterSlots)[i]->owner == &(*d3_Universes)) {
			((Node**) ch_CharacterSlots)[i]->flags->mirror = ch_DefaultMirrorFlag;
		}
	}
	ch_SetLowPolyMode(d3_OptCharacterDetail);
	(*(CameraPreset*) &d3_CameraMinHeight) = d3_CameraPosPresets[d3_OptCameraLimits];
	(*(CameraPreset*) &d3_CameraMaxHeight) = d3_CameraDirPresets[d3_OptCameraLimits];
	if ((*(unsigned char*) &gm_InWorldHud)) {
		d3_SetCameraHeightFraction((*(int*) &d3_CameraPitchFraction));
	}
	if (d3_FloorMipmapEnabled != d3_OptFloorMipmapping) {
		d3_SetFloorMipmapping(d3_OptFloorMipmapping);
	}
	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	d3_ReleaseUnusedSceneObjects();
	if ((*(unsigned char*) &d3_GfxDetails) == 0) {
		d3_SetHighlightMode(0);
	}
	else {
		d3_SetHighlightMode(1);
	}
	d3_SelectSceneContext(saved, 1);
	s = (io_OptGfxOffsetMaster + 0.5f) * 0.5f;
	for (i = 0; i < 3; i++) {
		a[i] = s + io_OptGfxOffsetChannels[i] - 0.5f;
		b[i] = io_OptGfxScaleMaster * io_OptGfxScaleChannels[i];
		c[i] = io_OptGfxGammaMaster * io_OptGfxGammaChannels[i];
	}
	d3_SetGammaParams(a, b, c);
}
#if !defined(REBREW_GOLD)
#undef d3_SetCameraHeightFraction
#endif
#if !defined(REBREW_GOLD)
#undef d3_GfxDetails
#endif
#if defined(REBREW_GOLD)
#undef d3_SetHighlightMode
#endif
#if defined(REBREW_GOLD)
#undef ch_SetLowPolyMode
#endif
#if defined(REBREW_GOLD)
#undef ch_CharacterSlots
#endif
#if defined(REBREW_GOLD)
#undef d2_InteriorBuilding
#endif
#if defined(REBREW_GOLD)
#undef ch_DefaultMirrorFlag
#endif
#if defined(REBREW_GOLD)
#undef d3_OptCharacterDetail
#endif
#if defined(REBREW_GOLD)
#undef d3_OptCameraLimits
#endif
#if defined(REBREW_GOLD)
#undef d3_OptFloorMipmapping
#endif
#if defined(REBREW_GOLD)
#undef d3_GfxDetails
#endif

#endif
/* ADDRESS: GOLDDETL 0x005c3a70 */
/* ADDRESS: GOLDDE 0x005d5e90 */
void gm_ApplyGameSettings(void)
{
	io_SwapMouseButtonsFlag = 0;
	if (gm_ClientModeFlags & 4) {
		ch_GameWalkSpeedScale = ((((unsigned int) cm_GameSpeedIndex) * 0.25 + 0.5) * 0.8);
	}
	else {
		ch_GameWalkSpeedScale = (io_OptGameSpeed * 0.00625f + 0.25);
	}
	io_SetMouseSensitivity(io_OptMouseSpeed - 0x40);
	d3_CameraAnimDuration = 100 - ((*(int*) &io_OptCameraSpeed) & 0xff);
}

/* ADDRESS: GOLDDETL 0x005c3af0 */
/* ADDRESS: GOLD 0x005d6060 */
/* ADDRESS: GOLDTL 0x005e2590 */
/* ADDRESS: GOLDDE 0x005d5f10 */
void msx_ApplyAudioSettings(void)
{
	float master_volume_scale;

	master_volume_scale = RED((*(unsigned long*) msx_AudioVolumeSettings)) * (1.0f / 127.0f);
	sb_SetMasterVolume((int) (GREEN((*(unsigned long*) msx_AudioVolumeSettings)) * master_volume_scale));
	SetMasterVolume((BLUE((*(unsigned long*) msx_AudioVolumeSettings)) * master_volume_scale));
	msx_SetAmbientVolume((GREEN((*(unsigned long*) msx_AudioVolumeSettings)) * master_volume_scale));
	d3snd_VoiceVolumeScale = ALPHA((*(unsigned long*) msx_AudioVolumeSettings)) * (1.0f / 127.0f);
	msx_MusicFrequency = RED((*(unsigned long*) msx_AudioExtraSettings)) * 0.25f;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void main_ApplyAllSettings(void)
{
	d3_ApplyGraphicsOptions();
	msx_ApplyAudioSettings();
	gm_ApplyGameSettings();
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x005e2660 */
/* ADDRESS: GOLDDETL 0x005c3bb0 */
void d2_RunAdvancedGfxOptionsDialog(void)
{
	int i, flags, dialog, accepted, okBtn, cancelBtn, selection[4];
	int a[4], b[4], c[4];
	float x[3], y[3], z[3];
	accepted = 0;
	flags = main_LoopFlags & ~0x2000;
	dialog = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "menu\\options_advance_gfx");
	d2_UpdateViewportCenter(flags);
	d2_PositionFormWindows(dialog, 1);
	d2_CenterForm(dialog, 2);
	d2_SetForm(dialog, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dialog, 2);
	io_AppendText("$Z$[");
	io_AppendText((char*) 0x3fe0);
	io_AppendText("$]");
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dialog, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, selection, 2, txt_TextEntries[0x1ca2], txt_TextEntries[0x1ca3]);
	okBtn = selection[0];
	cancelBtn = selection[1];
	a[0] = d2_GetWindowListItem(dialog, 1, 0);
	a[1] = d2_GetWindowListItem(dialog, 1, 1);
	a[2] = d2_GetWindowListItem(dialog, 1, 2);
	a[3] = d2_GetWindowListItem(dialog, 1, 9);
	b[0] = d2_GetWindowListItem(dialog, 1, 3);
	b[1] = d2_GetWindowListItem(dialog, 1, 4);
	b[2] = d2_GetWindowListItem(dialog, 1, 5);
	b[3] = d2_GetWindowListItem(dialog, 1, 10);
	c[0] = d2_GetWindowListItem(dialog, 1, 6);
	c[1] = d2_GetWindowListItem(dialog, 1, 7);
	c[2] = d2_GetWindowListItem(dialog, 1, 8);
	c[3] = d2_GetWindowListItem(dialog, 1, 11);
	for (i = 0; i < 3; i++) {
		d2_SetElementValue(a[i], -50, 50, (int) (GFX_ADV_OFFSET_CHANNELS[i] * 100.0f));
		d2_SetValueGaugeFlags(a[i], 0x82);
		d2_SetValueGaugeLabel(a[i], txt_TextEntries[0x3fe5 + i]);
		d2_SetElementValue(b[i], 0, 200, (int) (GFX_ADV_SCALE_CHANNELS[i] * 100.0f));
		d2_SetValueGaugeFlags(b[i], 0x82);
		d2_SetValueGaugeLabel(b[i], txt_TextEntries[0x3fe5 + i]);
		d2_SetElementValue(c[i], 50, 600, (int) (GFX_ADV_GAMMA_CHANNELS[i] * 100.0f));
		d2_SetValueGaugeFlags(c[i], 0x82);
		d2_SetValueGaugeLabel(c[i], txt_TextEntries[0x3fe5 + i]);
	}
	d2_SetElementValue(a[3], 0, 100, (int) (GFX_ADV_OFFSET_MASTER * 100.0f));
	d2_SetElementValue(b[3], 0, 150, (int) (GFX_ADV_SCALE_MASTER * 100.0f));
	d2_SetElementValue(c[3], 0, 150, (int) (GFX_ADV_GAMMA_MASTER * 100.0f));
	while (main_RunFrameLoop((void*) d2_RunAdvancedGfxOptionsDialog, flags)) {
		if (io_RightButtonReleased || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == okBtn) {
				accepted = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == cancelBtn) {
				d2_DialogCloseRequested = 1;
			}
		}
		if (io_LeftButtonHeld) {
			for (i = 0; i < 3; i++) {
				x[i] = (float) (((int (*)(int)) d2_GetControlValue)(a[i]) + 50) *
						   ((float) ((int (*)(int)) d2_GetControlValue)(a[3]) + 50.0f) * 0.0001f -
					   0.5f;
				y[i] = (float) ((int (*)(int)) d2_GetControlValue)(b[i]) *
					   (float) ((int (*)(int)) d2_GetControlValue)(b[3]) * 0.0001f;
				z[i] = (float) ((int (*)(int)) d2_GetControlValue)(c[i]) *
					   (float) ((int (*)(int)) d2_GetControlValue)(c[3]) * 0.0001f;
			}
			d3_SetGammaParams(x, y, z);
		}
	}
	if (accepted) {
		for (i = 0; i < 3; i++) {
			GFX_ADV_OFFSET_CHANNELS[i] = ((int (*)(int)) d2_GetControlValue)(a[i]) * 0.01f;
			GFX_ADV_SCALE_CHANNELS[i] = ((int (*)(int)) d2_GetControlValue)(b[i]) * 0.01f;
			GFX_ADV_GAMMA_CHANNELS[i] = ((int (*)(int)) d2_GetControlValue)(c[i]) * 0.01f;
		}
		GFX_ADV_OFFSET_MASTER = ((int (*)(int)) d2_GetControlValue)(a[3]) * 0.01f;
		GFX_ADV_SCALE_MASTER = ((int (*)(int)) d2_GetControlValue)(b[3]) * 0.01f;
		GFX_ADV_GAMMA_MASTER = ((int (*)(int)) d2_GetControlValue)(c[3]) * 0.01f;
		io_SaveIniSettings();
	}
	d3_ApplyGraphicsOptions();
	d2_DestroyForm(dialog);
}

#endif
#if !defined(REBREW_GOLD)
#define d2_SetValueGaugeLabel ((void (*)(int, int)) d2_SetValueGaugeLabel)
#endif
#define d3_GfxDetails (*(char (*)[1]) & d3_GfxDetails)
/* ADDRESS: GOLDTL 0x005e2b60 */
/* ADDRESS: GOLDDETL 0x005c40b0 */
/* ADDRESS: GOLD 0x005d6120 */
/* ADDRESS: GOLDDE 0x005d5fd0 */
void d2_ShowGraphicsOptions(void)
{
	int apply_settings, button_ids[4];
	unsigned char selected_resolution_index, fog_slider_value;
	unsigned int dialog_id, detail_control, texture_detail_control, terrain_detail_control, floor_mipmap_control,
		lod_control, shadow_quality_control, fog_control, camera_limits_control, frame_flags_or_resolution,
		resolution_control;
	int max_resolution_index, accept_button_id, cancel_button_id, clicked_control_id;
#if !defined(REBREW_GOLD)
	int advanced_button_id;
#endif
	apply_settings = 0;
	frame_flags_or_resolution = *(unsigned int*) GFX_OPTIONS_FRAME_FLAGS & ~0x2000;
	dialog_id = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "menu\\options_gfx");
	d2_UpdateViewportCenter(frame_flags_or_resolution);
	d2_PositionFormWindows(dialog_id, 1);
	d2_CenterForm(dialog_id, 2);
	d2_SetForm(dialog_id, 0);
	d2_InitWindowBounds(*(unsigned int*) GFX_OPTIONS_WINDOW_ID);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dialog_id, 2);
	io_AppendText((char*) 0x1c5a);
	d2_SetForm(dialog_id, 1);
	resolution_control = d2_GetWindowListItem(dialog_id, 1, 0);
	detail_control = d2_GetWindowListItem(dialog_id, 1, 1);
	texture_detail_control = d2_GetWindowListItem(dialog_id, 1, 2);
	terrain_detail_control = d2_GetWindowListItem(dialog_id, 1, 3);
	floor_mipmap_control = d2_GetWindowListItem(dialog_id, 1, 4);
	lod_control = d2_GetWindowListItem(dialog_id, 1, 5);
	if (GFX_OPTIONS_HIDE_CONTROL3) {
		d2_SetSlotVisibility(terrain_detail_control, 0);
	}
	shadow_quality_control = d2_GetWindowListItem(dialog_id, 1, 6);
	fog_control = d2_GetWindowListItem(dialog_id, 1, 7);
	camera_limits_control = d2_GetWindowListItem(dialog_id, 1, 8);
#if defined(REBREW_GOLD)
	if (dd_HasMode1024x768) {
		max_resolution_index = 1;
	}
	if (dd_HasMode1152x864) {
		max_resolution_index = 2;
	}
#else
	max_resolution_index = GFX_OPTIONS_RESOLUTION_LIMIT;
#endif
	d2_SetElementValue(resolution_control, 0, max_resolution_index, *(unsigned int*) &main_ResolutionIndex & 0xff);
	d2_SetValueGaugeFlags(resolution_control, 0x82);
	d2_SetValueGaugeLabel(resolution_control, *(unsigned int*) GFX_OPTIONS_RESOLUTION_LABEL);
	d2_SetValueGaugeStepLabels(
		resolution_control,
		3,
		*(unsigned int*) GFX_OPTIONS_RESOLUTION_STEP0,
		*(unsigned int*) GFX_OPTIONS_RESOLUTION_STEP1,
		*(unsigned int*) GFX_OPTIONS_RESOLUTION_STEP2
	);
	d2_SetElementValue(detail_control, 0, 2, *(unsigned int*) d3_GfxDetails & 0xff);
	d2_SetValueGaugeFlags(detail_control, 0x82);
	d2_SetValueGaugeLabel(detail_control, *(unsigned int*) GFX_OPTIONS_SCENE_DETAIL_LABEL);
	d2_SetValueGaugeStepLabels(
		detail_control,
		3,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP0,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP1,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP2
	);
	d2_SetElementValue(texture_detail_control, 0, 2, *(unsigned int*) d3_GfxDetails >> 8 & 0xff);
	d2_SetValueGaugeFlags(texture_detail_control, 0x82);
	d2_SetValueGaugeLabel(texture_detail_control, *(unsigned int*) GFX_OPTIONS_TEXTURE_DETAIL_LABEL);
	d2_SetValueGaugeStepLabels(
		texture_detail_control,
		3,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP0,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP1,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP2
	);
	d2_SetElementValue(terrain_detail_control, 0, 2, *(unsigned char*) GFX_OPTIONS_TERRAIN_DETAIL_SETTING);
	d2_SetValueGaugeFlags(terrain_detail_control, 0x82);
	d2_SetValueGaugeLabel(terrain_detail_control, *(unsigned int*) GFX_OPTIONS_TERRAIN_DETAIL_LABEL);
	d2_SetValueGaugeStepLabels(
		terrain_detail_control,
		3,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP0,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP1,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP2
	);
	d2_SetElementValue(floor_mipmap_control, 0, 1, *(unsigned int*) GFX_OPTIONS_FLOOR_MIPMAP_SETTING & 0xff);
	d2_SetValueGaugeFlags(floor_mipmap_control, 0x82);
	d2_SetValueGaugeLabel(floor_mipmap_control, *(unsigned int*) GFX_OPTIONS_FLOOR_MIPMAP_LABEL);
	d2_SetValueGaugeStepLabels(
		floor_mipmap_control,
		2,
		*(unsigned int*) GFX_OPTIONS_TOGGLE_STEP0,
		*(unsigned int*) GFX_OPTIONS_TOGGLE_STEP1
	);
	d2_SetElementValue(lod_control, 0, 1, *(unsigned char*) GFX_OPTIONS_LOD_SETTING);
	d2_SetValueGaugeFlags(lod_control, 0x82);
	d2_SetValueGaugeLabel(lod_control, *(unsigned int*) GFX_OPTIONS_LOD_LABEL);
	d2_SetValueGaugeStepLabels(
		lod_control,
		2,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP0,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP2
	);
	d2_SetElementValue(shadow_quality_control, 0, 2, *(unsigned int*) d3_GfxDetails >> 0x18);
	d2_SetValueGaugeFlags(shadow_quality_control, 0x82);
	d2_SetValueGaugeLabel(shadow_quality_control, *(unsigned int*) GFX_OPTIONS_SHADOW_QUALITY_LABEL);
	d2_SetValueGaugeStepLabels(
		shadow_quality_control,
		3,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP0,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP1,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP2
	);
	d2_SetElementValue(fog_control, 0x32, 100, 100 - (*(unsigned int*) GFX_OPTIONS_FOG_SETTING & 0xff));
	d2_SetValueGaugeFlags(fog_control, 0x882);
	d2_SetValueGaugeLabel(fog_control, *(unsigned int*) GFX_OPTIONS_FOG_LABEL);
	d2_SetElementValue(camera_limits_control, 0, 2, *(unsigned int*) GFX_OPTIONS_FLOOR_MIPMAP_SETTING >> 8 & 0xff);
	d2_SetValueGaugeFlags(camera_limits_control, 0x82);
	d2_SetValueGaugeLabel(camera_limits_control, *(unsigned int*) GFX_OPTIONS_CAMERA_LIMITS_LABEL);
	d2_SetValueGaugeStepLabels(
		camera_limits_control,
		3,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP0,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP1,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP2
	);
	if (*(unsigned char*) GFX_OPTIONS_RESOLUTION_LOCK) {
		d2_SetSlotVisibility(resolution_control, 0);
	}
	d2_SetForm(dialog_id, 3);
#if defined(REBREW_GOLD)
	d2_CreateButtonRow(
		*(unsigned int*) GFX_OPTIONS_WINDOW_ID,
		0,
		&button_ids[0],
		2,
		*(unsigned int*) GFX_OPTIONS_ACCEPT_TEXT,
		*(unsigned int*) GFX_OPTIONS_CANCEL_TEXT
	);
#else
	d2_CreateButtonRow(
		*(unsigned int*) GFX_OPTIONS_WINDOW_ID,
		0,
		&button_ids[0],
		3,
		*(unsigned int*) GFX_OPTIONS_ACCEPT_TEXT,
		*(unsigned int*) GFX_OPTIONS_CANCEL_TEXT,
		(char*) GFX_OPTIONS_ADVANCED_TEXT
	);
#endif
#if !defined(REBREW_GOLD)
	advanced_button_id = button_ids[2];
#endif
	accept_button_id = button_ids[0];
	cancel_button_id = button_ids[1];
	if (main_RunFrameLoop((void*) d2_ShowGraphicsOptions, frame_flags_or_resolution)) {
		do {
			if ((*(unsigned int*) GFX_OPTIONS_CLOSE_INPUT) || (*(unsigned char*) GFX_OPTIONS_CLOSE_KEY == 1)) {
				*(unsigned int*) GFX_OPTIONS_CLOSE_STATE = 1;
			}
			if (d2_DialogButtonAction != -1) {
				clicked_control_id = *(int*) GFX_OPTIONS_SELECTED_ACTION;
				if (clicked_control_id == accept_button_id) {
					apply_settings = 1;
					*(unsigned int*) GFX_OPTIONS_CLOSE_STATE = 1;
				}
				else if (clicked_control_id == cancel_button_id) {
					*(unsigned int*) GFX_OPTIONS_CLOSE_STATE = 1;
				}
#if !defined(REBREW_GOLD)
				else if (clicked_control_id == advanced_button_id) {
					d2_SetFormVisibility(dialog_id, 0);
					d2_RunAdvancedGfxOptionsDialog();
					d2_SetFormVisibility(dialog_id, 1);
					d2_SetSlotVisibility(terrain_detail_control, 0);
					if (*(unsigned char*) GFX_OPTIONS_RESOLUTION_LOCK) {
						d2_SetSlotVisibility(resolution_control, 0);
					}
				}
#endif
			}
		} while (main_RunFrameLoop((void*) d2_ShowGraphicsOptions, frame_flags_or_resolution));
		if (apply_settings) {
			*(unsigned char*) d3_GfxDetails = ((int (*)(int)) d2_GetControlValue)(detail_control);
			*(unsigned char*) GFX_OPTIONS_TEXTURE_DETAIL_SETTING =
				((int (*)(int)) d2_GetControlValue)(texture_detail_control);
			*(unsigned char*) GFX_OPTIONS_LOD_SETTING = ((int (*)(int)) d2_GetControlValue)(lod_control);
			*(unsigned char*) GFX_OPTIONS_SHADOW_QUALITY_SETTING =
				((int (*)(int)) d2_GetControlValue)(shadow_quality_control);
			*(unsigned char*) GFX_OPTIONS_FLOOR_MIPMAP_SETTING =
				((int (*)(int)) d2_GetControlValue)(floor_mipmap_control);
			*(unsigned char*) GFX_OPTIONS_CAMERA_LIMITS_SETTING =
				((int (*)(int)) d2_GetControlValue)(camera_limits_control);
			*(unsigned char*) GFX_OPTIONS_TERRAIN_DETAIL_SETTING =
				((int (*)(int)) d2_GetControlValue)(terrain_detail_control);
			fog_slider_value = ((int (*)(int)) d2_GetControlValue)(fog_control);
			*(unsigned char*) GFX_OPTIONS_FOG_SETTING = 100 - fog_slider_value;
			io_SaveIniSettings();
			d3_ApplyGraphicsOptions();
		}
	}
	if ((((int (*)(int)) d2_GetControlValue)(resolution_control) != (*(unsigned int*) &main_ResolutionIndex & 0xff)) &&
		(apply_settings)) {
		selected_resolution_index = ((int (*)(int)) d2_GetControlValue)(resolution_control);
		main_ResolutionIndex = selected_resolution_index;
		io_SaveIniSettings();
		*(unsigned int*) GFX_OPTIONS_RESET_STATE = 0;
		*(unsigned int*) GFX_OPTIONS_RELOAD_STATE = 1;
		*(unsigned int*) GFX_OPTIONS_APPLY_STATE = 1;
		io_LoadIniSettings();
	}
	d2_DestroyForm(dialog_id);
}
#undef d3_GfxDetails
#if !defined(REBREW_GOLD)
#undef d2_SetValueGaugeLabel
#endif

#if !defined(REBREW_GOLD)
#define d2_SetValueGaugeLabel ((void (*)(int, int)) d2_SetValueGaugeLabel)
#endif
/* ADDRESS: GOLDDETL 0x005c46a0 */
/* ADDRESS: GOLDDE 0x005d6580 */
void d2_ShowSoundOptions(void)
{
	int s2;
	int s0;
	int s3;
	float master;
	int playing;
	int changed;
	int ok;
	int cancel;
	float sfx;
	float music;
	int btn[2];
	int dlg;
	int wait;
	int s1;
	int s4;

	changed = 0;
	playing = 0;
	wait = main_LoopFlags & ~0x2000;
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "menu\\options_sfx");
	d2_UpdateViewportCenter(wait);
	d2_PositionFormWindows(dlg, 1);
	d2_CenterForm(dlg, 2);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) (0x1c5b));
	d2_SetForm(dlg, 1);
	s0 = d2_GetWindowListItem(dlg, 1, 0);
	s1 = d2_GetWindowListItem(dlg, 1, 1);
	s2 = d2_GetWindowListItem(dlg, 1, 2);
	s3 = d2_GetWindowListItem(dlg, 1, 3);
	s4 = d2_GetWindowListItem(dlg, 1, 4);
	d2_SetElementValue(s0, 0, 0x7f, msx_AudioVolumeSettings[0]);
	d2_SetValueGaugeFlags(s0, 0x882);
	d2_SetValueGaugeLabel(s0, (int) txt_TextEntries[SOUND_TEXT_MASTER_VOLUME]);
	d2_SetElementValue(s1, 0, 0x7f, msx_AudioVolumeSettings[1]);
	d2_SetValueGaugeFlags(s1, 0x882);
	d2_SetValueGaugeLabel(s1, (int) txt_TextEntries[SOUND_TEXT_MUSIC_VOLUME]);
	d2_SetElementValue(s2, 0, 0x7f, msx_AudioVolumeSettings[2]);
	d2_SetValueGaugeFlags(s2, 0x882);
	d2_SetValueGaugeLabel(s2, (int) txt_TextEntries[SOUND_TEXT_EFFECT_VOLUME]);
	d2_SetElementValue(s3, 0, 0x7f, msx_AudioVolumeSettings[3]);
	d2_SetValueGaugeFlags(s3, 0x882);
	d2_SetValueGaugeLabel(s3, (int) txt_TextEntries[SOUND_TEXT_VOICE_VOLUME]);
	d2_SetElementValue(s4, 0, 4, msx_AudioExtraSettings[0]);
	d2_SetValueGaugeFlags(s4, 0x82);
	d2_SetValueGaugeLabel(s4, (int) txt_TextEntries[SOUND_TEXT_MUSIC_FREQUENCY]);
	d2_SetValueGaugeStepLabels(
		s4,
		5,
		(int) txt_TextEntries[SOUND_TEXT_FIRST_FREQUENCY_STEP],
		(int) txt_TextEntries[SOUND_TEXT_FIRST_FREQUENCY_STEP + 1],
		(int) txt_TextEntries[SOUND_TEXT_FIRST_FREQUENCY_STEP + 2],
		(int) txt_TextEntries[SOUND_TEXT_FIRST_FREQUENCY_STEP + 3],
		(int) txt_TextEntries[SOUND_TEXT_FIRST_FREQUENCY_STEP + 4]
	);
	d2_SetForm(dlg, 3);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		btn,
		2,
		(int) txt_TextEntries[SOUND_TEXT_OK],
		(int) txt_TextEntries[SOUND_TEXT_CANCEL]
	);
	ok = btn[0];
	cancel = btn[1];
	while (main_RunFrameLoop((void*) d2_ShowSoundOptions, wait) != 0) {
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				changed = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
		if (io_LeftButtonHeld != 0 && (d2_CurrentElementId == s0 || d2_CurrentElementId == s1 ||
									   d2_CurrentElementId == s2 || d2_CurrentElementId == s3)) {
			master = ((int (*)(int)) d2_GetControlValue)(s0) * 0.01f;
			music = (((int (*)(int)) d2_GetControlValue)(s1));
			sfx = (((int (*)(int)) d2_GetControlValue)(s2));
			sb_SetMasterVolume((int) (music * master));
			SetMasterVolume((sfx * master));
			if (d2_CurrentElementId == s1 && playing == 0) {
				playing = sb_PlayVoice(d3snd_SystemSampleBank, "NeuesUpgrade_s", 1, 0x3f, 0x7f, 0, 0);
			}
		}
	}
	if (changed) {
		msx_AudioVolumeSettings[0] = ((int (*)(int)) d2_GetControlValue)(s0);
		msx_AudioVolumeSettings[1] = ((int (*)(int)) d2_GetControlValue)(s1);
		msx_AudioVolumeSettings[2] = ((int (*)(int)) d2_GetControlValue)(s2);
		msx_AudioVolumeSettings[3] = ((int (*)(int)) d2_GetControlValue)(s3);
		msx_AudioExtraSettings[0] = ((int (*)(int)) d2_GetControlValue)(s4);
		io_SaveIniSettings();
		msx_ApplyAudioSettings();
	}
	d2_DestroyForm(dlg);
}
#if !defined(REBREW_GOLD)
#undef d2_SetValueGaugeLabel
#endif

#if !defined(REBREW_GOLD)
#define d2_SetValueGaugeLabel ((void (*)(int, int)) d2_SetValueGaugeLabel)
#endif
/* ADDRESS: GOLDTL 0x005e3520 */
/* ADDRESS: GOLD 0x005d6aa0 */
/* ADDRESS: GOLDDETL 0x005c4a70 */
/* ADDRESS: GOLDDE 0x005d6950 */
void d2_ShowGameOptions(void)
{
	int apply_settings, accept_button_id, cancel_button_id, button_ids[2];
	unsigned int dialog_id, game_speed_control, mouse_speed_control, scroll_speed_control, camera_speed_control,
		invert_mouse_control, cursor_text_control, building_info_control, panel_mode_control, help_events_control,
		hints_control, panel_help_control, clicked_control_id, frame_flags_or_panel_mode;
	apply_settings = 0;
	frame_flags_or_panel_mode = *(unsigned int*) &main_LoopFlags & ~0x2000;
	dialog_id = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "menu\\options_game");
	d2_UpdateViewportCenter(frame_flags_or_panel_mode);
	d2_PositionFormWindows(dialog_id, 1);
	d2_CenterForm(dialog_id, 2);
	d2_SetForm(dialog_id, 0);
	d2_InitWindowBounds(*(unsigned int*) &d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dialog_id, 2);
	io_AppendText((char*) 0x1c59);
	d2_SetForm(dialog_id, 1);
	game_speed_control = d2_GetWindowListItem(dialog_id, 1, 0);
	mouse_speed_control = d2_GetWindowListItem(dialog_id, 1, 1);
	scroll_speed_control = d2_GetWindowListItem(dialog_id, 1, 2);
	camera_speed_control = d2_GetWindowListItem(dialog_id, 1, 3);
	invert_mouse_control = d2_GetWindowListItem(dialog_id, 1, 4);
	cursor_text_control = d2_GetWindowListItem(dialog_id, 1, 5);
	building_info_control = d2_GetWindowListItem(dialog_id, 1, 6);
	panel_mode_control = d2_GetWindowListItem(dialog_id, 1, 9);
	help_events_control = d2_GetWindowListItem(dialog_id, 1, 10);
	hints_control = d2_GetWindowListItem(dialog_id, 1, 0xb);
	panel_help_control = d2_GetWindowListItem(dialog_id, 1, 0xc);
	d2_SetElementValue(game_speed_control, 0, 0xa0, io_OptGameSpeed);
	d2_SetValueGaugeFlags(game_speed_control, 0x882);
	d2_SetValueGaugeLabel(game_speed_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x80));
	d2_SetElementValue(mouse_speed_control, 0, 500, io_OptMouseSpeed);
	d2_SetValueGaugeFlags(mouse_speed_control, 0x882);
	d2_SetValueGaugeLabel(mouse_speed_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x84));
	d2_SetElementValue(scroll_speed_control, 0, 100, io_OptScrollSpeed);
	d2_SetValueGaugeFlags(scroll_speed_control, 0x882);
	d2_SetValueGaugeLabel(scroll_speed_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x88));
	d2_SetElementValue(camera_speed_control, 0, 100, *(unsigned int*) &io_OptCameraSpeed & 0xff);
	d2_SetValueGaugeFlags(camera_speed_control, 0x882);
	d2_SetValueGaugeLabel(camera_speed_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x8c));
	d2_SetElementValue(invert_mouse_control, 0, 1, *(unsigned int*) &io_OptInvertMouse & 0xff);
	d2_SetValueGaugeFlags(invert_mouse_control, 0x82);
	d2_SetValueGaugeLabel(invert_mouse_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x90));
	d2_SetValueGaugeStepLabels(
		invert_mouse_control,
		2,
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x14),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x18)
	);
	d2_SetSlotVisibility(invert_mouse_control, 0);
	d2_SetElementValue(cursor_text_control, 0, 1, io_OptShowCursorTxt);
	d2_SetValueGaugeFlags(cursor_text_control, 0x82);
	d2_SetValueGaugeLabel(cursor_text_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x94));
	d2_SetValueGaugeStepLabels(
		cursor_text_control,
		2,
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x14),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x18)
	);
	d2_SetElementValue(building_info_control, 0, 1, io_OptShowGebInfo);
	d2_SetValueGaugeFlags(building_info_control, 0x82);
	d2_SetValueGaugeLabel(building_info_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x98));
	d2_SetValueGaugeStepLabels(
		building_info_control,
		2,
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x14),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x18)
	);
	d2_SetElementValue(panel_mode_control, 0, 4, *(unsigned int*) &io_OptPanelMode & 0xff);
	d2_SetValueGaugeFlags(panel_mode_control, 0x82);
	d2_SetValueGaugeLabel(panel_mode_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x9c));
	d2_SetValueGaugeStepLabels(
		panel_mode_control,
		5,
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x00),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x04),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x08),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x0c),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x10)
	);
	d2_SetElementValue(help_events_control, 0, 1, io_OptHelpEvents);
	d2_SetValueGaugeFlags(help_events_control, 0x82);
	d2_SetValueGaugeLabel(help_events_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0xa0));
	d2_SetValueGaugeStepLabels(
		help_events_control,
		2,
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x14),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x18)
	);
	d2_SetSlotVisibility(help_events_control, 0);
	d2_SetElementValue(panel_help_control, 0, 1, *(unsigned int*) &io_OptPanelHelp & 0xff);
	d2_SetValueGaugeFlags(panel_help_control, 0x82);
	d2_SetValueGaugeLabel(panel_help_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0xac));
	d2_SetValueGaugeStepLabels(
		panel_help_control,
		2,
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x14),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x18)
	);
	d2_SetElementValue(hints_control, 0, 1, io_OptHints);
	d2_SetValueGaugeFlags(hints_control, 0x82);
	d2_SetValueGaugeLabel(hints_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0xa8));
	d2_SetValueGaugeStepLabels(
		hints_control,
		2,
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x14),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x18)
	);
	d2_SetForm(dialog_id, 3);
	d2_CreateButtonRow(
		*(unsigned int*) &d2_CurrentWindowId,
		0,
		&button_ids[0],
		2,
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0xb0),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0xb4)
	);
	accept_button_id = button_ids[0];
	cancel_button_id = button_ids[1];
	if (main_RunFrameLoop((void*) d2_ShowGameOptions, frame_flags_or_panel_mode)) {
		do {
			if ((*(unsigned int*) &io_RightButtonReleased) || (*(unsigned char*) &io_LastKeyScancode == 1)) {
				*(unsigned int*) &d2_DialogCloseRequested = 1;
			}
			if (d2_DialogButtonAction != -1) {
				clicked_control_id = *(unsigned int*) &d2_CurrentElementId;
				if (clicked_control_id == accept_button_id) {
					apply_settings = 1;
					*(unsigned int*) &d2_DialogCloseRequested = 1;
				}
				else if (clicked_control_id == cancel_button_id) {
					*(unsigned int*) &d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((void*) d2_ShowGameOptions, frame_flags_or_panel_mode));
		if (apply_settings) {
			io_OptGameSpeed = ((int (*)(int)) d2_GetControlValue)(game_speed_control);
			io_OptCameraSpeed = ((int (*)(int)) d2_GetControlValue)(camera_speed_control);
			io_OptMouseSpeed = ((int (*)(int)) d2_GetControlValue)(mouse_speed_control);
			io_OptScrollSpeed = ((int (*)(int)) d2_GetControlValue)(scroll_speed_control);
			io_OptInvertMouse = 0;
			io_OptShowCursorTxt = ((int (*)(int)) d2_GetControlValue)(cursor_text_control);
			io_OptShowGebInfo = ((int (*)(int)) d2_GetControlValue)(building_info_control);
			io_OptHelpEvents = ((int (*)(int)) d2_GetControlValue)(help_events_control);
			io_OptHints = ((int (*)(int)) d2_GetControlValue)(hints_control);
			io_OptPanelHelp = ((int (*)(int)) d2_GetControlValue)(panel_help_control);
			frame_flags_or_panel_mode = ((int (*)(int)) d2_GetControlValue)(panel_mode_control);
			if (frame_flags_or_panel_mode != (*(unsigned int*) &io_OptPanelMode & 0xff)) {
				io_OptPanelMode = ((int (*)(int)) d2_GetControlValue)(panel_mode_control);
				d2_SetFormVisibility(dialog_id, 0);
				if (*(unsigned char*) &gm_InWorldHud) {
					d2_DestroyAllHudPanels();
					d2_InitHudPanels((char*) d2_GetHudThemeResourceId());
					d2_EnterMenuScreen();
					*(unsigned int*) GAME_OPTIONS_GROUNDPLAN_DIRTY = 1;
				}
			}
			io_SaveIniSettings();
			gm_ApplyGameSettings();
		}
	}
	d2_DestroyForm(dialog_id);
}
#if !defined(REBREW_GOLD)
#undef d2_SetValueGaugeLabel
#endif

/* ADDRESS: GOLD 0x005d7090 */
/* ADDRESS: GOLDDETL 0x005c5060 */
/* ADDRESS: GOLDDE 0x005d6f40 */
int d2_AddMenuOptionButton(int option, int text, int window)
{
	int control;

	control = d2_AddWindowTextButton(0x20, option * 46 + 10, 0xbf, text, window);
	((D2_GUI_CONTROL*) d2_Controls)[control].value_06c = 1;
	d2_SetElementWidth(control, 300);
	return control;
}

/* ADDRESS: GOLD 0x005d70f0 */
/* ADDRESS: GOLDTL 0x005e3b70 */
/* ADDRESS: GOLDDETL 0x005c50c0 */
/* ADDRESS: GOLDDE 0x005d6fa0 */
void d2_EnterMenuScreen(void)
{
	void* node;
	int flags;

	flags = (main_LoopFlags & 0xffffdfff) | 0x100000;
	node = d2_StartScreenFade(0, 0, (int) d2_ViewportWidth, (int) d2_ScreenHeight, "BLACK", 0x1e, 1);
	while ((*(unsigned char*) node & 4) == 0) {
		main_RunFrameLoop(0, flags);
	}
	d2_DirtyMinX = 0;
	d2_DirtyMaxX = (int) d2_ViewportWidth;
	d2_DirtyMaxY = 0;
	d2_DirtyMinY = (int) d2_ScreenHeight;
	main_LoopFlags = 0x24087;
	d2_MarkDialogFormControls(1);
	d2_ClearScreen();
	d2_SetBackdropResource(0x794);
	d2_ReleaseOverlaySprite(node);
	d2_UpdateHudVisibility(0);
	d2_StartScreenFade(0, 0, (int) d2_ViewportWidth, (int) d2_ScreenHeight, "BLACK", 0x32, 0xa);
}

/* ADDRESS: GOLD 0x005d71d0 */
/* ADDRESS: GOLDDETL 0x005c5190 */
/* ADDRESS: GOLDDE 0x005d7080 */
void d2_RestoreHudAfterPause(void)
{
	unsigned char* fade;

	fade = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x1e, 1);
	while (!(*fade & 4)) {
		main_RunFrameLoop(0, 0x24087);
	}
	if (main_ExitGameLoopFlag != 0) {
		d2_ClearScreen();
		d2_ReleaseOverlaySprite(fade);
		d2_SceneOverlayModalCount = TOWN_VIEW_MODAL_COUNT;
		return;
	}
	d2_DirtyMinX = d3_ViewportRight_2;
	d2_DirtyMaxX = d3_ViewportLeft_2;
	d2_DirtyMaxY = d3_ViewportTop_2;
	d2_DirtyMinY = d3_ViewportBottom_2;
	d2_ClearScreen();
	d2_UpdateHudVisibility(1);
	d2_RestoreHudPanels();
	d2_MarkDialogFormControls(0);
	d2_ReleaseOverlaySprite(fade);
	d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x32, 0xa);
}

#if defined(REBREW_GOLD)
#define d2_UnlockSurface ((void (*)(LockedSurface*)) d2_UnlockSurface)
#endif
#if !defined(REBREW_GOLD)
#define d2_UnlockSurface ((void (*)(Tex*)) d2_UnlockSurface)
#endif
/* Fills the 160x120 preview from the screen. The original client samples 320x240 first. */
/* ADDRESS: GOLD 0x005d72b0 */
/* ADDRESS: GOLDDE 0x005d7160 */
/* ADDRESS: GOLDTL 0x005e3d20 */
/* ADDRESS: GOLDDETL 0x005c5270 */
void ls_CaptureSavePreview(void)
{
#if defined(REBREW_GOLD)
	SurfaceDesc dst;
	SurfaceDesc src;
	float step;
	float x;
	float y;
	unsigned short* pixels;
	int i;
	int row;
	int column;
	int offset;

	i = 0;
	y = 0.0f;
	step = d2_ViewportWidth * (1.0f / 320.0f);
	if (d2_LockSurface((LockedSurface*) d2_ScreenSurface) != 0) {
		pixels = m_alloc(320 * 240 * sizeof(unsigned short), "!f3:ScreenShot");
		for (row = 0; row < 240; row++) {
			x = 0.0f;
			offset = ((LockedSurface*) d2_ScreenSurface)->pitch * (int) y;
			for (column = 0; column < 320; column++) {
				pixels[i++] = ((LockedSurface*) d2_ScreenSurface)->bits[offset + (int) x];
				x += step;
			}
			y += step;
		}
		d2_UnlockSurface((LockedSurface*) d2_ScreenSurface);
		{
			int fill_size = sizeof(src);
			SurfaceDesc* fill_to = &src;

#ifdef NOASM
			{
				char* fill_dst_ = (char*) (fill_to);
				int fill_len_ = (int) (fill_size);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, fill_to     ; edi = destination
				mov ebx, fill_size   ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short FillTail1  ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			FillTail1:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
		}
		src.size = sizeof(src);
		src.width = 320;
		src.height = 240;
		src.pitch = 320 * sizeof(unsigned short);
		src.surface = pixels;
		src.red_mask = dd_RedMask;
		src.green_mask = dd_GreenMask;
		src.blue_mask = dd_BlueMask;
		src.bit_count = 16;
		{
			int fill_size = sizeof(dst);
			SurfaceDesc* fill_to = &dst;

#ifdef NOASM
			{
				char* fill_dst_ = (char*) (fill_to);
				int fill_len_ = (int) (fill_size);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, fill_to     ; edi = destination
				mov ebx, fill_size   ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short FillTail2  ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			FillTail2:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
		}
		dst.size = sizeof(dst);
		dst.width = 160;
		dst.height = 120;
		dst.pitch = 160 * sizeof(unsigned short);
		dst.surface = ls_SavePreviewPixels;
		dst.bit_count = 16;
		d3_ScaleSurface(&dst, &src);
		m_FreeTracked(pixels);
	}
#else
	Rect src;
	Rect dst;
	TexDesc d;
	Tex* small;
	Tex* big;
	int x;
	int y;
	int k;

	memset(&d, 0, sizeof(d));
	d.w = 0xa0;
	d.h = 0x78;
	d.fmt = 0x17;
	small = d2_CreateSurface(&d, 0);
	memset(&d, 0, sizeof(d));
	d.w = d2_ViewportWidth;
	d.h = d2_ScreenHeight;
	d.fmt = d3_RenderPixelFormat;
	big = d2_CreateSurface(&d, 0);
	src.left = 0;
	src.top = 0x40;
	src.right = d2_ViewportWidth - 0xa0;
	src.bottom = d2_ScreenHeight - 0x40;
	dst.left = 0;
	dst.right = 0xa0;
	dst.top = 0;
	dst.bottom = 0x78;
	d2_BlitSurfaceToSurface(0, 0, d2_ViewportWidth, d2_ScreenHeight, d2_ScreenSurface, 0, 0, big);
	D3DXLoadSurfaceFromSurface(small->surf, 0, &dst, big->surf, 0, &src, 4, 0xff000000);
	d2_LockSurface(small);
	k = 0;
	for (y = 0; y < 0x78; y++) {
		for (x = 0; x < 0xa0; x++) {
			ls_SavePreviewPixels[k++] = small->bits[small->pitch * y + x];
		}
	}
	d2_UnlockSurface(small);
	d2_ReleaseSurface(small);
	d2_ReleaseSurface(big);
#endif
}
#if !defined(REBREW_GOLD)
#undef d2_UnlockSurface
#endif
#if defined(REBREW_GOLD)
#undef d2_UnlockSurface
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x005e3e60 */
void ls_DrawSavePreview(int x0, int y0, char* surf)
{
	int n;
	int x;
	int y;

	n = 0;
	if (((int (*)(char*)) d2_LockSurface)(surf) != 0) {
		for (y = 0; y < 120; y++) {
			for (x = 0; x < 160; x++) {
				(*(unsigned short**) (surf + 0x1c))[*(int*) (surf + 0x10) * (y + y0) + x + x0] =
					ls_SavePreviewPixels[n];
				n++;
			}
		}
		d2_UnlockSurface(surf);
	}
}

/* ADDRESS: GOLDTL 0x005e3ed0 */
void ls_WriteSavePreviewPixels(int previewMode, char* name)
{
	void* previewStream;
	unsigned char* rgbBuffer;
	int pixelIndex;
	int pixelX;
	int pixelY;

	pixelIndex = 0;
	d2_SetBackdropResource(previewMode);
	ls_CaptureSavePreview();
	previewStream = vfs_Tfopen(name, "wb", vfs_RootDir);
	if (previewStream != 0) {
		rgbBuffer = m_alloc(0xe100, "ls:tmp");
		for (pixelY = 0; pixelY < 120; pixelY++) {
			for (pixelX = 0; pixelX < 160; pixelX++) {
				gfx_UnpackPixelRgb(
					ls_SavePreviewPixels[pixelIndex],
					&rgbBuffer[pixelIndex * 3],
					&rgbBuffer[pixelIndex * 3 + 1],
					&rgbBuffer[pixelIndex * 3 + 2]
				);
				pixelIndex++;
			}
		}
		vfs_fwrite(rgbBuffer, 0xe100, 1, previewStream);
		if (rgbBuffer != 0) {
			m_FreeTracked(rgbBuffer);
		}
		CloseVfsStream(previewStream);
	}
}

#endif
/* ADDRESS: GOLD 0x005d7470 */
/* ADDRESS: GOLDTL 0x005e3fa0 */
/* ADDRESS: GOLDDETL 0x005c53b0 */
/* ADDRESS: GOLDDE 0x005d7320 */
void ls_LoadSavePreview(char* name)
{
	void* previewStream;
	unsigned char* rgbBuffer;
	int pixelIndex;
	int pixelX;
	int pixelY;

	pixelIndex = 0;
	previewStream = vfs_Tfopen(name, "rb", vfs_RootDir);
	if (previewStream != 0) {
		rgbBuffer = m_alloc(0xe100, "ls:tmp");
		ls_ReadVfsDataChecked(rgbBuffer, 0xe100, 1, previewStream);
		for (pixelY = 0; pixelY < 120; pixelY++) {
			for (pixelX = 0; pixelX < 160; pixelX++) {
				ls_SavePreviewPixels[pixelIndex] =
					((unsigned short (*)(unsigned char, unsigned char, unsigned char)) d2_PackColorForPixelFormat)(
						rgbBuffer[pixelIndex * 3],
						rgbBuffer[pixelIndex * 3 + 1],
						rgbBuffer[pixelIndex * 3 + 2]
					);
				pixelIndex++;
			}
		}
		if (rgbBuffer != 0) {
			m_FreeTracked(rgbBuffer);
		}
		CloseVfsStream(previewStream);
	}
}

/* ADDRESS: GOLD 0x005d7530 */
/* ADDRESS: GOLDTL 0x005e4060 */
/* ADDRESS: GOLDDETL 0x005c5470 */
/* ADDRESS: GOLDDE 0x005d73e0 */
int ls_CanSaveGame(void)
{
	unsigned char* entity;
	int canSave;

	canSave = 1;
	if (*(&gm_InWorldHud) != 0) {
		for (entity = (unsigned char*) gm_EntitySlotTable + 2; (int) entity < (int) gm_EntitySlotTable + 0x65402;
			 entity += 0x21c) {
			if (entity[6] > 0 && (entity[0] == 6 || entity[0] == 7) && *(int*) (entity + 0x20a) != -1) {
				canSave = 0;
				break;
			}
		}
	}
	else {
		canSave = 0;
	}
	return canSave;
}

/* ADDRESS: GOLD 0x005d7580 */
/* ADDRESS: GOLDTL 0x005e40b0 */
/* ADDRESS: GOLDDETL 0x005c54c0 */
/* ADDRESS: GOLDDE 0x005d7430 */
void ls_QuickSave(void)
{
	SaveReq s;
	int r;

	if (gm_ClientModeFlags & 4) {
		if (!(gm_ClientModeFlags & 0x10)) {
			d2_ShowStatusBanner(txt_TextEntries[7354]);
			return;
		}
		if (ls_CanSaveGame() == 0) {
			d2_ShowStatusBanner((char*) ((int) txt_TextEntries[7353]));
			return;
		}
		memset(&s, 0, sizeof(s));
		s.type = 1;
		strcpy(s.name, "QUICKSAVE");
		r = cm_RequestSysMessage(0xf, &s);
		while (cm_GetCommandStatus(r) == 0) {
			cm_StepCommandQueue();
		}
	}
	else if (!(gm_ClientModeFlags & 0x80)) {
		d2_ShowStatusBanner("Quicksave");
		main_RunFrameLoop(0, 0x657c7);
		ls_CaptureSavePreview();
		ls_SaveSlotIndex = 1;
		ls_SaveGame("Gamedata\\Saves\\Quicksave.SAV", "Quicksave", 1);
		d2_ShowStatusBanner(str_empty);
	}
}

/* ADDRESS: GOLDDETL 0x005c55c0 */
/* ADDRESS: GOLDDE 0x005d7530 */
void ls_SaveNetworkGame(char* saveName, char* saveTitle)
{
	unsigned int saveHeaderCrc;
	Hello saveHello;
	char networkSavePath[0x104];
	char saveHeader[0xfc];
	int peerIndex;
	void* saveStream;
	int receivedPeerCount;

	saveHeaderCrc = 0;
	main_LoopFlags |= 0x20000;
	for (peerIndex = 0; peerIndex < 8; peerIndex++) {
		ls_NetSavePeerChecksums[peerIndex].id = -1;
	}
	if (gm_ClientModeFlags & 4) {
		cm_SaveGameAndWait(main_LoopFlags, txt_TextEntries[7355]);
		gm_PlayerCount = 0;
		for (peerIndex = 0; peerIndex < 768; peerIndex++) {
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[peerIndex].entity_index != 0xffff &&
				(((ENTITY_RECORD*) gm_EntitySlotTable)[peerIndex].entity_state == 6 ||
				 ((ENTITY_RECORD*) gm_EntitySlotTable)[peerIndex].entity_state == 7)) {
				gm_PlayerCount++;
			}
		}
		strcpy(ls_CurrentSaveTitle, saveTitle);
		ls_SaveSlotIndex = (*(char*) &cm_SaveRequestSlot);
		ls_LoadSavePreview("Gamedata/cities/standard.scr");
		sprintf(networkSavePath, "Gamedata\\network\\%s.SAV", saveName);
		saveStream = vfs_Tfopen(networkSavePath, "wb", vfs_RootDir);
		if (saveStream != 0) {
			ls_WriteSaveHeader(saveStream, 5);
			CloseVfsStream(saveStream);
		}
		saveStream = vfs_Tfopen(networkSavePath, "rb", vfs_RootDir);
		if (saveStream != 0) {
			ls_LoadSavegameHeader(saveStream, saveHeader);
			saveHeaderCrc = vfs_CalcCrc32((unsigned char*) saveHeader, 0x78);
			CloseVfsStream(saveStream);
		}
		memset(&saveHello, 0, sizeof(saveHello));
		saveHello.sender_entity_id = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
		saveHello.save_header_crc = saveHeaderCrc;
		cm_RequestSysMessage(0x10, &saveHello);
		receivedPeerCount = 0;
		while (receivedPeerCount < gm_PlayerCount) {
			receivedPeerCount = 0;
			for (peerIndex = 0; peerIndex < 8; peerIndex++) {
				if (ls_NetSavePeerChecksums[peerIndex].id != -1) {
					receivedPeerCount++;
				}
			}
			cm_StepCommandQueue();
		}
		cm_SaveGameAndWait(main_LoopFlags, txt_TextEntries[7355]);
		sprintf(networkSavePath, "Gamedata\\network\\%s.SRV", saveName);
		ls_SaveGame(networkSavePath, saveTitle, 6);
		sprintf(networkSavePath, "Gamedata\\network\\%s.SAV", saveName);
		ls_SaveGame(networkSavePath, saveTitle, 5);
		d2_ShowStatusBanner(str_empty);
	}
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define g_766320 (*(unsigned char (*)[1]) g_766320)
#endif
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(short, short, char*)) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(int, unsigned int)) main_RunFrameLoop)
#endif
#if defined(REBREW_GOLD)
#define d2_RunSaveGameDialog ((int (*)(void*)) d2_RunSaveGameDialog)
#endif
#if !defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(int, int, char*)) d2_LoadForm)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if !defined(REBREW_GOLD)
#define msx_SetAmbientVolume ((void (*)(void*)) msx_SetAmbientVolume)
#endif
#if !defined(REBREW_GOLD)
#define d2_RunSaveGameDialog ((int (*)(void*)) d2_RunSaveGameDialog)
#endif
/* ADDRESS: GOLD 0x005d78c0 */
/* ADDRESS: GOLDDE 0x005d7770 */
void d2_RunPauseOptionsMenu(void)
{
	char message[0x200], preview[0x9600];
	int dialog, load_button, save_button, game_options_button, graphics_options_button, sound_options_button,
		quit_button, resume_button, radio_group_id, clicked_element_id, quit_command;
	int ambient_was_enabled;

	ls_CaptureSavePreview();
	memcpy(preview, g_766320, 0x9600);
	d2_EnterMenuScreen();
	dialog = d2_LoadForm(0, 0, "menu\\options");
	d2_UpdateViewportCenter(0x24087);
	d2_PositionFormWindows(dialog, 1);
	d2_CenterForm(dialog, 2);
	d2_SetForm(dialog, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_ResetUiInputAndBounds();
	d2_SetForm(0, 0);
	load_button = d2_AddMenuOptionButton(0, (int) txt_TextEntries[7260], d2_CurrentWindowId);
	save_button = d2_AddMenuOptionButton(1, (int) txt_TextEntries[7261], d2_CurrentWindowId);
	if (gm_ClientModeFlags & 4) {
		d2_SetElementEnabled(load_button, 0);
		if (!(gm_ClientModeFlags & 0x10)) {
			d2_SetElementEnabled(save_button, 0);
		}
	}
	if (*(signed char*) &gm_ClientModeFlags & 0x80) {
		d2_PauseTutorialUpdates();
		d2_SetElementEnabled(load_button, 0);
		d2_SetElementEnabled(save_button, 0);
	}
	main_PauseMenuOpen = 1;
	game_options_button = d2_AddMenuOptionButton(2, (int) txt_TextEntries[7262], d2_CurrentWindowId);
	graphics_options_button = d2_AddMenuOptionButton(3, (int) txt_TextEntries[7263], d2_CurrentWindowId);
	sound_options_button = d2_AddMenuOptionButton(4, (int) txt_TextEntries[7264], d2_CurrentWindowId);
	quit_button = d2_AddMenuOptionButton(5, (int) txt_TextEntries[7265], d2_CurrentWindowId);
	if (!(gm_ClientModeFlags & 4)) {
		tb_TimerPaused = 1;
	}
	resume_button = d2_AddMenuOptionButton(7, (int) txt_TextEntries[7266], d2_CurrentWindowId);
	radio_group_id = d2_CreateRadioGroup(
		7,
		load_button,
		save_button,
		game_options_button,
		graphics_options_button,
		sound_options_button,
		quit_button,
		resume_button
	);
	msx_SetAmbientVolume(0);
	ambient_was_enabled = d3snd_AmbientEnabled;
	d3snd_AmbientEnabled = 0;
	snd_StopMarketAmbient();
	while (main_RunFrameLoop((int) d2_RunPauseOptionsMenu, 0x24087)) {
		d2_UpdateRadioGroup(radio_group_id);
		if (io_RightButtonReleased || *(unsigned char*) &io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed) {
			clicked_element_id = d2_CurrentElementId;
			if (clicked_element_id != -1) {
				if (clicked_element_id == load_button) {
					d2_SetFormVisibility(dialog, 0);
					if (d2_ShowLoadGameMenu()) {
						main_QuitAppFlag = 1;
						main_ExitGameLoopFlag = 1;
						main_ExitToFrameHandler(((int) main_RunGameLoop));
					}
					else {
						d2_SetFormVisibility(dialog, 1);
					}
				}
				else if (clicked_element_id == save_button) {
					d2_SetFormVisibility(dialog, 0);
					if (!(gm_ClientModeFlags & 4)) {
						d2_RunSaveGameDialog(preview);
					}
					else {
						d2_ShowNetworkLoadGame(preview);
					}
					d2_SetFormVisibility(dialog, 1);
				}
				else if (clicked_element_id == quit_button) {
					d2_SetFormVisibility(dialog, 0);
					io_FormatTextBuffer(message, 0x1ca4);
					if (d2_ConfirmTextIdMessageBox((int) message, 1)) {
						quit_command = cm_SendQuitGameCommand();
						while (quit_command != -1) {
							if (cm_GetCommandStatus(quit_command)) {
								break;
							}
							cm_StepCommandQueue();
						}
						main_ExitGameLoopFlag = 1;
						main_ExitToFrameHandler(((int) main_RunGameLoop));
					}
					else {
						d2_SetFormVisibility(dialog, 1);
					}
				}
				else if (clicked_element_id == game_options_button) {
					d2_SetFormVisibility(dialog, 0);
					d2_ShowGameOptions();
					d2_SetFormVisibility(dialog, 1);
				}
				else if (clicked_element_id == graphics_options_button) {
					d2_SetFormVisibility(dialog, 0);
					d2_ShowGraphicsOptions();
					d2_SetFormVisibility(dialog, 1);
				}
				else if (clicked_element_id == sound_options_button) {
					d2_SetFormVisibility(dialog, 0);
					d2_ShowSoundOptions();
					d2_SetFormVisibility(dialog, 1);
				}
				else if (clicked_element_id == resume_button) {
					d2_DialogCloseRequested = 1;
				}
			}
		}
	}
	d2_RestoreHudAfterPause();
	if (!(gm_ClientModeFlags & 4)) {
		tb_TimerPaused = 0;
	}
	main_PauseMenuOpen = 0;
	d2_ClearRadioGroup(radio_group_id);
	d2_DestroyForm(dialog);
	msx_SetAmbientVolume((unsigned int) msx_AudioVolumeSettings[1]);
	d3snd_AmbientEnabled = ambient_was_enabled;
	snd_PlayMarketAmbient();
	if ((*(signed char*) &gm_ClientModeFlags & 0x80) && !main_ExitGameLoopFlag) {
		d2_ResumeTutorialUpdates();
	}
}
#if !defined(REBREW_GOLD)
#undef d2_RunSaveGameDialog
#endif
#if !defined(REBREW_GOLD)
#undef msx_SetAmbientVolume
#endif
#if !defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if !defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef d2_RunSaveGameDialog
#endif
#if defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef g_766320
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(short, short, char*)) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(int, unsigned int)) main_RunFrameLoop)
#endif
#if defined(REBREW_GOLD)
#define d2_RunSaveGameDialog ((int (*)(void*)) d2_RunSaveGameDialog)
#endif
#if !defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(int, int, char*)) d2_LoadForm)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if !defined(REBREW_GOLD)
#define msx_SetAmbientVolume ((void (*)(void*)) msx_SetAmbientVolume)
#endif
#if !defined(REBREW_GOLD)
#define d2_RunSaveGameDialog ((int (*)(void*)) d2_RunSaveGameDialog)
#endif
/* ADDRESS: GOLDTL 0x005e43f0 */
/* ADDRESS: GOLDDETL 0x005c5800 */
void d2_RunPauseOptionsMenu(void)
{
	char message[0x200], preview[0x9600];
	int dialog, load_button, save_button, game_options_button, graphics_options_button, sound_options_button,
		quit_button, resume_button, radio_group_id, clicked_element_id, quit_command;
	int ambient_was_enabled;

	ls_CaptureSavePreview();
	memcpy(preview, (void*) ADDR_7EA3C0, 0x9600);
	d2_EnterMenuScreen();
	dialog = d2_LoadForm(0, 0, "menu\\options");
	d2_UpdateViewportCenter(0x24087);
	d2_PositionFormWindows(dialog, 1);
	d2_CenterForm(dialog, 2);
	d2_SetForm(dialog, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_ResetUiInputAndBounds();
	d2_SetForm(0, 0);
	load_button = d2_AddMenuOptionButton(0, (int) txt_TextEntries[7260], d2_CurrentWindowId);
	save_button = d2_AddMenuOptionButton(1, (int) txt_TextEntries[7261], d2_CurrentWindowId);
	if (gm_ClientModeFlags & 4) {
		d2_SetElementEnabled(load_button, 0);
		if (!(gm_ClientModeFlags & 0x10)) {
			d2_SetElementEnabled(save_button, 0);
		}
	}
	if (*(signed char*) &gm_ClientModeFlags & 0x80) {
		d2_PauseTutorialUpdates();
		d2_SetElementEnabled(load_button, 0);
		d2_SetElementEnabled(save_button, 0);
	}
	main_PauseMenuOpen = 1;
	game_options_button = d2_AddMenuOptionButton(2, (int) txt_TextEntries[7262], d2_CurrentWindowId);
	graphics_options_button = d2_AddMenuOptionButton(3, (int) txt_TextEntries[7263], d2_CurrentWindowId);
	sound_options_button = d2_AddMenuOptionButton(4, (int) txt_TextEntries[7264], d2_CurrentWindowId);
	quit_button = d2_AddMenuOptionButton(5, (int) txt_TextEntries[7265], d2_CurrentWindowId);
	if (!(gm_ClientModeFlags & 4)) {
		tb_TimerPaused = 1;
	}
	resume_button = d2_AddMenuOptionButton(7, (int) txt_TextEntries[7266], d2_CurrentWindowId);
	radio_group_id = d2_CreateRadioGroup(
		7,
		load_button,
		save_button,
		game_options_button,
		graphics_options_button,
		sound_options_button,
		quit_button,
		resume_button
	);
	msx_SetAmbientVolume(0);
	ambient_was_enabled = d3snd_AmbientEnabled;
	d3snd_AmbientEnabled = 0;
	snd_StopMarketAmbient();
	while (main_RunFrameLoop((void*) d2_RunPauseOptionsMenu, 0x24087)) {
		d2_UpdateRadioGroup(radio_group_id);
		if (io_RightButtonReleased || *(unsigned char*) &io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed) {
			clicked_element_id = d2_CurrentElementId;
			if (clicked_element_id != -1) {
				if (clicked_element_id == load_button) {
					d2_SetFormVisibility(dialog, 0);
					if (d2_ShowLoadGameMenu()) {
						main_QuitAppFlag = 1;
						main_ExitGameLoopFlag = 1;
						main_ExitToFrameHandler((int) main_RunGameLoop);
					}
					else {
						d2_SetFormVisibility(dialog, 1);
					}
				}
				else if (clicked_element_id == save_button) {
					d2_SetFormVisibility(dialog, 0);
					if (!(gm_ClientModeFlags & 4)) {
						d2_RunSaveGameDialog(preview);
					}
					else {
						d2_ShowNetworkLoadGame(preview);
					}
					d2_SetFormVisibility(dialog, 1);
				}
				else if (clicked_element_id == quit_button) {
					d2_SetFormVisibility(dialog, 0);
					io_FormatTextBuffer(message, 0x1ca4);
					if (d2_ConfirmTextIdMessageBox((int) message, 1)) {
						quit_command = cm_SendQuitGameCommand();
						while (quit_command != -1) {
							if (cm_GetCommandStatus(quit_command)) {
								break;
							}
							cm_StepCommandQueue();
						}
						main_ExitGameLoopFlag = 1;
						main_ExitToFrameHandler((int) main_RunGameLoop);
					}
					else {
						d2_SetFormVisibility(dialog, 1);
					}
				}
				else if (clicked_element_id == game_options_button) {
					d2_SetFormVisibility(dialog, 0);
					d2_ShowGameOptions();
					d2_SetFormVisibility(dialog, 1);
				}
				else if (clicked_element_id == graphics_options_button) {
					d2_SetFormVisibility(dialog, 0);
					d2_ShowGraphicsOptions();
					d2_SetFormVisibility(dialog, 1);
				}
				else if (clicked_element_id == sound_options_button) {
					d2_SetFormVisibility(dialog, 0);
					d2_ShowSoundOptions();
					d2_SetFormVisibility(dialog, 1);
				}
				else if (clicked_element_id == resume_button) {
					d2_DialogCloseRequested = 1;
				}
			}
		}
	}
	d2_RestoreHudAfterPause();
	if (!(gm_ClientModeFlags & 4)) {
		tb_TimerPaused = 0;
	}
	main_PauseMenuOpen = 0;
	d2_ClearRadioGroup(radio_group_id);
	d2_DestroyForm(dialog);
	msx_SetAmbientVolume((void*) (unsigned int) *(unsigned char*) ADDR_7766A1);
	d3snd_AmbientEnabled = ambient_was_enabled;
	snd_PlayMarketAmbient();
	if ((*(signed char*) &gm_ClientModeFlags & 0x80) && !main_ExitGameLoopFlag) {
		d2_ResumeTutorialUpdates();
	}
}
#if !defined(REBREW_GOLD)
#undef d2_RunSaveGameDialog
#endif
#if !defined(REBREW_GOLD)
#undef msx_SetAmbientVolume
#endif
#if !defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if !defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef d2_RunSaveGameDialog
#endif
#if defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d2_ShowOptionsMenu(void)
{
	int h;
	int b1;
	int b2;
	int b3;
	int p;

	h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "menu\\options");
	d2_CenterDialogWindows(h);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(0, 1);
	b1 = d2_AddMenuOptionButton(1, (int) txt_TextEntries[7262], d2_CurrentWindowId);
	b2 = d2_AddMenuOptionButton(2, (int) txt_TextEntries[7263], d2_CurrentWindowId);
	b3 = d2_AddMenuOptionButton(3, (int) txt_TextEntries[7264], d2_CurrentWindowId);
	p = d2_CreateRadioGroup(3, b1, b2, b3);
	while (main_RunFrameLoop(d2_ShowOptionsMenu, 0x24087) != 0) {
		if (io_RightButtonReleased != 0 || (*(unsigned char*) &io_LastKeyScancode) == 1) {
			d2_DialogCloseRequested = 1;
		}
		d2_UpdateRadioGroup(p);
		if (io_LeftButtonPressed != 0 && d2_CurrentElementId != -1) {
			if (d2_CurrentElementId == b1) {
				d2_SetFormVisibility(h, 0);
				d2_ShowGameOptions();
				d2_SetFormVisibility(h, 1);
			}
			else if (d2_CurrentElementId == b2) {
				d2_SetFormVisibility(h, 0);
				d2_ShowGraphicsOptions();
				d2_SetFormVisibility(h, 1);
			}
			else if (d2_CurrentElementId == b3) {
				d2_SetFormVisibility(h, 0);
				d2_ShowSoundOptions();
				d2_SetFormVisibility(h, 1);
			}
		}
	}
	d2_ClearRadioGroup(p);
	d2_DestroyForm(h);
}

#endif
