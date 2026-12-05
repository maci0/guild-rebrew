/* Game .bss up to the CRT's. Historical gen_bss_layout.py output; generator removed. See docs/tooling-upstream.md. */
#if !defined(REBREW_SERVERDE)
#pragma comment(linker, "/include:_memmove")
#pragma comment(linker, "/include:_srand")
#pragma comment(linker, "/include:__ftol")
#pragma comment(linker, "/include:_printf")
#pragma comment(linker, "/include:_realloc")
#pragma comment(linker, "/include:__CRT_INIT@12")
#pragma comment(linker, "/include:___initstdio")
#pragma comment(linker, "/include:__close")
#pragma comment(linker, "/include:__freebuf")
#pragma comment(linker, "/include:__stbuf")
#pragma comment(linker, "/include:_strlen")
#pragma comment(linker, "/include:__openfile")
#pragma comment(linker, "/include:__getstream")
#pragma comment(linker, "/include:__flsbuf")
#pragma comment(linker, "/include:__output")
#pragma comment(linker, "/include:__ioinit")
#pragma comment(linker, "/include:__lseek")
#pragma comment(linker, "/include:_asctime")
#pragma comment(linker, "/include:_localtime")
#pragma comment(linker, "/include:___loctotime_t")
#pragma comment(linker, "/include:__mtinitlocks")
#pragma comment(linker, "/include:__mtinit")
#pragma comment(linker, "/include:__commode")
#pragma comment(linker, "/include:__newmode")
#pragma comment(linker, "/include:__callnewh")
#pragma comment(linker, "/include:__GetLinkerVersion")
#pragma comment(linker, "/include:___sbh_heap_init")
#pragma comment(linker, "/include:__global_unwind2")
#pragma comment(linker, "/include:__NLG_Notify")
#pragma comment(linker, "/include:__except_handler3")
#pragma comment(linker, "/include:__cfltcvt_tab")
#pragma comment(linker, "/include:___setlc_active")
#pragma comment(linker, "/include:___lc_handle")
#pragma comment(linker, "/include:__pctype")
#pragma comment(linker, "/include:___mb_cur_max")
#pragma comment(linker, "/include:__write_lk")
#pragma comment(linker, "/include:_memcpy")
#pragma comment(linker, "/include:__filbuf")
#pragma comment(linker, "/include:__read")
#pragma comment(linker, "/include:__commit")
#pragma comment(linker, "/include:__setdefaultprecision")
#pragma comment(linker, "/include:__ms_p5_test_fdiv")
#pragma comment(linker, "/include:__forcdecpt")
#pragma comment(linker, "/include:__cropzeros")
#pragma comment(linker, "/include:__positive")
#pragma comment(linker, "/include:__fassign")
#pragma comment(linker, "/include:__cftoe")
#pragma comment(linker, "/include:__cftof")
#pragma comment(linker, "/include:__cftog")
#pragma comment(linker, "/include:__cfltcvt")
#pragma comment(linker, "/include:___crtLCMapStringA")
#pragma comment(linker, "/include:__isctype")
#pragma comment(linker, "/include:_strcat")
#pragma comment(linker, "/include:__setenvp")
#pragma comment(linker, "/include:__setargv")
#pragma comment(linker, "/include:___crtGetEnvironmentStringsA")
#pragma comment(linker, "/include:__FF_MSGBANNER")
#pragma comment(linker, "/include:_calloc")
#pragma comment(linker, "/include:__fcloseall")
#pragma comment(linker, "/include:__alloc_osfhnd")
#pragma comment(linker, "/include:__isatty")
#pragma comment(linker, "/include:__sopen")
#pragma comment(linker, "/include:__getbuf")
#pragma comment(linker, "/include:_wctomb")
#pragma comment(linker, "/include:__aulldiv")
#pragma comment(linker, "/include:__aullrem")
#pragma comment(linker, "/include:___dnames")
#pragma comment(linker, "/include:___tzset")
#pragma comment(linker, "/include:__lpdays")
#pragma comment(linker, "/include:__XcptActTab")
#pragma comment(linker, "/include:_gmtime")
#pragma comment(linker, "/include:_strtol")
#pragma comment(linker, "/include:_strncmp")
#pragma comment(linker, "/include:_memset")
#pragma comment(linker, "/include:__control87")
#pragma comment(linker, "/include:__controlfp")
#pragma comment(linker, "/include:_tolower")
#pragma comment(linker, "/include:__tolower_lk")
#pragma comment(linker, "/include:__ZeroTail")
#pragma comment(linker, "/include:__IncMan")
#pragma comment(linker, "/include:__RoundMan")
#pragma comment(linker, "/include:__CopyMan")
#pragma comment(linker, "/include:__FillZeroMan")
#pragma comment(linker, "/include:__IsZeroMan")
#pragma comment(linker, "/include:__ShrMan")
#pragma comment(linker, "/include:__ld12cvt")
#pragma comment(linker, "/include:__ld12tod")
#pragma comment(linker, "/include:__ld12tof")
#pragma comment(linker, "/include:__atodbl")
#pragma comment(linker, "/include:__atoflt")
#pragma comment(linker, "/include:__fptostr")
#pragma comment(linker, "/include:__fltout2")
#pragma comment(linker, "/include:___dtold")
#pragma comment(linker, "/include:__fptrap")
#pragma comment(linker, "/include:_strcmp")
#pragma comment(linker, "/include:_strcspn")
#pragma comment(linker, "/include:_strpbrk")
#else
/* Late German CRT roots follow the archive references from vfs.c. */
#pragma comment(linker, "/INCLUDE:_memmove")
#pragma comment(linker, "/INCLUDE:__beginthread")
#pragma comment(linker, "/INCLUDE:__ftol")
#pragma comment(linker, "/INCLUDE:_printf")
#pragma comment(linker, "/INCLUDE:_realloc")
#pragma comment(linker, "/INCLUDE:__CRT_INIT@12")
#pragma comment(linker, "/INCLUDE:___initstdio")
#pragma comment(linker, "/INCLUDE:__close")
#pragma comment(linker, "/INCLUDE:__freebuf")
#pragma comment(linker, "/INCLUDE:__stbuf")
#pragma comment(linker, "/INCLUDE:_strlen")
#pragma comment(linker, "/INCLUDE:__openfile")
#pragma comment(linker, "/INCLUDE:__getstream")
#pragma comment(linker, "/INCLUDE:__flsbuf")
#pragma comment(linker, "/INCLUDE:__output")
#pragma comment(linker, "/INCLUDE:__ioinit")
#pragma comment(linker, "/INCLUDE:__lseek")
#pragma comment(linker, "/INCLUDE:_asctime")
#pragma comment(linker, "/INCLUDE:_localtime")
#pragma comment(linker, "/INCLUDE:___loctotime_t")
#pragma comment(linker, "/INCLUDE:___lc_time_intl")
#pragma comment(linker, "/INCLUDE:__mtinitlocks")
#pragma comment(linker, "/INCLUDE:__mtinit")
#pragma comment(linker, "/INCLUDE:__commode")
#pragma comment(linker, "/INCLUDE:__newmode")
#pragma comment(linker, "/INCLUDE:__callnewh")
#pragma comment(linker, "/INCLUDE:__GetLinkerVersion")
#pragma comment(linker, "/INCLUDE:___sbh_heap_init")
#pragma comment(linker, "/INCLUDE:__global_unwind2")
#pragma comment(linker, "/INCLUDE:__cfltcvt_tab")
#pragma comment(linker, "/INCLUDE:___setlc_active")
#pragma comment(linker, "/INCLUDE:___lc_handle")
#pragma comment(linker, "/INCLUDE:__pctype")
#pragma comment(linker, "/INCLUDE:___mb_cur_max")
#pragma comment(linker, "/INCLUDE:__except_handler3")
#pragma comment(linker, "/INCLUDE:__write")
#pragma comment(linker, "/INCLUDE:_memcpy")
#pragma comment(linker, "/INCLUDE:__filbuf")
#pragma comment(linker, "/INCLUDE:__read")
#pragma comment(linker, "/INCLUDE:__commit")
#pragma comment(linker, "/INCLUDE:__setdefaultprecision")
#pragma comment(linker, "/INCLUDE:__ms_p5_test_fdiv")
#pragma comment(linker, "/INCLUDE:__forcdecpt")
#pragma comment(linker, "/INCLUDE:___crtLCMapStringA")
#pragma comment(linker, "/INCLUDE:__isctype")
#pragma comment(linker, "/INCLUDE:_strcpy")
#pragma comment(linker, "/INCLUDE:_calloc")
#pragma comment(linker, "/INCLUDE:__XcptActTab")
#pragma comment(linker, "/INCLUDE:__setenvp")
#pragma comment(linker, "/INCLUDE:__setargv")
#pragma comment(linker, "/INCLUDE:___crtGetEnvironmentStringsA")
#pragma comment(linker, "/INCLUDE:__FF_MSGBANNER")
#pragma comment(linker, "/INCLUDE:__fcloseall")
#pragma comment(linker, "/INCLUDE:__alloc_osfhnd")
#pragma comment(linker, "/INCLUDE:__isatty")
#pragma comment(linker, "/INCLUDE:__sopen")
#pragma comment(linker, "/INCLUDE:__getbuf")
#pragma comment(linker, "/INCLUDE:_wctomb")
#pragma comment(linker, "/INCLUDE:__aulldiv")
#pragma comment(linker, "/INCLUDE:__aullrem")
#pragma comment(linker, "/INCLUDE:__timezone")
#pragma comment(linker, "/INCLUDE:___tzset")
#pragma comment(linker, "/INCLUDE:__lpdays")
#pragma comment(linker, "/INCLUDE:_gmtime")
#pragma comment(linker, "/INCLUDE:_strtol")
#pragma comment(linker, "/INCLUDE:_strncmp")
#pragma comment(linker, "/INCLUDE:_memset")
#pragma comment(linker, "/INCLUDE:__control87")
#pragma comment(linker, "/INCLUDE:_tolower")
#pragma comment(linker, "/INCLUDE:__ZeroTail")
#pragma comment(linker, "/INCLUDE:__fptostr")
#pragma comment(linker, "/INCLUDE:__fltout2")
#pragma comment(linker, "/INCLUDE:__fptrap")
#pragma comment(linker, "/INCLUDE:_strcmp")
#pragma comment(linker, "/INCLUDE:_strcspn")
#pragma comment(linker, "/INCLUDE:_strpbrk")
#pragma comment(linker, "/INCLUDE:___crtGetStringTypeA")
#pragma comment(linker, "/INCLUDE:__setmbcp")
#pragma comment(linker, "/INCLUDE:___crtMessageBoxA")
#pragma comment(linker, "/INCLUDE:__chsize_lk")
#pragma comment(linker, "/INCLUDE:_atol")
#pragma comment(linker, "/INCLUDE:__getenv_lk")
#pragma comment(linker, "/INCLUDE:___addl")
#pragma comment(linker, "/INCLUDE:___strgtold12")
#pragma comment(linker, "/INCLUDE:_$I10_OUTPUT")
#pragma comment(linker, "/INCLUDE:___lc_time_curr")
#pragma comment(linker, "/INCLUDE:__strcmpi")
#pragma comment(linker, "/INCLUDE:__strnicmp")
#endif

