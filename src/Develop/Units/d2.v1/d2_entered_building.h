#ifndef D2_ENTERED_BUILDING_H
#define D2_ENTERED_BUILDING_H

/*
 * The building the player walks into. One object in every client (GOLDTL
 * 0x007e2704, GOLD 0x0075e8c4): the string copy into name makes MSVC reload
 * objekt, which separate globals do not. No code references unknown_8.
 */
typedef struct D2_ENTERED_BUILDING {
	char* entity;
	char* objekt;
	char unknown_8[8];
	char name[64];
} D2_ENTERED_BUILDING;

typedef struct D2_INSIDE_BUILDING_STATE {
	int active;
	D2_ENTERED_BUILDING entered;
} D2_INSIDE_BUILDING_STATE;

extern D2_INSIDE_BUILDING_STATE d2_InsideBuildingActive;

#endif
