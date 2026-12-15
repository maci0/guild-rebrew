/* Layout inventory only: ranges of bytes the link already emits.
 * These extern-only views describe gaps and spans across game, CRT, and imports.
 * They are not allocations or evidence of subsystem ownership. Not included by
 * game code; named allocations use their canonical game or CRT headers.
 */
#ifndef REBREW_LAYOUT_SPANS_H
#define REBREW_LAYOUT_SPANS_H

/* .data */
extern unsigned char g_before_g_broadcast_ff[0x30];

extern unsigned char g_text_before_Sending_Broadcast[0x3];

extern unsigned char g_before_g_zlib_version[0x2];

extern unsigned char g_before_g_log_level_table[0x6];

extern unsigned char g_before_g_log_default_name[0x2];

extern unsigned char g_before_g_file_append_mode[0x3];

extern unsigned char g_before_g_crashdump_tail[0x1c];

extern unsigned char g_before_g_file_write_mode[0x1];

extern unsigned char g_text_before_error_log_banner[0x1];

extern unsigned char g_text_before_Fatal_Error_Abort_Program[0x1];

extern unsigned char g_text_before_ERROR_Handler_has_not_been[0x2];

extern unsigned char g_text_before_error_title[0x2];

extern unsigned char g_text_before_message_title[0x1];

extern unsigned char g_text_before_MESSAGE_s[0x3];

extern unsigned char g_text_before_tModule_s_Line_lu_s[0x3];

extern unsigned char g_text_before_Time_8lu_Module_s_Line[0x1];

extern unsigned char g_text_before_m_pool_alloc_tp_m_pool[0x13f8];

extern unsigned char g_before_g_default_group_name[0x8d];

extern unsigned char g_text_before_Pointer_not_freed[0x1ac];

extern unsigned char g_text_before_Unknown_winsock_error_u[0x49];

extern unsigned char g_text_before_WSAETIMEDOUT[0x3];

extern unsigned char g_text_before_WSAECONNABORTED[0x3];

extern unsigned char g_text_before_WSAEINVAL[0x1];

extern unsigned char g_text_before_WSAEMSGSIZE[0x2];

extern unsigned char g_text_before_WSAEWOULDBLOCK[0x1];

extern unsigned char g_text_before_WSAESHUTDOWN[0x1];

extern unsigned char g_text_before_WSAEOPNOTSUPP[0x2];

extern unsigned char g_text_before_WSAENOTSOCK[0x3];

extern unsigned char g_text_before_WSAENETRESET[0x3];

extern unsigned char g_text_before_WSAEINPROGRESS[0x3];

extern unsigned char g_text_before_WSAEINTR[0x3];

extern unsigned char g_text_before_WSAENOTCONN[0x2];

extern unsigned char g_text_before_WSAEFAULT[0x2];

extern unsigned char g_text_before_WSAENETDOWN[0x1];

extern unsigned char g_text_before_WSANOTINITIALISED[0x1];

extern unsigned char g_text_before_Cant_set_SO_SNDBUF[0x2];

extern unsigned char g_text_before_Cant_set_SO_RCVBUF[0x2];

extern unsigned char g_text_before_gzip_mode_rb[0x4a];

extern unsigned char g_text_before_vfs_gz_compressed_file_s_i[0x1];

extern unsigned char g_text_before_fmt_hex_length[0x3];

extern unsigned char g_text_before_This_is_Gilde_talking_can_you_h[0x9a];

extern unsigned char g_before_g_office_float_table[0x350];

extern unsigned char g_before_g_office_role_templates[0x4];

extern unsigned char g_text_before_amt_cant_load_status[0x3];

extern unsigned char g_text_before_amt_cant_load_mplayerid[0x2];

extern unsigned char g_text_before_amt_cant_load_id[0x1];

extern unsigned char g_text_before_amt_cant_load_count[0x1];

extern unsigned char g_before_g_alchemy_one[0x1];

extern unsigned char g_text_before_D_Develop_DieGildeAddOn_game_al[0x3];

extern unsigned char g_text_before_ahm_ExAllocAlchemist_array_over[0x2];

extern unsigned char g_text_before_ahm_ExAllocAlchemist_cant_find[0x2];

extern unsigned char g_before_g_alchemy_random_table[0x2];

extern unsigned char g_text_before_cm_ChkChangeBits_Invalid_actio[0x2bc];

extern unsigned char g_text_before_cm_ChkChangeBits_Invalid_Id[0x1];

extern unsigned char g_text_before_cm_ChkSetGebBesitzer_Invalid_I[0x2];

extern unsigned char g_text_before_Invalid_Commandtype_in_Execution[0x3];

extern unsigned char g_text_before_Invalid_GI_Id_for_cmdt_ALLOC_B[0x3];

extern unsigned char g_text_before_gm_AllocGebaeude_failed[0x1];

extern unsigned char g_text_before_Invalid_GI_Id_for_cmdt_ALLOC_S[0x2];

extern unsigned char g_text_before_cm_ExAllocSpieler_gm_AllocSpie[0x1];

extern unsigned char g_text_before_cm_ExChangePlayerIdentity_fail[0x37];

extern unsigned char g_text_before_cm_ExChangePlayerIdentity_exec[0x1];

extern unsigned char g_text_before_cm_ExKillSpieler_Could_not_fin[0x51b];

extern unsigned char g_text_before_ex_set_owner_missing_a[0x27];

extern unsigned char g_text_before_ex_set_owner_missing_b[0x3];

extern unsigned char g_text_before_ex_set_owner_missing_c[0x2];

extern unsigned char g_text_before_cm_ExSetWohnsitz_Residence_is[0x2];

