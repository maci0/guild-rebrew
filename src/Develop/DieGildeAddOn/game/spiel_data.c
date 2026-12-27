#ifdef REBREW_SERVER
#include "../../game_structs.h"

/* spiel.c's initialised globals, 0x1002dd48..0x10030eec, in reference order.
 *
 * The original spiel.c emits all of its named data ahead of its string
 * literals, which start at 0x10030eec with gm_InitObjektHersteller's.  This
 * tree splits spiel.c across many files, each of which would emit its own
 * named data after the literals of the files linked before it, so the block
 * lives in this data-only TU, ordered just ahead of gm_InitObjektHersteller
 * via --first-va (CMakeLists.txt).  Readers reach most of it through raw
 * addresses or the names below.  Client builds define their matching block
 * directly in spiel.c.
 */

/* IEEE-754 encodings of float hour/severity values in the word array below. */
#define F32_0 0x00000000
#define F32_3 0x40400000
#define F32_5 0x40a00000
#define F32_7 0x40e00000
#define F32_8 0x41000000
#define F32_9 0x41100000
#define F32_10 0x41200000
#define F32_12 0x41400000
#define F32_15 0x41700000
#define F32_19 0x41980000
#define F32_20 0x41a00000
#define F32_21 0x41a80000
#define F32_40 0x42200000
#define AFFLICTION_FLAG_01 0x01
#define AFFLICTION_FLAG_04 0x04
#define AFFLICTION_FLAG_08 0x08
#define AFFLICTION_FLAG_10 0x10

/* Two four-season hour arrays followed by ten kind records. */
unsigned int gm_SeasonHoursAndAfflictionKinds[38] = {
	F32_8,
	F32_7,
	F32_8,
	F32_9, /* opening hours (4 seasons) */
	F32_20,
	F32_21,
	F32_20,
	F32_19, /* closing hours (4 seasons) */

	/* kind, IEEE-754 float value, flags */
	0,
	F32_0,
	AFFLICTION_FLAG_01,
	1,
	F32_40,
	AFFLICTION_FLAG_10,
	2,
	F32_15,
	AFFLICTION_FLAG_10,
	3,
	F32_20,
	AFFLICTION_FLAG_10,
	4,
	F32_10,
	AFFLICTION_FLAG_04,
	5,
	F32_0,
	AFFLICTION_FLAG_08,
	6,
	F32_8,
	AFFLICTION_FLAG_08,
	7,
	F32_5,
	AFFLICTION_FLAG_08,
	8,
	F32_3,
	AFFLICTION_FLAG_04,
	9,
	F32_12,
	AFFLICTION_FLAG_10,
};
#undef F32_0
#undef F32_3
#undef F32_5
#undef F32_7
#undef F32_8
#undef F32_9
#undef F32_10
#undef F32_12
#undef F32_15
#undef F32_19
#undef F32_20
#undef F32_21
#undef F32_40
#undef AFFLICTION_FLAG_01
#undef AFFLICTION_FLAG_04
#undef AFFLICTION_FLAG_08
#undef AFFLICTION_FLAG_10

/* 0x80-byte producer records; gm_Open copies all 0x2a80 bytes, gm_AllocRaum
 * walks them up to 0x10030860. */
/* IEEE-754 encodings of the rates in the original word array. */
#define RATE_1 0x3f800000
#define RATE_1_2 0x3f99999a
#define RATE_1_5 0x3fc00000
#define RATE_2 0x40000000
#define RATE_3 0x40400000
#define RATE_4 0x40800000
#define RATE_5 0x40a00000
#define RATE_6 0x40c00000
#define RATE_7 0x40e00000
#define RATE_8 0x41000000
#define RATE_10 0x41200000
#define RATE_12 0x41400000
#define RATE_13 0x41500000
#define RATE_15 0x41700000
#define RATE_18 0x41900000
#define RATE_20 0x41a00000
#define RATE_25 0x41c80000
#define RATE_26 0x41d00000
#define RATE_28 0x41e00000
#define RATE_30 0x41f00000
#define RATE_38 0x42180000
#define RATE_40 0x42200000
#define RATE_46 0x42380000
#define RATE_50 0x42480000
#define RATE_60 0x42700000

