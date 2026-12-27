#ifndef SRC_DEVELOP_UNITS_UNITS_STORAGE_H
#define SRC_DEVELOP_UNITS_UNITS_STORAGE_H

#include "DieGildeAddOn/game/ch_walk_path.h"
#include "DieGildeAddOn/game/client_input.h"
#include "client_types.h"

#include <stddef.h>

extern char txt_OutputRootDir[256];
typedef char check_txt_OutputRootDir_size[sizeof(txt_OutputRootDir) == 256 ? 1 : -1];

extern char txt_InputPath[256];
typedef char check_txt_InputPath_size[sizeof(txt_InputPath) == 256 ? 1 : -1];

typedef struct TEXT_RECORDTABLES {
	char txt_TextRecords[18432][80];
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	unsigned char reserved_de_168000[32];
#endif
	int txt_EntryVariantKinds[18432];
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	unsigned char reserved_de_17a020[32];
#endif
	char txt_LabelNames[18432][80];
	char txt_HeaderFileName[256];
	unsigned char reserved_2e2100[32];
} TEXT_RECORDTABLES;
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
typedef char check_text_RecordTables_size[sizeof(TEXT_RECORDTABLES) == 3023200 ? 1 : -1];
typedef char check_text_RecordTables_txt_TextRecords_off[offsetof(TEXT_RECORDTABLES, txt_TextRecords) == 0 ? 1 : -1];
typedef char check_text_RecordTables_txt_EntryVariantKinds_off
	[offsetof(TEXT_RECORDTABLES, txt_EntryVariantKinds) == 1474592 ? 1 : -1];
typedef char
	check_text_RecordTables_txt_LabelNames_off[offsetof(TEXT_RECORDTABLES, txt_LabelNames) == 1548352 ? 1 : -1];
typedef char
	check_text_RecordTables_txt_HeaderFileName_off[offsetof(TEXT_RECORDTABLES, txt_HeaderFileName) == 3022912 ? 1 : -1];
#else
typedef char check_text_RecordTables_size[sizeof(TEXT_RECORDTABLES) == 3023136 ? 1 : -1];
typedef char check_text_RecordTables_txt_TextRecords_off[offsetof(TEXT_RECORDTABLES, txt_TextRecords) == 0 ? 1 : -1];
typedef char check_text_RecordTables_txt_EntryVariantKinds_off
	[offsetof(TEXT_RECORDTABLES, txt_EntryVariantKinds) == 1474560 ? 1 : -1];
typedef char
	check_text_RecordTables_txt_LabelNames_off[offsetof(TEXT_RECORDTABLES, txt_LabelNames) == 1548288 ? 1 : -1];
typedef char
	check_text_RecordTables_txt_HeaderFileName_off[offsetof(TEXT_RECORDTABLES, txt_HeaderFileName) == 3022848 ? 1 : -1];
#endif
extern TEXT_RECORDTABLES text_RecordTables;

typedef struct TEXT_FULLTABLES {
	char txt_FullLabelNames[18432][80];
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	unsigned char reserved_de_168000[32];
#endif
	char txt_TextBanks[128][116];
	unsigned char txt_LabelDepths[18432];
} TEXT_FULLTABLES;
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
typedef char check_text_FullTables_size[sizeof(TEXT_FULLTABLES) == 1507872 ? 1 : -1];
typedef char check_text_FullTables_txt_FullLabelNames_off[offsetof(TEXT_FULLTABLES, txt_FullLabelNames) == 0 ? 1 : -1];
typedef char check_text_FullTables_txt_TextBanks_off[offsetof(TEXT_FULLTABLES, txt_TextBanks) == 1474592 ? 1 : -1];
typedef char check_text_FullTables_txt_LabelDepths_off[offsetof(TEXT_FULLTABLES, txt_LabelDepths) == 1489440 ? 1 : -1];
#else
typedef char check_text_FullTables_size[sizeof(TEXT_FULLTABLES) == 1507840 ? 1 : -1];
typedef char check_text_FullTables_txt_FullLabelNames_off[offsetof(TEXT_FULLTABLES, txt_FullLabelNames) == 0 ? 1 : -1];
#endif
extern TEXT_FULLTABLES text_FullTables;

typedef struct TEXT_ENTRY_TABLE {
	char* txt_TextEntries[18432];
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	unsigned char reserved_de_12000[32];
#endif
	int txt_LabelEntryIndices[18432];
} TEXT_ENTRY_TABLE;
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
typedef char check_txt_TextTable_size[sizeof(TEXT_ENTRY_TABLE) == 147488 ? 1 : -1];
typedef char
	check_txt_TextTable_txt_LabelEntryIndices_off[offsetof(TEXT_ENTRY_TABLE, txt_LabelEntryIndices) == 73760 ? 1 : -1];
