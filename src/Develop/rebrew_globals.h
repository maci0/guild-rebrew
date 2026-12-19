/* Historical generated declarations; review with current `rebrew data` tools.
 * Current identities live in managed rebrew-data.toml; see docs/data-ownership.md.
 * Generated: 2026-09-11T12:21:04+00:00
 */

#ifndef REBREW_GLOBALS_H
#define REBREW_GLOBALS_H

#include "rebrew_types.h"

/* .data */
/* Server keeps three log levels; the client (GOLDTL/GOLD) keeps twelve.
 * Sizes differ genuinely per target; see error-contract-evidence. */
#if defined(REBREW_SERVER)
/* ADDRESS: SERVER 0x10027078 */
extern int g_log_level_table[3]; /* 0x10027078 */
/* ADDRESS: SERVER 0x10027084 */
extern char g_log_format_table[96]; /* 0x10027084, three 0x20-byte names */
#else
/* ADDRESS: GOLDTL 0x00677918 */
/* ADDRESS: GOLD 0x005f6d48 */
extern int g_log_level_table[12]; /* 0x677918 */
/* ADDRESS: GOLDTL 0x00677948 */
/* ADDRESS: GOLD 0x005f6d78 */
extern char g_log_format_table[384]; /* 0x677948, twelve 0x20-byte names */
#endif
extern char g_log_newline[2]; /* 0x100270E4 */
#if defined(REBREW_SERVER)
extern char g_log_default_name[13]; /* 0x100270E8 */
#else
extern char g_log_default_name[12]; /* 0x677acc */
#endif
extern char g_crash_newline[3];              /* 0x10027314, "\r\n" literal */
extern char g_crash_space[2];                /* 0x10027328, " " literal */
extern char s_m_alloc_header[35];            /* 0x10028888, m_alloc.c path literal */
extern char s_Pointer_not_freed[24];         /* 0x10028AEC, "-> Pointer not freed:%s" literal */
extern char s_Memory_Shutdown_Anomaly[92];   /* 0x10028B04, memory-shutdown literal */
extern char s_m_pool_alloc_tp_m_pool[24];    /* 0x10028B60 */
extern char s_m_pool_get_free_tp_m_pool[27]; /* 0x10028B78 */
/* No g_data_restore_gap: 0x1002A000 is interior text, not storage. */
extern char s_ahm_AllocAhmInfo[]; /* 0x1002A0F8 */
/* ADDRESS: SERVER 0x1002c3f4 */
extern int cm_GameSpeedIndex; /* 0x1002C3F4 */
extern int ls_FileVersion;    /* 0x1002D4EC */
/* ADDRESS: SERVER 0x1002d4f0 */
extern char ls_LegacyTitle[];             /* 0x1002D4F0 */
extern int gm_MarketDefaults[2720];       /* 0x1002DDE0 */
extern unsigned char gm_QueryFilterState; /* 0x10030B9E */
#define REBREW_CRT_PART 1
#include "crt_globals.h"
#undef REBREW_CRT_PART
/* No g_lock_stream_table here: 0x100317F8 is _iob FILE[20] (stock LIBCMT
 * _file.obj, 640 B, SERVER.0x100317f8 object). The former char decl was an
 * unused one-byte view of _iob[0], not a separate allocation. */
#define REBREW_CRT_PART 2
#include "crt_globals.h"
#undef REBREW_CRT_PART
/* ADDRESS: SERVER 0x10034618 */
extern unsigned int g_log_mode_flags; /* 0x10034618 */
extern int m_TrackedSlotCapacity;     /* 0x10034624 */
extern int m_AllocatedBytes;          /* 0x10034628 */
extern int m_AllocatedBlockCount;     /* 0x1003462C */
extern int m_PeakBytes;               /* 0x10034630 */

extern int m_PeakBlockCount;         /* 0x10034634 */
extern int m_ReportGroupsOnShutdown; /* 0x1003463C */
#ifdef REBREW_SERVER
extern void* m_TrackedSlotArray; /* 0x10034640 */
#endif
extern int srv_ConnectionIdCounter; /* 0x1003467C, connection counter */
/* ADDRESS: SERVER 0x10034680 */
extern int srv_ShutdownRequested;               /* 0x10034680 */
extern char gm_QueryActive;                     /* 0x10035454 */
extern int gm_ObjectQueryVisitedCount;          /* 0x10035458 */
extern char gm_ObjectQueryScanArray;            /* 0x1003545C */
extern char gm_ObjectQueryIncludeChildren;      /* 0x1003545D */
extern char gm_ObjectQueryAllowUnfilteredMatch; /* 0x1003545E */
extern unsigned short* gm_QueryCursor;          /* 0x10035468 */
extern int gm_CurrentYear;                      /* 0x10035880 */
/* ADDRESS: SERVER 0x10035884 */

