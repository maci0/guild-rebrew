#include "../Develop/DieGildeAddOn/auxillary/bk_box.h"
/* Game .bss that follows the CRT's. Historical gen_bss_layout.py output; generator removed. See docs/tooling-upstream.md. */

#if defined(REBREW_SERVERDE)
/* Native clock operands put the start of this contribution on a 16-byte boundary. */
__declspec(align(16))
#else
char g_gap_10035878[8] = {0};
#endif
int gm_CurrentYear = 0;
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
unsigned char g_slot_table[2] = {0};
short gm_EntitySlotKind = 0;
int g_entity_id_field = 0;
char g_slot_table_layout_at_8[84] = {0};
int g_entity_ref_table = 0;
char g_slot_table_layout_at_96[260] = {0};
unsigned char gm_EntityOccupationCode[1] = {0};
char g_slot_table_layout_at_357 = 0;
char g_slot_table_layout_at_358 = 0;
char g_slot_table_layout_at_359 = 0;
char g_slot_table_layout_at_360[4] = {0};
unsigned int g_entity_records[1] = {0};
char g_slot_table_layout_at_368[414352] = {0};
unsigned char g_entity_base[2] = {0};
unsigned char gm_EntityKindScanEnd = 0;
char g_entity_base_layout_at_3 = 0;
#if defined(REBREW_SERVERDE)
/* PP 8-aligns arrays of 64 bytes or more; native tiles sit at +4 and +0x5c. */
__declspec(align(4))
#endif
char g_entity_base_layout_at_4[88] = {0};
#if defined(REBREW_SERVERDE)
int g_entity_base_layout_dword_at_96 = 0;
__declspec(align(4))
#endif
#if defined(REBREW_SERVERDE)
char g_gap_100978e8[2656] = {0};
#else
int gm_EntityReferenceScanEnd = 0;
char g_entity_base_layout_at_96[2656] = {0};
#endif
char gm_SeasonalMarketTables[4] = {0};
unsigned int gm_MarketSeedDst = 0;
char gm_SeasonalMarketTables_layout_at_8[8] = {0};
char* gm_MarketSlots = 0;
#if defined(REBREW_SERVERDE)
char gm_SeasonalMarketTables_alignment_at_20[4] = {0};
char gm_SeasonalMarketTables_layout_at_24[54456] = {0};
#else
char gm_SeasonalMarketTables_layout_at_20[54460] = {0};
#endif
char* g_entity_type_table = 0;
unsigned short* g_query_base = 0;
int gm_ObjectQueryTraversalDepth = 0;
char g_gap_100a8c3c[4] = {0};
unsigned char g_city_records[84] = {0};
unsigned int g_entity_slot_table[1] = {0};
char g_city_records_layout_at_88[96] = {0};
unsigned int gm_MarketSeedSrc = 0;
#if defined(REBREW_SERVERDE)
char g_city_records_alignment_at_188[4] = {0};
char g_city_records_layout_at_192[2832] = {0};
#else
char g_city_records_layout_at_188[2836] = {0};
#endif
char g_gap_100a9810[16] = {0};
char g_relationship_matrix_primary[589824] = {0};
int gm_ManufacturerPrototypeByType[25] = {0};
char g_gap_10139884[24] = {0};
int gm_ObjectQueryTraversalStackPopBase[1] = {0};
int gm_ObjectQueryTraversalStack[20488] = {0};
unsigned char* g_entity_ptr = 0;
char g_gap_1014d8c4[28] = {0};
char g_relationship_matrix_secondary[589824] = {0};
int gm_ObjektNr2MinimalHersteller[732] = {0};
char* g_item_def_table = 0;
int g_aux_entity_count = 0;
char g_gap_101de458[8] = {0};
int g_save_info[1] = {0};
unsigned char g_host_flags = 0;
char g_save_info_layout_at_5 = 0;
char g_save_info_layout_at_6 = 0;
char g_save_info_layout_at_7 = 0;
char g_save_info_layout_at_8[244] = {0};
BK_BOX* g_aux_entity_buffer = 0;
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
int g_alloc_root_name = 0;
int g_alloc_root_name_4 = 0;
char m_AllocRoot_layout_at_8[8] = {0};
int g_alloc_root_size_total = 0;
int g_alloc_root_count = 0;
int g_alloc_root_size_max = 0;
int g_alloc_root_count_max = 0;
int g_alloc_root_spare = 0;
struct ALLOC_GROUP_NODE* g_list_head = 0;
char g_gap_117640c8[24] = {0};
char err_MessageBuffer[8192] = {0};
void* err_MainWindow = 0;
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