#else
typedef char check_txt_TextTable_size[sizeof(TEXT_ENTRY_TABLE) == 147456 ? 1 : -1];
#endif
extern TEXT_ENTRY_TABLE txt_TextTable;

typedef struct SCRIPT_STORAGE {
	int evt_NormalizeDebugOffsets[2048];
	char evt_Keywords[9][16];
	int evt_LoadedScriptLen;
	unsigned char reserved_2094[12];
	char evt_StringResult[256];
	char evt_StringArguments[8][96];
	char evt_Delimiters[30][5];
	unsigned char reserved_2536[10];
	unsigned char evt_GlobalVariables[12];
	int evt_NativeMathResultBits;
	void* evt_ScriptErrorLog;
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	unsigned char reserved_2554[12];
#else
	unsigned char reserved_2554[140];
#endif
} SCRIPT_STORAGE;
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
typedef char check_script_Storage_size[sizeof(SCRIPT_STORAGE) == 9568 ? 1 : -1];
#else
typedef char check_script_Storage_size[sizeof(SCRIPT_STORAGE) == 9696 ? 1 : -1];
#endif
typedef char check_script_Storage_evt_NormalizeDebugOffsets_off
	[offsetof(SCRIPT_STORAGE, evt_NormalizeDebugOffsets) == 0 ? 1 : -1];
typedef char check_script_Storage_evt_Keywords_off[offsetof(SCRIPT_STORAGE, evt_Keywords) == 8192 ? 1 : -1];
typedef char
	check_script_Storage_evt_LoadedScriptLen_off[offsetof(SCRIPT_STORAGE, evt_LoadedScriptLen) == 8336 ? 1 : -1];
typedef char check_script_Storage_evt_StringResult_off[offsetof(SCRIPT_STORAGE, evt_StringResult) == 8352 ? 1 : -1];
typedef char
	check_script_Storage_evt_StringArguments_off[offsetof(SCRIPT_STORAGE, evt_StringArguments) == 8608 ? 1 : -1];
typedef char check_script_Storage_evt_Delimiters_off[offsetof(SCRIPT_STORAGE, evt_Delimiters) == 9376 ? 1 : -1];
typedef char
	check_script_Storage_evt_GlobalVariables_off[offsetof(SCRIPT_STORAGE, evt_GlobalVariables) == 9536 ? 1 : -1];
typedef char check_script_Storage_evt_NativeMathResultBits_off
	[offsetof(SCRIPT_STORAGE, evt_NativeMathResultBits) == 9548 ? 1 : -1];
typedef char check_script_Storage_evt_ScriptErrorLog_off[offsetof(SCRIPT_STORAGE, evt_ScriptErrorLog) == 9552 ? 1 : -1];
extern SCRIPT_STORAGE script_Storage;

typedef struct SB_STORAGE {
	char sb_NullSampleBank[324];
	unsigned char reserved_144[28];
	char sb_LogBuffer[256];
} SB_STORAGE;
typedef char check_sb_Storage_size[sizeof(SB_STORAGE) == 608 ? 1 : -1];
typedef char check_sb_Storage_sb_NullSampleBank_off[offsetof(SB_STORAGE, sb_NullSampleBank) == 0 ? 1 : -1];
typedef char check_sb_Storage_sb_LogBuffer_off[offsetof(SB_STORAGE, sb_LogBuffer) == 352 ? 1 : -1];
extern SB_STORAGE sb_Storage;

typedef struct PATH_WALKSTATE {
	unsigned char ch_PathForwardFlag;
	unsigned char reserved_1[3];
	float* ch_PathCostTable;
	unsigned char ch_PathReverseFlag;
	unsigned char reserved_9[3];
	float ch_PathCurrentWeightA;
	short ch_PathSearchSteps;
	short ch_PathSearchMark;
} PATH_WALKSTATE;
typedef char check_path_WalkState_size[sizeof(PATH_WALKSTATE) == 20 ? 1 : -1];
typedef char check_path_WalkState_ch_PathForwardFlag_off[offsetof(PATH_WALKSTATE, ch_PathForwardFlag) == 0 ? 1 : -1];
typedef char check_path_WalkState_ch_PathCostTable_off[offsetof(PATH_WALKSTATE, ch_PathCostTable) == 4 ? 1 : -1];
typedef char check_path_WalkState_ch_PathReverseFlag_off[offsetof(PATH_WALKSTATE, ch_PathReverseFlag) == 8 ? 1 : -1];
typedef char
	check_path_WalkState_ch_PathCurrentWeightA_off[offsetof(PATH_WALKSTATE, ch_PathCurrentWeightA) == 12 ? 1 : -1];
