/* Types rebrew_globals.h names. Each was defined inside the TU that first
 * needed it, which works until the globals header is included elsewhere
 * and cannot see them. Field layouts are unchanged. No rebrew-types.toml
 * binding names this file; add one with `rebrew types bind` before relying
 * on size/native_size here. */

#ifndef REBREW_TYPES_H
#define REBREW_TYPES_H

/* rterr_entry: int num + char* text = 8 bytes. The lowercase tag is the
 * CRT-facing spelling used by data_globals.c and the g_rterrlist data row
 * (struct rterr_entry[18]); RTERR_ENTRY is the UPPER_CASE alias for new
 * code. Both name the same layout. */
struct rterr_entry { int num; char* text; };
typedef struct rterr_entry RTERR_ENTRY;

/* V5 ("old") sbh structures (winheap.h __old_sbh_*). */
typedef char            OLD_SBH_PARA[16];

/* SIZE 0x8 */
typedef struct __old_region_map
{
    int                 free_paras_in_page;
    unsigned int        last_failed_alloc;
} OLD_SBH_REGION_MAP;

/* SIZE 0x1000 */
typedef struct __old_sbh_page
{
    unsigned char *     p_starting_alloc_map;
    unsigned int        free_paras_at_start;
    unsigned char       alloc_map[241];
    unsigned char       reserved[7];
    OLD_SBH_PARA        alloc_blocks[240];
} OLD_SBH_PAGE;

/* SIZE 0x2020. Native tag is __old_sbh_region_struct (SERVERDE
 * storage row crt_old_small_block_heap); keep it so declaration
 * contracts name the evidenced struct tag. OLD_SBH_REGION is the
 * UPPER_CASE typedef (naming_conventions.md); OldSbhRegion is retained
 * as a compatibility alias for rebrew_globals.h users. */
typedef struct __old_sbh_region_struct
{
    struct __old_sbh_region_struct * p_next_region;
    struct __old_sbh_region_struct * p_prev_region;
    OLD_SBH_REGION_MAP *           p_starting_region_map;
    OLD_SBH_REGION_MAP *           p_first_uncommitted;
    OLD_SBH_PAGE *             p_pages_begin;
    OLD_SBH_PAGE *             p_pages_end;
    OLD_SBH_REGION_MAP             region_map[1025];
} OLD_SBH_REGION;
typedef OLD_SBH_REGION OldSbhRegion;

#endif /* REBREW_TYPES_H */
