#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>
extern unsigned char* g_entity_ptr;
int gm_QueryEntities(int, ...);
int gm_FindCityItemHolder(int);
int gm_GetStorageSlotCapacity(int, int);
int gm_GetMsgField(int, int);
float gm_GetSeasonPrice(int id, unsigned char a);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4eedf0: addresses read from its body (D18) */
#define ITEM_SUPPLIER_COUNT_VA 0x8100fc
#elif defined(REBREW_GOLD)
#define ITEM_SUPPLIER_COUNT_VA 0x7e3f3c
#else
#define ITEM_SUPPLIER_COUNT_VA 0x86805c
#endif
#if defined(REBREW_GOLD)
#define SUPPLY_CANDIDATE_ENTITY_VA 0x7e4b20
#define SUPPLY_CANDIDATE_HOLDER_RECORD_VA 0x7e4b24
#define SUPPLY_CANDIDATE_HOLDER_SLOT_VA 0x7e4b28
#define SUPPLY_CANDIDATE_LIMIT_VA 0x7e4b2c
#define SUPPLY_CANDIDATE_SCORE_VA 0x7e4b30
#define SUPPLY_CANDIDATE_DIRECT_SUPPLY_FLAG_VA 0x7e4b34
#define SECOND_SUPPLY_CANDIDATE_VA 0x7e4b38
#else
#define SUPPLY_CANDIDATE_ENTITY_VA 0x868c40
#define SUPPLY_CANDIDATE_HOLDER_RECORD_VA 0x868c44
#define SUPPLY_CANDIDATE_HOLDER_SLOT_VA 0x868c48
#define SUPPLY_CANDIDATE_LIMIT_VA 0x868c4c
#define SUPPLY_CANDIDATE_SCORE_VA 0x868c50
#define SUPPLY_CANDIDATE_DIRECT_SUPPLY_FLAG_VA 0x868c54
#define SECOND_SUPPLY_CANDIDATE_VA 0x868c58
#endif
/* ADDRESS: GOLDTL 0x00503a70 */
/* ADDRESS: GOLDDETL 0x004eedf0 */
/* ADDRESS: GOLDDE 0x00500c20 */
int gm_CollectItemSuppliers(int itemId)
{
	char* p;
	int count;
	int n;
	int has_direct_supply_or_next_sort_index;
	int sort_candidate_offset;
	int holder_or_score_index;
	int query_result_or_sort_cursor;
	int candidate_limit;
	int candidate_offset;
	int t;
	int tmp[6];

	if (!lpGebaeudePROT) {
		return 1;
	}
	count = 0;
	*(int*) ITEM_SUPPLIER_COUNT_VA = count;
	n = 0x58;
	p = (char*) g_entity_ptr;
	do {
		if (*p) {
			candidate_offset = count * 0x18;
			has_direct_supply_or_next_sort_index = 0;
			*(int*) (candidate_offset + SUPPLY_CANDIDATE_ENTITY_VA) = 0;
			*(int*) (candidate_offset + SUPPLY_CANDIDATE_HOLDER_SLOT_VA) = 0;
			*(int*) (candidate_offset + SUPPLY_CANDIDATE_DIRECT_SUPPLY_FLAG_VA) = 0;
			if (p == gm_MarketEntity) {
				holder_or_score_index = gm_FindCityItemHolder(itemId);
				if (holder_or_score_index) {
					query_result_or_sort_cursor =
						gm_QueryEntities(*(int*) (holder_or_score_index + 0x14), 1, 0, itemId);
					if (query_result_or_sort_cursor) {
						candidate_offset = *(int*) ITEM_SUPPLIER_COUNT_VA * 0x18;
						*(char**) (candidate_offset + SUPPLY_CANDIDATE_ENTITY_VA) = p;
						*(int*) (candidate_offset + SUPPLY_CANDIDATE_HOLDER_RECORD_VA) = holder_or_score_index;
						*(void**) (candidate_offset + SUPPLY_CANDIDATE_HOLDER_SLOT_VA) =
							(void*) query_result_or_sort_cursor;
						candidate_limit = gm_GetMsgField(holder_or_score_index, query_result_or_sort_cursor) -
										  ((unsigned int) (gm_GetStorageSlotCapacity(
															   holder_or_score_index,
															   *(unsigned short*) query_result_or_sort_cursor
														   ) *
														   *(int*) (query_result_or_sort_cursor + 0x1c)) >>
										   2);
						count = *(int*) ITEM_SUPPLIER_COUNT_VA;
						*(volatile int*) (count * 0x18 + SUPPLY_CANDIDATE_LIMIT_VA) = candidate_limit;
						candidate_limit = candidate_limit & (candidate_limit < 0 ? -1 : 0);
						*(int*) (count * 0x18 + SUPPLY_CANDIDATE_LIMIT_VA) = candidate_limit;
						count++;
						*(int*) ITEM_SUPPLIER_COUNT_VA = count;
					}
				}
			}
			else {
				query_result_or_sort_cursor = gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0xff);
				if (query_result_or_sort_cursor) {
					query_result_or_sort_cursor =
						gm_QueryEntities(*(int*) (query_result_or_sort_cursor + 0x14), 1, 0, itemId);
					if (query_result_or_sort_cursor) {
						candidate_offset = *(int*) ITEM_SUPPLIER_COUNT_VA * 0x18;
						*(char**) (candidate_offset + SUPPLY_CANDIDATE_ENTITY_VA) = p;
						*(int*) (candidate_offset + SUPPLY_CANDIDATE_DIRECT_SUPPLY_FLAG_VA) = 1;
						has_direct_supply_or_next_sort_index = 1;
					}
				}
				holder_or_score_index = gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x2a);
				if (holder_or_score_index) {
					query_result_or_sort_cursor =
						gm_QueryEntities(*(int*) (holder_or_score_index + 0x14), 1, 0, itemId);
					if (query_result_or_sort_cursor) {
						candidate_offset = *(int*) ITEM_SUPPLIER_COUNT_VA * 0x18;
						*(char**) (candidate_offset + SUPPLY_CANDIDATE_ENTITY_VA) = p;
						*(int*) (candidate_offset + SUPPLY_CANDIDATE_HOLDER_RECORD_VA) = holder_or_score_index;
						*(void**) (candidate_offset + SUPPLY_CANDIDATE_HOLDER_SLOT_VA) =
							(void*) query_result_or_sort_cursor;
						candidate_limit = gm_GetMsgField(holder_or_score_index, query_result_or_sort_cursor) -
										  ((unsigned int) (gm_GetStorageSlotCapacity(
															   holder_or_score_index,
															   *(unsigned short*) query_result_or_sort_cursor
														   ) *
														   *(int*) (query_result_or_sort_cursor + 0x1c)) >>
										   2);
						count = *(int*) ITEM_SUPPLIER_COUNT_VA;
						*(volatile int*) (count * 0x18 + SUPPLY_CANDIDATE_LIMIT_VA) = candidate_limit;
						candidate_limit = candidate_limit & (candidate_limit < 0 ? -1 : 0);
						*(int*) (count * 0x18 + SUPPLY_CANDIDATE_LIMIT_VA) = candidate_limit;
						count++;
						*(int*) ITEM_SUPPLIER_COUNT_VA = count;
					}
					else if (has_direct_supply_or_next_sort_index) {
						count = *(int*) ITEM_SUPPLIER_COUNT_VA;
						count++;
						*(int*) ITEM_SUPPLIER_COUNT_VA = count;
					}
				}
				else if (has_direct_supply_or_next_sort_index) {
					count = *(int*) ITEM_SUPPLIER_COUNT_VA;
					count++;
					*(int*) ITEM_SUPPLIER_COUNT_VA = count;
				}
			}
			count = *(int*) ITEM_SUPPLIER_COUNT_VA;
		}
		p += 0xa9;
	} while (--n);
	holder_or_score_index = 0;
	if (count > 0) {
		p = (char*) SUPPLY_CANDIDATE_SCORE_VA;
		do {
			*(float*) p = gm_GetSeasonPrice(itemId, gm_ActiveTownIndex) * *(float*) (*(int*) (p - 0x10) + 0x49);
			holder_or_score_index++;
			p += 0x18;
		} while (holder_or_score_index < *(int*) ITEM_SUPPLIER_COUNT_VA);
		count = *(int*) ITEM_SUPPLIER_COUNT_VA;
	}
	if (count > 0) {
		has_direct_supply_or_next_sort_index = 1;
		sort_candidate_offset = 0;
		while (has_direct_supply_or_next_sort_index - 1 < count) {
			if (has_direct_supply_or_next_sort_index < count) {
				query_result_or_sort_cursor = sort_candidate_offset + SECOND_SUPPLY_CANDIDATE_VA;
				for (t = count - has_direct_supply_or_next_sort_index; t; --t) {
					if (*(float*) (query_result_or_sort_cursor + 0x10) >
						*(float*) (sort_candidate_offset + SUPPLY_CANDIDATE_SCORE_VA)) {
						memcpy(tmp, (void*) (sort_candidate_offset + SUPPLY_CANDIDATE_ENTITY_VA), 0x18);
						memcpy(
							(void*) (sort_candidate_offset + SUPPLY_CANDIDATE_ENTITY_VA),
							(void*) query_result_or_sort_cursor,
							0x18
						);
						memcpy((void*) query_result_or_sort_cursor, tmp, 0x18);
					}
					query_result_or_sort_cursor += 0x18;
				}
			}
			has_direct_supply_or_next_sort_index++;
			sort_candidate_offset += 0x18;
		}
	}
	return 0;
}