typedef char check_path_WalkState_ch_PathSearchSteps_off[offsetof(PATH_WALKSTATE, ch_PathSearchSteps) == 16 ? 1 : -1];
typedef char check_path_WalkState_ch_PathSearchMark_off[offsetof(PATH_WALKSTATE, ch_PathSearchMark) == 18 ? 1 : -1];
extern PATH_WALKSTATE path_WalkState;

extern unsigned short ch_PathGoalCell;
typedef char check_ch_PathGoalCell_size[sizeof(ch_PathGoalCell) == 2 ? 1 : -1];

extern unsigned short path_OriginNode;
typedef char check_path_OriginNode_size[sizeof(path_OriginNode) == 2 ? 1 : -1];

extern float path_ReverseWeight;
typedef char check_path_ReverseWeight_size[sizeof(path_ReverseWeight) == 4 ? 1 : -1];

typedef struct MOVIE_STORAGE {
	short main_MovieWindowClassAtom;
	unsigned char reserved_2[2];
	int main_NextVideoId;
} MOVIE_STORAGE;
typedef char check_movie_Storage_size[sizeof(MOVIE_STORAGE) == 8 ? 1 : -1];
typedef char
	check_movie_Storage_main_MovieWindowClassAtom_off[offsetof(MOVIE_STORAGE, main_MovieWindowClassAtom) == 0 ? 1 : -1];
typedef char check_movie_Storage_main_NextVideoId_off[offsetof(MOVIE_STORAGE, main_NextVideoId) == 4 ? 1 : -1];
extern MOVIE_STORAGE movie_Storage;

typedef struct IO_MOUSETABLE {
	INPUT_DEVICE* io_MouseDevice;
	void* io_DirectInputInstance;
	unsigned char reserved_8[24];
	short io_ActiveCursorX;
	unsigned char reserved_22[74];
	INPUT_DEVICE* io_KeyboardDevice;
	unsigned char reserved_70[16];
} IO_MOUSETABLE;
typedef char check_io_MouseTable_size[sizeof(IO_MOUSETABLE) == 128 ? 1 : -1];
typedef char check_io_MouseTable_io_MouseDevice_off[offsetof(IO_MOUSETABLE, io_MouseDevice) == 0 ? 1 : -1];
typedef char
	check_io_MouseTable_io_DirectInputInstance_off[offsetof(IO_MOUSETABLE, io_DirectInputInstance) == 4 ? 1 : -1];
typedef char check_io_MouseTable_io_ActiveCursorX_off[offsetof(IO_MOUSETABLE, io_ActiveCursorX) == 32 ? 1 : -1];
typedef char check_io_MouseTable_io_KeyboardDevice_off[offsetof(IO_MOUSETABLE, io_KeyboardDevice) == 108 ? 1 : -1];
extern IO_MOUSETABLE io_MouseTable;

typedef struct CONTROL_BUTTONSTORE {
	int io_ActiveInputState[19];
	unsigned char reserved_4c[20];
} CONTROL_BUTTONSTORE;
typedef char check_control_ButtonStore_size[sizeof(CONTROL_BUTTONSTORE) == 96 ? 1 : -1];
typedef char
	check_control_ButtonStore_io_ActiveInputState_off[offsetof(CONTROL_BUTTONSTORE, io_ActiveInputState) == 0 ? 1 : -1];
extern CONTROL_BUTTONSTORE control_ButtonStore;

typedef struct CONTROL_QUEUEBUFFERS {
	unsigned char io_QueuedInputStates[2432];
	unsigned short io_KeyTranslateTable[256];
	unsigned char reserved_b80[512];
	unsigned char io_KeyDownTable[256];
	unsigned char reserved_e80[256];
	int io_PolledCursorState[19];
	void* io_MouseEventHandle;
#if defined(REBREW_GOLD)
	unsigned char reserved_fd0[4];
	INPUT_SYSTEM* io_DInputApi;
	HWND io_InputHwnd;
#endif
} CONTROL_QUEUEBUFFERS;
#if defined(REBREW_GOLD)
typedef char check_control_QueueBuffers_size[sizeof(CONTROL_QUEUEBUFFERS) == 4060 ? 1 : -1];
typedef char check_control_QueueBuffers_io_DInputApi_off[offsetof(CONTROL_QUEUEBUFFERS, io_DInputApi) == 4052 ? 1 : -1];
typedef char check_control_QueueBuffers_io_InputHwnd_off[offsetof(CONTROL_QUEUEBUFFERS, io_InputHwnd) == 4056 ? 1 : -1];
#else
typedef char check_control_QueueBuffers_size[sizeof(CONTROL_QUEUEBUFFERS) == 4048 ? 1 : -1];
#endif
typedef char check_control_QueueBuffers_io_QueuedInputStates_off
	[offsetof(CONTROL_QUEUEBUFFERS, io_QueuedInputStates) == 0 ? 1 : -1];
