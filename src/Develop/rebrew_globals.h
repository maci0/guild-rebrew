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
extern char ls_LegacyTitle[];                       /* 0x1002D4F0 */
extern unsigned int gm_ProducerInitDataTable[2720]; /* 0x1002DDE0 */
extern unsigned char gm_QueryFilterState;           /* 0x10030B9E */
extern void* _FPinit;                               /* 0x100317D8, first init fnptr */
/* No g_lock_stream_table here: 0x100317F8 is _iob FILE[20] (stock LIBCMT
 * _file.obj, 640 B, SERVER.0x100317f8 object). The former char decl was an
 * unused one-byte view of _iob[0], not a separate allocation. */
extern struct rterr_entry g_rterrlist[18]; /* 0x10033EF0, _NMSG_WRITE runtime-error table (0x1001fe31) */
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
extern void (*g_crt_exit_hook)(int);              /* 0x100317F0, _exit hook fnptr */
extern int __tlsindex;                            /* 0x10031B6C, TLS index */
extern char g_old_sbh_region_head;                /* 0x10031B78, block allocator region-list head node */
extern OldSbhRegion* __old_sbh_p_starting_region; /* 0x10033B98, __old_sbh_p_starting_region (V5 sbh rover) */
extern unsigned int g_block_alloc_threshold;      /* 0x10033B9C, block alloc threshold (allocator mode 2) */
extern unsigned int _osver;                       /* 0x100354B4, OS version dword (GetVersion) */
extern unsigned int _winver;                      /* 0x100354B8, (major << 8) | minor */
extern unsigned int _winmajor;                    /* 0x100354BC, OS major */
extern unsigned int _winminor;                    /* 0x100354C0, OS minor */
extern int __argc;                                /* 0x100354C4 */
extern char** __argv;                             /* 0x100354C8 */
extern char** __envp;                             /* 0x100354D0 */
extern char* _pgmptr;                             /* 0x100354E0 */
extern char g_crt_exit_tail_flag;                 /* 0x100354E8, 0x1001bb4c tail flag */
extern int _C_Termination_Done;                   /* 0x100354EC, _cexit-already-ran flag */
extern int __proc_attached;                       /* 0x100354FC, __CRT_INIT attach/detach refcount */
extern void* _aenvptr;                            /* 0x10035500, environment strings ptr */
extern int __error_mode;                          /* 0x10035508, __amsg_exit report-mode flag */
extern int __app_type;                            /* 0x1003550C, __amsg_exit report-mode flag 2 */
extern int g_new_handler_retry;                   /* 0x1003559C, new-handler retry flag (_callnewh) */
extern void* g_new_handler;                       /* 0x100355A0, _pnhheap new-handler fnptr (0x1001d238) */
extern int __old_sbh_decommitable_pages;          /* 0x100355A4, fully-free page count (SBH) */
extern char g_crt_module_filename[0x104];         /* 0x100355D8, module filename buffer (0x104) */
extern int g_crt_env_mode;                        /* 0x100356DC, env mode: 0=uninit, 1=W, 2=A */
extern void (*g_crt_runtime_error_hook)(void);    /* 0x100356E0, _crt_runtime_error user hook (0x1001fdf8) */
extern void* pfnMessageBoxA;                      /* 0x10035838, cached MessageBoxA proc (0x10022107) */
extern void* pfnGetActiveWindow;                  /* 0x1003583C, cached GetActiveWindow proc (0x10022107) */
extern void* pfnGetLastActivePopup;               /* 0x10035840, cached GetLastActivePopup proc (0x10022107) */
/* ADDRESS: SERVER 0x11764084 */
extern int srv_MaxPlayers; /* 0x11764084 */
/* ADDRESS: SERVER 0x1176408c */
extern int cm_NextActionChainId; /* 0x1176408C */
/* ADDRESS: SERVER 0x11764094 */
extern void* srv_ThreadHandle;             /* 0x11764094 */
extern int __sbh_sizeHeaderList;           /* 0x11766430, __sbh_sizeHeaderList - allocated header-list size */
extern int __sbh_indGroupDefer;            /* 0x11766434, __sbh_indGroupDefer - deferred group index */
extern void* __sbh_pHeaderScan;            /* 0x11766438, pool: region scan cursor (ptr into array) */
extern void* __sbh_pHeaderDefer;           /* 0x1176643C, __sbh_pHeaderDefer - deferred group header */
extern int __sbh_cntHeaderList;            /* 0x11766440, pool: region count */
extern void* __sbh_pHeaderList;            /* 0x11766444, pool: region descriptor array */
extern unsigned int g_max_pool_alloc_size; /* 0x11766448, max pool allocation size (allocator mode 3) */
extern void* _crtheap;                     /* 0x1176644C, process heap handle */
extern int __active_heap;                  /* 0x11766450, allocator mode: 3=pool, 2=block */
extern void* __pioinfo[0x40];              /* 0x11766460, LIBCMT COMMON ___pioinfo, 64 ioinfo block pointers */
/* No __nfile: 0x11766560 is _nhandle (LIBCMT _nhandle.obj). */
extern void** __piob; /* 0x11766564, LIBCMT COMMON ___piob, per-handle file table - __flsall/_fcloseall walk this */
extern int __nstream; /* 0x11767580, tracked-block (stream) table count */
extern void* _acmdln; /* 0x11767584, GetCommandLineA result */
extern int(__stdcall* g_dllmain_user_handler)(void*, unsigned int, void*); /* 0x11767588, DllMain user handler fnptr */
extern int g_envp_built;                                                   /* 0x1176758C, __envp built flag */
extern int g_cmdline_parsed;                                               /* 0x11767590, cmdline/env parsed flag */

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