extern unsigned char g_text_before_ex_set_home_missing_a[0x2];

extern unsigned char g_text_before_ex_set_home_missing_b[0x3];

extern unsigned char g_text_before_cm_ExSetGebUpgrade_already_hi[0x1];

extern unsigned char g_text_before_cm_ExEmployWorker_Illegal_gw[0x3];

extern unsigned char g_text_before_cm_ExKillTransporter_invalid_t[0x73];

extern unsigned char g_text_before_cm_ExCreateGeb_failed[0x2];

extern unsigned char g_text_before_cm_ExCreateGeb_Could_not_find[0x3];

extern unsigned char g_before_g_file_version[0xa8];

extern unsigned char g_before_g_plant_info_table[0x37f];

extern unsigned char g_text_before_D_Develop_DieGildeAddOn_auxilla[0x3];

extern unsigned char g_text_before_plt_SetPlantMap_Map_is_not_al[0x1];

extern unsigned char g_before_g_plant_pair_table[0x4];

extern unsigned char g_before_g_spiel_const_table[0x54];

extern unsigned char g_before_g_next_object_id[0x3];

extern unsigned char g_before_g_query_filter_extra1[0x3];

extern unsigned char g_before_g_query_filter_max_id[0x3];

extern unsigned char g_before_g_stat_table[0x1];

extern unsigned char g_text_before_fmt_player_id[0x684];

extern unsigned char g_text_before_alloc_spieler_bug[0x2];

extern unsigned char g_text_before_family_count_overflow[0x3];

extern unsigned char g_text_before_fmt_sp_id[0x1];

extern unsigned char g_text_before_alloc_spieler_array_overflow[0x2];

extern unsigned char g_before_FPinit[0x1b1];

extern unsigned char g_before_g_crt_exit_hook[0x14];

extern unsigned char g_before_g_lock_stream_table[0x4];

/* Gap 0x10031a78..0x10031aac, after the complete CRT _iob[20]. */
extern unsigned char g_before_locktable[0x34];

extern unsigned char g_before_g_old_sbh_region_head[0x8];

/* Complete CRT OldSbhRegion (0x2020 B) at 0x10031b78; the SERVER span
 * g_before_old_sbh_p_starting_region[0x201f] at 0x10031b79 views its tail.
 * That span lives in crt_region/section_spans.c, not here. */

extern unsigned char g_before_g_rterrlist[0x350];

/* The complete CRT tables own 0x10033ef0..0x10033f80 and
 * 0x10034260..0x1003430c. These views cover only the intervening gaps. */
extern unsigned char g_before_lc_time_c[0x2e0];

/* Complete CRT struct lconv owns 0x10034318..0x10034348. */
extern unsigned char g_before_lconv_c[0xc];

extern unsigned char g_before_g_panic_callback[0x2c8];

extern unsigned char g_before_g_array_count[0x3];


/* .rdata */
/* Import slots. Names with a stdcall decoration are not C
 * identifiers; the marker's metadata name is the symbol. */


extern unsigned char g_iat_after_LCMapStringA[0x4];

extern unsigned char g_iat_after_GetWindowTextA[0x4];

extern unsigned char g_iat_after_timeGetTime[0x4];

extern unsigned char g_iat_after_closesocket[0x4];


extern unsigned char g_before_g_rdata_restore[0xd48];

extern unsigned char g_before_g_type_adjustments[0x3];

extern unsigned char g_before_g_type_adjustments_secondary[0x4];

extern unsigned char g_before_g_const_2[0x4];

extern unsigned char g_before_g_const_half[0x4];


extern unsigned char g_before_g_const_8[0x4];

extern unsigned char g_before_g_c_locale_time_format[0x508];

extern unsigned char g_rdata_before_imports[0x138];

/* Linker-emitted import descriptors, name table and export directory.
 * This span is a view of the import/export bookkeeping bytes. */
extern unsigned char g_import_bookkeeping[0x879];


/* .bss */
extern unsigned char g_before_osver[0x1c];

extern unsigned char g_before_envp[0x4];

extern unsigned char g_before_pgmptr[0xc];

extern unsigned char g_before_g_crt_exit_tail_flag[0x4];

extern unsigned char g_before_C_Termination_Done[0x3];

extern unsigned char g_before_proc_attached[0xc];

extern unsigned char g_before_error_mode[0x4];

extern unsigned char g_before_g_new_handler_retry[0x8c];

extern unsigned char g_before_g_crt_module_filename[0x30];

extern unsigned char g_before_pfnMessageBoxA[0x154];

extern unsigned char g_before_g_current_year[0x34];


extern unsigned char g_before_sbh_sizeHeaderList[0x228];

extern unsigned char g_before_pioinfo[0xc];

extern unsigned char g_before_nstream[0x1018];

extern unsigned char g_bss_section_tail[0x8];

/* Known zero-fill alignment intervals; no standalone allocation. */
/* .data (continued): remaining initialized intervals, already supplied
 * by native owners. The 488-byte pool at SERVER 0x10027110 is a literal
 * pool (storage_kind literal), not a span; the 18-byte trace interval
 * at 0x1002732a mixes padding with "--> "/"??? " literals, so it stays
 * a span. */
extern unsigned char g_alignment_after_error_append_mode[1];
extern unsigned char g_alignment_after_error_path_format[2];
extern unsigned char g_error_diagnostic_literal_pool[488];
extern unsigned char g_alignment_after_error_crlf[1];
extern unsigned char g_error_trace_literal_span[18];

/* .rdata (continued) */
extern unsigned char g_alignment_after_dynasty_initial_trait_offset[4];

#endif /* REBREW_LAYOUT_SPANS_H */
