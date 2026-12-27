#define REBREW_BSS_LATE_CLOCK
#include "../Develop/DieGildeAddOn/auxillary/bk_box.h"
#include "../Develop/DieGildeAddOn/game/game_storage.h"
#include "../Develop/Units/m_alloc/group_node.h"
#include "../Develop/Units/units_storage.h"
/* Game .bss that follows the CRT's. Historical gen_bss_layout.py output; generator removed. See docs/tooling-upstream.md. */

char g_gap_10035878[8] = {0};
int gm_ClockTimestampNow = 0;
unsigned short gm_CurrentHour = 0;
char g_gap_10035886 = 0;
char g_gap_10035887 = 0;
int gm_ClockMinuteSecondSlice = 0;
short gm_ClockSecondHighWord = 0;
char g_gap_1003588e = 0;
char g_gap_1003588f = 0;
#if !defined(REBREW_SERVERDE)
char g_gap_10035890[16] = {0};
#endif
unsigned char spiel_ActorSlots[2] = {0};
short gm_EntitySlotKind = 0;
int g_entity_id_field = 0;
char g_slot_table_layout_at_8[84] = {0};
int g_entity_ref_table = 0;
char g_slot_table_layout_at_96[260] = {0};
char g_slot_table_layout_at_356[4] = {0};
char g_slot_table_layout_at_360[414362] = {0};
unsigned char gm_EntityKindScanEnd = 0;
char g_slot_table_layout_at_414723 = 0;
char g_slot_table_layout_at_414724[4] = {0};
char g_slot_table_layout_at_414728[2744] = {0};
SPIEL_MARKETCOREAREA spiel_MarketCoreArea = {0};
GM_QUERYBASEREGISTRY gm_QueryBaseRegistry = {0};
char g_gap_100a8c3c[4] = {0};
GM_TOWNBASEBLOCK gm_TownBaseBlock = {0};
SPIEL_DIPLOMACYRECORDS spiel_DiplomacyRecords = {0};
SPIEL_BUILDINGSTATEDATA spiel_BuildingStateData = {0};
SPIEL_DIPLOMACYDELTASTORE spiel_DiplomacyDeltaStore = {0};
char* lpObjektePROT = 0;
int g_aux_entity_count = 0;
char g_gap_101de458[8] = {0};
int g_save_info[1] = {0};
unsigned char g_host_flags = 0;
char g_save_info_layout_at_5 = 0;
char g_save_info_layout_at_6 = 0;
char g_save_info_layout_at_7 = 0;
char g_save_info_layout_at_8[244] = {0};
BK_BOX* gm_AuxEntityBuffer = 0;
int g_recv_game_buffer = 0;
char g_gap_101de564[28] = {0};
unsigned char ls_SaveSessionState[24] = {0};
char g_gap_101de598[8] = {0};
char amt_OfficeSlots[1008] = {0};
char g_gap_101de990[16] = {0};
char srv_ConfigPathBuffer[260] = {0};
char g_gap_101deaa4[28] = {0};
char srv_DownloadState[44] = {0};
int srv_ListenSocket = 0;
unsigned int srv_NextSimulationTickTime = 0;
char g_gap_101deaf4[12] = {0};
unsigned char srv_ConnectionSlots[20] = {0};
unsigned int srv_FirstConnectionSocket = 0;
char g_connections_layout_at_24[20058888] = {0};
unsigned int srv_OverflowConnectionFlags = 0;
#if defined(REBREW_SERVERDE)
char g_gap_114fca08[2507356] = {0};
#else
char g_connections_layout_at_20058916[2507360] = {0};
#endif
int srv_MaxPlayers = 0;
int srv_ListenPort = 0;
int cm_NextActionChainId = 0;
int srv_AllPlayersSynced = 0;
void* srv_ThreadHandle = 0;
char g_gap_11764098[8] = {0};
struct ALLOC_GROUP_NODE m_AllocRoot = {0};
char g_gap_117640c8[24] = {0};
ERROR_STORAGE Error_Storage = {0};
char g_gap_117660e4[28] = {0};
char err_LogPath[260] = {0};
void* err_OutputHandle = 0;
#if defined(REBREW_SERVERDE)
unsigned char _dpad_1009aca4[88];
unsigned char _dpad_100a8cfc[2832];
#else
unsigned char _dpad_1009aca4[88];
unsigned char _dpad_100a8cfc[2836];
#endif
