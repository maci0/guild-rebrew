#ifndef HE_TABLES_H
#define HE_TABLES_H

/* GOLDTL tables cleared together by he_InitEventSystem:
 * g_7d2020 Deal[256], g_7dcae0 HE_AP_EVENT[256], g_7dc6e0 HE_ENTITY_MARKER_SLOT[64]. */

#pragma pack(2)
typedef struct {
	int a;
	int b;
	int c;
	short d;
} Pos14;
/* SIZE 0xe */
#pragma pack()

typedef struct {
	int id;
	char state;
	char pad5[3];
	int has_amount;
	int owner;
	int amount;
	Pos14 pos;
	char name[0x80];
} Deal;
/* SIZE 0xa4 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_ap_event.h"
/* clang-format on */

typedef struct {
	int a;
	char* b;
	int c;
	int d;
} HE_ENTITY_MARKER_SLOT;
/* SIZE 0x10 */

#endif
