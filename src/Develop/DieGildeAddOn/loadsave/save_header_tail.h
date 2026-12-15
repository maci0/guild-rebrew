#ifndef SAVE_HEADER_TAIL_H
#define SAVE_HEADER_TAIL_H

/* Layout of the 9-byte savegame header tail ("Savegame" at 0x1002d4f0).
 * Server loadsave.c owns the char array; the client loader uses extern.
 * A struct object makes msvc6 8-align the TU's .data, 4 bytes past the
 * reference. Copies use this type. Pack stays here; do not
 * include from entity.h (loadsave TUs). */
#pragma pack(1)
/* SIZE 0x9 */
struct SAVE_HEADER_LEGACY_PREFIX {
	int title_first_word;
	int title_second_word;
	char title_terminator;
};
#pragma pack()

#endif /* SAVE_HEADER_TAIL_H */