#if !defined(REBREW_SERVERDE)
int m_TrackedCapacity = 0;
int g_stat1 = 0;
int m_AllocatedBlockCount = 0;
int m_PeakBytes = 0;
int g_stat4 = 0;
int m_AllocationBalance = 0;
int g_alloc_report_groups = 0;
void* g_array_ptr = 0;
#endif
#if defined(REBREW_SERVERDE)
char g_gap_10034644[32] = {0};
#else
char g_gap_10034644[36] = {0};
#endif
void* g_vfs_root = 0;
void* g_vfs_item_pool = 0;
void* g_stream_pool = 0;
char g_vfs_case_sensitive = 0;
char g_gap_10034675 = 0;
char g_gap_10034676 = 0;
char g_gap_10034677 = 0;
int vfs_OpenStreamCount = 0;
int g_connection_counter = 0;
int srv_ShutdownRequested = 0;
#if defined(REBREW_SERVERDE)
char g_gap_10034684[3456] = {0};
#else
char g_gap_10034684[3460] = {0};
#endif
int g_sequence_counter = 0;
int g_dynamic_count = 0;
char g_gap_10035410[28] = {0};
int g_next_family_index = 0;
int gm_CurrentHumanFamilyCount = 0;
int g_citizen_count = 0;
char g_gap_10035438 = 0;
unsigned char g_current_season = 0;
char g_gap_1003543a = 0;
char g_gap_1003543b = 0;
int g_active_player_count = 0;
unsigned int g_saved_dynasty_field = 0;
int g_dynasty_name = 0;
char g_dynasty_name_ready = 0;
char g_dynasty_scan_flag = 0;
char g_gap_1003544a = 0;
char g_gap_1003544b = 0;
int g_dynasty_scan_count = 0;
int g_query_limit = 0;
char gm_QueryActive = 0;
char g_gap_10035455 = 0;
char g_gap_10035456 = 0;
char g_gap_10035457 = 0;
int g_query_count = 0;
char g_query_flag1 = 0;
char g_query_flag2 = 0;
char g_query_flag3 = 0;
char g_gap_1003545f = 0;
char g_gap_10035460[4] = {0};
unsigned char* g_query_filter_base = 0;
unsigned short* gm_QueryCursor = 0;
unsigned short* g_entity_table_end = 0;
int g_save_header_aux = 0;
int g_save_header_aux_b = 0;
int g_save_extra_field[8] = {0};