typedef char check_control_QueueBuffers_io_KeyTranslateTable_off
	[offsetof(CONTROL_QUEUEBUFFERS, io_KeyTranslateTable) == 2432 ? 1 : -1];
typedef char
	check_control_QueueBuffers_io_KeyDownTable_off[offsetof(CONTROL_QUEUEBUFFERS, io_KeyDownTable) == 3456 ? 1 : -1];
typedef char check_control_QueueBuffers_io_PolledCursorState_off
	[offsetof(CONTROL_QUEUEBUFFERS, io_PolledCursorState) == 3968 ? 1 : -1];
typedef char check_control_QueueBuffers_io_MouseEventHandle_off
	[offsetof(CONTROL_QUEUEBUFFERS, io_MouseEventHandle) == 4044 ? 1 : -1];
extern CONTROL_QUEUEBUFFERS control_QueueBuffers;

extern unsigned char io_LastKeyCode;
typedef char check_io_LastKeyCode_size[sizeof(io_LastKeyCode) == 1 ? 1 : -1];

#if defined(REBREW_GOLD)
#define io_DInputApi control_QueueBuffers.io_DInputApi
#define io_InputHwnd control_QueueBuffers.io_InputHwnd
#else
extern INPUT_SYSTEM* io_DInputApi;
typedef char check_io_DInputApi_size[sizeof(io_DInputApi) == 4 ? 1 : -1];
#endif

typedef struct IO_KEYUPBLOCK {
	unsigned char io_KeyUpTable[256];
	unsigned char reserved_100[256];
} IO_KEYUPBLOCK;
typedef char check_io_KeyUpBlock_size[sizeof(IO_KEYUPBLOCK) == 512 ? 1 : -1];
typedef char check_io_KeyUpBlock_io_KeyUpTable_off[offsetof(IO_KEYUPBLOCK, io_KeyUpTable) == 0 ? 1 : -1];
extern IO_KEYUPBLOCK io_KeyUpBlock;

typedef struct CH_STORAGE {
	void* ch_CharacterSlots[768];
	struct path_421350 ch_WalkPathState;
	unsigned char reserved_c0c[20];
	CH_ACTION_DECLARATION ch_ActionDefinitions[64];
	int ch_GridBackupLayerA[65536];
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	unsigned char reserved_de_41f20[32];
#endif
	int ch_GridBackupLayerB[65536];
	int ch_FadeSlots[48];
} CH_STORAGE;
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
typedef char check_ch_Storage_size[sizeof(CH_STORAGE) == 532480 ? 1 : -1];
typedef char check_ch_Storage_ch_CharacterSlots_off[offsetof(CH_STORAGE, ch_CharacterSlots) == 0 ? 1 : -1];
typedef char check_ch_Storage_ch_WalkPathState_off[offsetof(CH_STORAGE, ch_WalkPathState) == 3072 ? 1 : -1];
typedef char check_ch_Storage_ch_ActionDefinitions_off[offsetof(CH_STORAGE, ch_ActionDefinitions) == 3104 ? 1 : -1];
typedef char check_ch_Storage_ch_GridBackupLayerA_off[offsetof(CH_STORAGE, ch_GridBackupLayerA) == 7968 ? 1 : -1];
typedef char check_ch_Storage_ch_GridBackupLayerB_off[offsetof(CH_STORAGE, ch_GridBackupLayerB) == 270144 ? 1 : -1];
typedef char check_ch_Storage_ch_FadeSlots_off[offsetof(CH_STORAGE, ch_FadeSlots) == 532288 ? 1 : -1];
#else
typedef char check_ch_Storage_size[sizeof(CH_STORAGE) == 532448 ? 1 : -1];
typedef char check_ch_Storage_ch_CharacterSlots_off[offsetof(CH_STORAGE, ch_CharacterSlots) == 0 ? 1 : -1];
typedef char check_ch_Storage_ch_WalkPathState_off[offsetof(CH_STORAGE, ch_WalkPathState) == 3072 ? 1 : -1];
typedef char check_ch_Storage_ch_ActionDefinitions_off[offsetof(CH_STORAGE, ch_ActionDefinitions) == 3104 ? 1 : -1];
typedef char check_ch_Storage_ch_GridBackupLayerA_off[offsetof(CH_STORAGE, ch_GridBackupLayerA) == 7968 ? 1 : -1];
typedef char check_ch_Storage_ch_GridBackupLayerB_off[offsetof(CH_STORAGE, ch_GridBackupLayerB) == 270112 ? 1 : -1];
typedef char check_ch_Storage_ch_FadeSlots_off[offsetof(CH_STORAGE, ch_FadeSlots) == 532256 ? 1 : -1];
#endif
extern CH_STORAGE ch_Storage;

#endif /* SRC_DEVELOP_UNITS_UNITS_STORAGE_H */