#define ENTRY(kind, rate) kind, rate
#define NO_ENTRY 0, 0
#define PRODUCER(id, rate, field_0c, supply_stock, target, first, second, third, fourth)                               \
	id, 0, rate, field_0c, 0, 0, 0, 0, 0, 0, 0, 0, supply_stock, 0, 0, target, first, second, third, fourth, 0, 0, 0,  \
		0, 0, 0, 0, 0
unsigned int gm_ProducerInitDataTable[2720] = {
	PRODUCER(0x1d4, RATE_5, 0, 15, 0x092, ENTRY(18, RATE_12), ENTRY(21, RATE_12), ENTRY(7, RATE_6), NO_ENTRY),
	PRODUCER(0x155, RATE_6, 0, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x156, RATE_3, 0, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x157, RATE_2, 40, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x158, RATE_1_5, 40, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x159, RATE_1_2, 80, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x15a, RATE_1, 80, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1d5, RATE_20, 0, 15, 0x092, ENTRY(21, 0), ENTRY(14, RATE_6), ENTRY(8, RATE_12), ENTRY(22, RATE_6)),
	PRODUCER(0x15b, RATE_6, 0, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x15c, RATE_3, 0, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x15d, RATE_2, 40, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x15e, RATE_1_5, 40, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x15f, RATE_1_2, 80, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x160, RATE_1, 80, 0, 0x092, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1d6, RATE_10, 0, 15, 0x093, ENTRY(18, RATE_6), ENTRY(21, RATE_6), ENTRY(20, RATE_6), ENTRY(7, RATE_6)),
	PRODUCER(0x161, RATE_6, 0, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x162, RATE_3, 0, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x163, RATE_2, 40, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x164, RATE_1_5, 40, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x165, RATE_1_2, 80, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x166, RATE_1, 80, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1d7, RATE_20, 0, 15, 0x094, ENTRY(18, RATE_6), ENTRY(21, RATE_6), ENTRY(20, RATE_6), ENTRY(7, RATE_6)),
	PRODUCER(0x16d, RATE_6, 0, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x16e, RATE_3, 0, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x16f, RATE_2, 40, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x170, RATE_1_5, 40, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x171, RATE_1_2, 80, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x172, RATE_1, 80, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1d8, RATE_10, 0, 15, 0x094, ENTRY(18, RATE_7), ENTRY(20, RATE_6), ENTRY(7, RATE_5), ENTRY(14, RATE_6)),
	PRODUCER(0x173, RATE_6, 0, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x174, RATE_3, 0, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x175, RATE_2, 40, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x176, RATE_1_5, 40, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x177, RATE_1_2, 80, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x178, RATE_1, 80, 0, 0x094, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1d9, RATE_10, 0, 15, 0x093, ENTRY(14, RATE_7), ENTRY(8, RATE_7), ENTRY(22, RATE_7), NO_ENTRY),
	PRODUCER(0x179, RATE_12, 0, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x17a, RATE_6, 0, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x17b, RATE_2, 40, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x17c, RATE_1_5, 40, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x17d, RATE_1_2, 80, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x17e, RATE_1, 80, 0, 0x093, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1d0, RATE_50, -1, 15, 0x095, ENTRY(18, RATE_26), ENTRY(21, RATE_8), ENTRY(14, RATE_4), ENTRY(8, RATE_6)),
	PRODUCER(0x1d1, RATE_30, 0, 10, 0x095, ENTRY(18, RATE_10), ENTRY(21, RATE_10), NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1d2, RATE_20, 0, 10, 0x095, ENTRY(18, RATE_2), ENTRY(21, RATE_2), ENTRY(20, RATE_8), ENTRY(7, RATE_4)),
	PRODUCER(0x1d3, RATE_20, 0, 10, 0x095, ENTRY(18, RATE_2), ENTRY(20, RATE_2), NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1ca, RATE_20, 0, 20, 0x095, ENTRY(21, RATE_26), ENTRY(7, RATE_38), NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1cb, RATE_15, 0, 20, 0x095, ENTRY(21, RATE_28), ENTRY(7, RATE_26), NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1cc, RATE_20, 0, 20, 0x095, ENTRY(18, RATE_8), ENTRY(21, RATE_20), ENTRY(20, RATE_4), NO_ENTRY),
	PRODUCER(0x1cd, RATE_50, 0, 20, 0x095, ENTRY(20, RATE_18), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1ce, RATE_40, 0, 20, 0x095, ENTRY(20, RATE_28), ENTRY(8, RATE_2), NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1cf, RATE_25, 0, 20, 0x095, ENTRY(20, RATE_8), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1da, RATE_50, 0, 15, 0x097, ENTRY(7, RATE_12), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x167, RATE_6, 0, 0, 0x097, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x168, RATE_3, 0, 0, 0x097, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x169, RATE_2, 40, 0, 0x097, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x16a, RATE_1_5, 40, 0, 0x097, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x16b, RATE_1_2, 80, 0, 0x097, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x16c, RATE_1, 80, 0, 0x097, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1c7, RATE_50, 0, 40, 0x096, ENTRY(14, RATE_13), ENTRY(8, RATE_13), NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1c8, RATE_10, 0, 30, 0x096, ENTRY(22, RATE_46), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x1c9, RATE_10, 0, 30, 0x096, ENTRY(22, RATE_50), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x2ae, RATE_10, 0, 30, 0x096, ENTRY(32, RATE_60), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x000, RATE_25, 0, 20, 0x000, ENTRY(0, RATE_8), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x228, RATE_50, 0, 15, 0x2db, ENTRY(29, RATE_12), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x229, RATE_6, 0, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x22a, RATE_3, 0, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x22b, RATE_2, 40, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x22c, RATE_1_5, 40, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x22d, RATE_1_2, 80, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x22e, RATE_1, 80, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x2b1, RATE_50, 0, 15, 0x096, ENTRY(32, RATE_12), NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x2b2, RATE_6, 0, 0, 0x096, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x2b3, RATE_3, 0, 0, 0x096, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x2b4, RATE_2, 40, 0, 0x096, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x2b5, RATE_1_5, 40, 0, 0x096, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x2b6, RATE_1_2, 80, 0, 0x096, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x2b7, RATE_1, 80, 0, 0x096, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x296, RATE_50, 0, 15, 0x2db, ENTRY(32, RATE_12), ENTRY(31, RATE_12), NO_ENTRY, NO_ENTRY),
	PRODUCER(0x297, RATE_6, 0, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x298, RATE_3, 0, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x299, RATE_2, 40, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x29a, RATE_1_5, 40, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x29b, RATE_1_2, 80, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
	PRODUCER(0x29c, RATE_1, 80, 0, 0x2db, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY),
};
#undef PRODUCER
#undef NO_ENTRY
#undef ENTRY
#undef RATE_1
#undef RATE_10
#undef RATE_12
#undef RATE_13
#undef RATE_15
#undef RATE_18
#undef RATE_1_2
#undef RATE_1_5
#undef RATE_2
#undef RATE_20
#undef RATE_25
#undef RATE_26
#undef RATE_28
#undef RATE_3
#undef RATE_30
#undef RATE_38
#undef RATE_4
#undef RATE_40
#undef RATE_46
#undef RATE_5
#undef RATE_50
#undef RATE_6
#undef RATE_60
#undef RATE_7
#undef RATE_8

/* Building default objects (gm_AllocBuildingDefaults, spiel5.c).  The only
 * struct object here, so it also gives this TU's .data the 8-byte
 * alignment the reference shows (four zero bytes at 0x1002dd44).
 * Columns: {building_type_id, {object_ids[10]}} (0 = empty slot; 0x00 row terminates).
 * Building lines below match the grouping in windows/inventory.c gm_SpecialObjectOffers. */
BuildingDefaults gm_DefaultBuildingItems[37] = {
	/* Building line 0x29..0x2b (tiers 1..3) */
	{0x29, {0, 0, 0x1d4, 0x155, 0x156, 0, 0, 0, 0, 0}},
	{0x2a, {0, 0, 0x1d4, 0x155, 0x156, 0x158, 0x157, 0, 0, 0}},
	{0x2b, {0, 0, 0x1d4, 0, 0x155, 0x156, 0x158, 0x157, 0x159, 0x15a}},
	/* Building line 0x32..0x34 (tiers 1..3) */
	{0x32, {0x1d5, 0, 0, 0x15b, 0x15c, 0, 0, 0, 0, 0}},
	{0x33, {0x1d5, 0, 0x15b, 0x15c, 0x15d, 0x15e, 0, 0, 0, 0}},
	{0x34, {0x1d5, 0, 0x15b, 0x15c, 0x15d, 0x15e, 0x160, 0x15f, 0, 0}},
	/* Building line 0x21..0x23 (law 0x11 Parfuem, tiers 1..3) */
	{0x21, {0x1d7, 0, 0, 0, 0x16d, 0x16e, 0, 0, 0, 0}},
	{0x22, {0x1d7, 0, 0, 0, 0x16d, 0x16e, 0x16f, 0x170, 0, 0}},
	{0x23, {0x1d7, 0, 0, 0, 0x16d, 0x16e, 0x16f, 0x170, 0x171, 0x172}},
	/* Building line 0x17..0x19 (tiers 1..3) */
	{0x17, {0x1d8, 0, 0, 0x173, 0x174, 0, 0, 0, 0, 0}},
	{0x18, {0x1d8, 0, 0, 0x173, 0x174, 0x175, 0x177, 0, 0, 0}},
	{0x19, {0x1d8, 0, 0, 0x173, 0x174, 0x175, 0x177, 0x178, 0x176, 0}},
	/* Building line 0x2f..0x31 (tiers 1..3) */
	{0x2f, {0x1d6, 0, 0, 0x161, 0x162, 0, 0, 0, 0, 0}},
	{0x30, {0x1d6, 0, 0, 0x161, 0x162, 0x163, 0x164, 0, 0, 0}},
	{0x31, {0x1d6, 0, 0, 0x161, 0x162, 0x163, 0x164, 0x165, 0x166, 0}},
	/* Building line 0x35..0x37 (law 0x12 Trank, tiers 1..3) */
	{0x35, {0, 0, 0, 0, 0x1d9, 0x179, 0x17a, 0, 0, 0}},
	{0x36, {0, 0, 0, 0x1d9, 0x179, 0x17a, 0x17b, 0x17c, 0, 0}},
	{0x37, {0, 0, 0, 0x1d9, 0x179, 0x17a, 0x17b, 0x17c, 0x17d, 0x17e}},
	/* Building line 0x14..0x16 (tiers 1..3) */
	{0x14, {0x1da, 0, 0, 0, 0x167, 0x168, 0, 0, 0, 0}},
	{0x15, {0x1da, 0, 0, 0, 0x167, 0x168, 0x169, 0x16a, 0, 0}},
	{0x16, {0x1da, 0, 0, 0, 0x167, 0x168, 0x169, 0x16a, 0x16b, 0x16c}},
	/* Building line 0x48..0x4a (tiers 1..3) */
	{0x48, {0x228, 0, 0, 0, 0x229, 0x22a, 0, 0, 0, 0}},
	{0x49, {0x228, 0, 0, 0, 0x229, 0x22a, 0x22b, 0x22c, 0, 0}},
	{0x4a, {0x228, 0, 0, 0, 0x229, 0x22a, 0x22b, 0x22c, 0x22d, 0x22e}},
	/* Standalone / empty building rows */
	{0x1f, {0x1cf, 0x1cd, 0x1ce, 0, 0, 0, 0, 0, 0, 0}},
	{0x4b, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
	{0x4c, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
	{0x4d, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
	/* Building line 0x51..0x53 (tiers 1..3) */
	{0x51, {0x2b1, 0, 0, 0, 0x2b2, 0x2b3, 0, 0, 0, 0}},
	{0x52, {0x2b1, 0, 0, 0, 0x2b2, 0x2b3, 0x2b4, 0x2b5, 0, 0}},
	{0x53, {0x2b1, 0, 0, 0, 0x2b2, 0x2b3, 0x2b4, 0x2b5, 0x2b6, 0x2b7}},
	/* Building line 0x4e..0x50 (tiers 1..3) */
	{0x4e, {0x296, 0x297, 0x298, 0, 0, 0, 0, 0, 0, 0}},
	{0x4f, {0x296, 0x297, 0x298, 0x299, 0x29a, 0, 0, 0, 0, 0}},
	{0x50, {0x296, 0x297, 0x298, 0x299, 0x29a, 0x29b, 0x29c, 0, 0, 0}},
	/* Standalone rows and table terminator */
	{0x20, {0x1d0, 0x1d1, 0x1d2, 0x1d3, 0, 0, 0, 0, 0, 0}},
	{0x1e, {0x1ca, 0x1cb, 0x1cc, 0, 0, 0, 0, 0, 0, 0}},
	{0x00, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
};

int gm_NextEntityId = 1;

int cut_ServerNextCutsceneId = 1;

/* 16-byte initialized lookup table following cut_ServerNextCutsceneId.
 * No code references g_spiel_byte_table by its own symbol in src/; kept for
 * exact .data layout parity with the reference binaries (mirrored in spiel.c). */
unsigned char g_spiel_byte_table[16] = {
	0x00,
	0x00,
	0x00,
	0x01,
	0x01,
	0x01,
	0x01,
	0x01,
	0x02,
	0x02,
	0x03,
	0x04,
	0x05,
	0x00,
	0x00,
	0x00,
};

/* Entity query filter defaults (gm_QueryEntities, gm_StartFilteredEntitySearch,
 * gm_NextEntityQueryMatch, spiel_dumpD.c); 0xff / -1 / 0x7fff mean "any". */
unsigned char gm_FilterBuildingType = 0xff;

int gm_FilterBuildingId = -1;

short gm_FilterOwnerSlot = 0x7fff;

short gm_FilterBuildingSlot = 0x7fff;

unsigned char gm_FilterBuildingCategory = 0xff;

int gm_ObjectQueryIdFilter = 0x7fff;

int gm_ObjectQueryOwnerFilter = -1;

unsigned short gm_ObjectQueryTypeFilter = 0xffff;

unsigned char gm_QueryFilterState = 0xff;

/* 6-byte stat records for gm_AllocSpieler: 95 by slot+0x164, then 35 by
 * slot+0x165 from 0x10030dda (gm_AlternateStatProfiles). */
/* Columns: stat0..stat4 in steps of 21 (0..11 -> 0..231), tier (0..4). */
#define STAT_STEP(n) ((n) * 21)
#define STAT_ROW(a, b, c, d, e, f) STAT_STEP(a), STAT_STEP(b), STAT_STEP(c), STAT_STEP(d), STAT_STEP(e), (f)
/* The German server's table has 132 records: one more zero record before the second block and one at the end. */
#if defined(REBREW_SERVERDE)
unsigned char gm_InitialStatProfiles[792] = {
#else
unsigned char gm_InitialStatProfiles[780] = {
#endif
	STAT_ROW(0, 0, 0, 0, 0, 0),  STAT_ROW(5, 5, 11, 11, 5, 4), STAT_ROW(3, 3, 9, 9, 3, 3),  STAT_ROW(3, 3, 6, 6, 2, 2),
	STAT_ROW(3, 2, 4, 4, 1, 2),  STAT_ROW(3, 1, 4, 4, 1, 1),   STAT_ROW(2, 1, 4, 4, 1, 1),  STAT_ROW(7, 5, 7, 5, 9, 4),
	STAT_ROW(5, 3, 5, 3, 7, 3),  STAT_ROW(5, 2, 4, 3, 5, 2),   STAT_ROW(5, 1, 3, 2, 3, 2),  STAT_ROW(5, 1, 3, 1, 3, 1),
	STAT_ROW(4, 1, 3, 1, 3, 1),  STAT_ROW(5, 6, 7, 5, 10, 4),  STAT_ROW(3, 4, 5, 3, 8, 3),  STAT_ROW(3, 3, 4, 3, 6, 2),
	STAT_ROW(3, 3, 3, 1, 4, 2),  STAT_ROW(2, 3, 3, 1, 4, 1),   STAT_ROW(1, 3, 3, 1, 4, 1),  STAT_ROW(10, 8, 5, 5, 5, 4),
	STAT_ROW(8, 6, 3, 3, 3, 3),  STAT_ROW(6, 5, 3, 2, 3, 2),   STAT_ROW(4, 4, 3, 1, 2, 2),  STAT_ROW(4, 4, 3, 1, 1, 1),
	STAT_ROW(4, 4, 2, 1, 1, 1),  STAT_ROW(11, 5, 5, 5, 7, 4),  STAT_ROW(9, 3, 3, 3, 5, 3),  STAT_ROW(7, 3, 3, 2, 4, 2),
	STAT_ROW(6, 1, 2, 2, 3, 2),  STAT_ROW(6, 1, 2, 2, 2, 1),   STAT_ROW(5, 1, 2, 2, 2, 1),  STAT_ROW(4, 5, 3, 4, 2, 2),
	STAT_ROW(4, 5, 3, 4, 2, 2),  STAT_ROW(4, 5, 3, 4, 2, 2),   STAT_ROW(8, 9, 5, 5, 6, 4),  STAT_ROW(6, 7, 3, 3, 4, 3),
	STAT_ROW(5, 5, 3, 3, 3, 2),  STAT_ROW(4, 5, 2, 1, 2, 2),   STAT_ROW(4, 5, 1, 1, 2, 1),  STAT_ROW(4, 4, 1, 1, 2, 1),
	STAT_ROW(5, 5, 8, 10, 5, 4), STAT_ROW(3, 3, 6, 8, 3, 3),   STAT_ROW(3, 3, 5, 6, 2, 2),  STAT_ROW(2, 1, 4, 6, 1, 2),
	STAT_ROW(2, 1, 4, 5, 1, 1),  STAT_ROW(2, 1, 4, 4, 1, 1),   STAT_ROW(8, 10, 5, 5, 5, 4), STAT_ROW(6, 8, 3, 3, 3, 3),
	STAT_ROW(5, 6, 3, 3, 2, 2),  STAT_ROW(4, 6, 2, 1, 1, 2),   STAT_ROW(4, 6, 1, 1, 1, 1),  STAT_ROW(4, 5, 1, 1, 1, 1),
	STAT_ROW(5, 5, 8, 10, 5, 4), STAT_ROW(3, 3, 6, 8, 3, 3),   STAT_ROW(3, 3, 5, 6, 2, 2),  STAT_ROW(3, 1, 5, 4, 1, 2),
	STAT_ROW(2, 1, 5, 4, 1, 1),  STAT_ROW(2, 1, 4, 4, 1, 1),   STAT_ROW(8, 10, 5, 5, 5, 4), STAT_ROW(6, 8, 3, 3, 3, 3),
	STAT_ROW(5, 6, 3, 3, 2, 2),  STAT_ROW(4, 6, 2, 1, 1, 2),   STAT_ROW(4, 6, 1, 1, 1, 1),  STAT_ROW(4, 5, 1, 1, 1, 1),
	STAT_ROW(8, 10, 5, 5, 5, 4), STAT_ROW(6, 8, 3, 3, 3, 3),   STAT_ROW(5, 6, 3, 3, 2, 2),  STAT_ROW(4, 6, 2, 1, 1, 2),
	STAT_ROW(4, 6, 1, 1, 1, 1),  STAT_ROW(4, 5, 1, 1, 1, 1),   STAT_ROW(9, 8, 5, 5, 6, 4),  STAT_ROW(7, 6, 3, 3, 4, 3),
	STAT_ROW(5, 5, 3, 2, 4, 2),  STAT_ROW(4, 5, 2, 1, 2, 2),   STAT_ROW(4, 4, 2, 1, 2, 1),  STAT_ROW(4, 4, 1, 1, 2, 1),
	STAT_ROW(7, 7, 9, 5, 5, 4),  STAT_ROW(5, 5, 7, 3, 3, 3),   STAT_ROW(4, 4, 5, 2, 3, 2),  STAT_ROW(3, 4, 4, 1, 1, 2),
	STAT_ROW(3, 3, 4, 1, 1, 1),  STAT_ROW(3, 3, 4, 1, 1, 1),   STAT_ROW(0, 0, 0, 0, 0, 1),  STAT_ROW(9, 7, 7, 5, 5, 4),
	STAT_ROW(7, 5, 5, 3, 3, 3),  STAT_ROW(5, 4, 4, 2, 3, 2),   STAT_ROW(4, 3, 3, 1, 1, 2),  STAT_ROW(4, 3, 3, 1, 1, 1),
	STAT_ROW(4, 3, 3, 1, 1, 1),  STAT_ROW(8, 9, 5, 5, 6, 4),   STAT_ROW(6, 7, 3, 3, 4, 3),  STAT_ROW(5, 5, 3, 2, 4, 2),
	STAT_ROW(5, 4, 2, 1, 2, 2),  STAT_ROW(4, 4, 2, 1, 2, 1),   STAT_ROW(4, 4, 1, 1, 2, 1),

/* Records indexed by the second character class byte. */
#if defined(REBREW_SERVERDE)
	STAT_ROW(0, 0, 0, 0, 0, 0),
#endif
	STAT_ROW(0, 0, 0, 0, 0, 0),  STAT_ROW(2, 0, 6, 6, 1, 0),   STAT_ROW(1, 0, 4, 4, 0, 0),  STAT_ROW(4, 4, 0, 0, 4, 0),
	STAT_ROW(1, 2, 0, 0, 2, 0),  STAT_ROW(4, 4, 1, 1, 2, 0),   STAT_ROW(2, 2, 0, 0, 1, 0),  STAT_ROW(4, 4, 1, 1, 2, 0),
	STAT_ROW(2, 2, 0, 0, 1, 0),  STAT_ROW(4, 4, 1, 1, 2, 0),   STAT_ROW(2, 2, 0, 0, 1, 0),  STAT_ROW(2, 2, 0, 0, 1, 0),
	STAT_ROW(2, 2, 0, 0, 1, 0),  STAT_ROW(4, 4, 1, 1, 2, 0),   STAT_ROW(2, 2, 0, 0, 1, 0),  STAT_ROW(2, 0, 6, 6, 1, 0),
	STAT_ROW(1, 0, 4, 4, 0, 0),  STAT_ROW(4, 4, 1, 1, 2, 0),   STAT_ROW(2, 2, 0, 0, 1, 0),  STAT_ROW(2, 0, 6, 6, 1, 0),
	STAT_ROW(1, 0, 4, 4, 0, 0),  STAT_ROW(4, 4, 1, 1, 2, 0),   STAT_ROW(2, 2, 0, 0, 1, 0),  STAT_ROW(4, 4, 1, 1, 2, 0),
	STAT_ROW(2, 2, 0, 0, 1, 0),  STAT_ROW(4, 4, 1, 1, 2, 0),   STAT_ROW(2, 2, 0, 0, 1, 0),  STAT_ROW(4, 4, 1, 1, 2, 0),
	STAT_ROW(4, 4, 1, 1, 2, 0),  STAT_ROW(2, 2, 0, 0, 1, 0),   STAT_ROW(4, 4, 1, 1, 2, 0),  STAT_ROW(2, 2, 0, 0, 1, 0),
	STAT_ROW(4, 4, 1, 1, 2, 0),  STAT_ROW(0, 0, 0, 0, 0, 0),   STAT_ROW(0, 0, 0, 0, 0, 0),
#if defined(REBREW_SERVERDE)
	STAT_ROW(0, 0, 0, 0, 0, 0),
#endif
};
#undef STAT_ROW
#undef STAT_STEP

/* Amount per trade unit for item IDs 61..76 (indexed by id - 61 in spiel.c:12341-12419).
 * All 16 entries are uniformly 32 (0x20). */
int gm_ItemAmountPerTradeUnit[16] = {
	32,
	32,
	32,
	32,
	32,
	32,
	32,
	32,
	32,
	32,
	32,
	32,
	32,
	32,
	32,
	32,
};
#endif

/* The native servers link 37 C objects. The constants are COMDATs that common-data-order.txt
 * places, so they need no objects of their own. */
#include "game_float_constants.c"