extern unsigned short gm_CurrentHour; /* 0x10035884 */
/* ADDRESS: SERVER 0x10035888 */
extern int gm_ClockMinuteSecondSlice; /* 0x10035888 */
/* ADDRESS: SERVER 0x1003588c */
extern short gm_ClockSecondHighWord; /* 0x1003588C */
/* ADDRESS: SERVER 0x1009aca0 */
extern unsigned char g_entity_base[]; /* 0x1009ACA0 */
/* ADDRESS: SERVER 0x100a8c30 */
extern char* g_entity_type_table;                   /* 0x100A8C30 */
extern unsigned short* g_query_base;                /* 0x100A8C34 */
extern int gm_ObjectQueryTraversalDepth;            /* 0x100A8C38 */
extern unsigned char* g_entity_ptr;                 /* 0x1014D8C0 */
extern char* g_item_def_table;                      /* 0x101DE450 */
extern char g_office_slots[0x3f0];                  /* 0x101DE5A0 */
extern int srv_ListenSocket;                        /* 0x101DEAEC, listen socket */
extern unsigned char srv_ConnectionSlots[22566276]; /* 0x101DEB00, 9 slots, stride 0x264264, end 0x11764084 */
/* ADDRESS: SERVER 0x11764088 */
extern int srv_ListenPort;     /* 0x11764088 */
extern char g_log_buffer[260]; /* 0x11766100, MAX_PATH; ends at g_log_file_handle 0x11766204 */
extern int g_log_file_handle;  /* 0x11766204 */

/* .rdata */
/* ADDRESS: SERVER 0x100241a0 */
extern const unsigned long crc_table[256]; /* 0x100241A0; zlib crc32.c owns storage */
/* No g_rdata_restore: 0x100252E8 is unz_copyright (zlib), not a restore span. */
extern double gm_InitialExtraTraitBias; /* 0x10025688 */
/* ADDRESS: SERVER 0x100256a4 */

extern const float gm_CharacterStatScale; /* 0x100256A4 */
/* 0x100256A8 is g_const_neg_1_0 (SERVER.0x100256a8, const float 4 B, defined
 * in game_float_constants.c; declared in game/entity.h). The former
 * g_const_neg_1_0f spelling here had no row and no user. */
extern double gm_InitialAttributeScale; /* 0x100256D0 */
/* ADDRESS: SERVER 0x10025718 */
extern int cm_GameSpeedTickMs[5];                /* 0x10025718 */
extern float g_const_42_0;                       /* 0x100257BC */
extern float gv_WorkerStatSeedStep;              /* 0x100257C0 */
extern double g_const_half;                      /* 0x100257D0 */
extern double g_const_0_2;                       /* 0x10025810 */
extern float gm_ChildBaselineDecayWeight;        /* 0x10025F88 */
extern double gm_InitialExtraTraitScale;         /* 0x10025F90 */
extern double gm_InitialTraitThirdComponentBase; /* 0x10025F98 */
extern double gm_ItemMakerWeightReciprocal;      /* 0x10025FA0 */
extern float gm_ItemMakerWeightBase;             /* 0x10025FA8 */
extern float gm_ItemPriceCacheWriteScale;        /* 0x10025FAC */
extern float gm_ItemPriceResultMultiplier;       /* 0x10025FB0 */
extern float gm_ItemPriceKind3CachedMultiplier;  /* 0x10025FB4 */
extern float gm_ItemPricePercentToRatio;         /* 0x10025FB8 */
extern float g_const_1_over_32767;               /* 0x10025FBC */

/* .bss */
#define REBREW_CRT_PART 3
#include "crt_globals.h"
#undef REBREW_CRT_PART
/* ADDRESS: SERVER 0x11764084 */
extern int srv_MaxPlayers; /* 0x11764084 */
/* ADDRESS: SERVER 0x1176408c */
extern int cm_NextActionChainId; /* 0x1176408C */
/* ADDRESS: SERVER 0x11764094 */
extern void* srv_ThreadHandle; /* 0x11764094 */
#define REBREW_CRT_PART 4
#include "crt_globals.h"
#undef REBREW_CRT_PART

/* ADDRESS: SERVER 0x10034638 */
extern int m_AllocationBalance;
extern int g_entity_id_field;       /* 0x100358A4 */
extern int g_entity_ref_table;      /* 0x100358FC */
extern char gm_EntityKindScanEnd[]; /* 0x1009ACA2 */
#if !defined(REBREW_SERVERDE)
extern int gm_EntityReferenceScanEnd; /* 0x1009ACFC */
#endif
extern char* gm_MarketSlots;               /* 0x1009B770 */
extern unsigned int g_entity_slot_table[]; /* 0x100A8C94 */
/* Download fields are views of srv_DownloadState (download_state.h);
 * declare the backing object there, not these alias names here. */
/* MSVC 6 /O2 orders instructions in spiel.c's gm_ObjectsAvailble and gm_AllocSpieler differently
 * without these four declarations in the translation unit (server.dll differs by 12 bytes), so keep
 * them in the server build wherever download_state.h's field macros are not in effect. */
#if defined(REBREW_SERVER) && !defined(g_download_total_size)
extern unsigned int g_download_total_size;     /* 0x101DEAC0 srv_DownloadState.total_size view */
extern unsigned int srv_DownloadReceivedBytes; /* 0x101DEAC4 */
extern unsigned int g_download_slots[8];       /* 0x101DEAC8 */
extern unsigned int g_download_buffer;         /* 0x101DEAE8 */
#endif
extern unsigned int srv_FirstConnectionSocket;   /* 0x101DEB14 */
extern unsigned int srv_OverflowConnectionFlags; /* 0x114FFE20, overflow slot */
extern int g_list_head;                          /* 0x117640C4 */
extern int g_alloc_root_count;
extern int g_alloc_root_size_total;
extern int g_alloc_root_count_max;
extern int g_alloc_root_size_max;
extern int g_alloc_root_spare;
/* No g_alloc_root_name int: m_AllocRoot (40 B) owns the base; name fields are its members. */
extern int g_alloc_root_name_4;

#endif /* REBREW_GLOBALS_H */
