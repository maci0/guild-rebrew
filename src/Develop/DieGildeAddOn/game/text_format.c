/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Units/units_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOnServer/server_internal.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/client_types.h"
#include <ctype.h>
#include <stdarg.h>
#include <string.h>
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
/* clang-format on */

/* genitive ending test on the last character of a name */
#define ENDS_APOSTROPHE(x)                                                                                             \
	((x)[strlen(x) - 1] == 's' || (x)[strlen(x) - 1] == 'z' || (unsigned char) (x)[strlen(x) - 1] == -0x21 ||          \
	 (x)[strlen(x) - 1] == 'x')

/* Byte offsets of the used fields in a d2_Windows entry; three fields are narrower in the older client. */
#if defined(REBREW_GOLD)
typedef short IO_WINDOW_FIELD;
#define IO_WINDOW_SIZE 0x3c4
#define IO_WINDOW_LINES 0x1c
#define IO_WINDOW_TEXT 0x2c
#define IO_WINDOW_STATE 0x268
#define IO_WINDOW_ELEMENT_ID 0x26c
#define IO_WINDOW_FONT 0x27c
#define IO_WINDOW_ACTIVE 0x280
#define IO_WINDOW_CHILDREN 0x284
#define IO_WINDOW_CHILD_COUNT 0x384
#define IO_ELEMENT_SIZE 0x2ec
#define IO_ELEMENT_FORM 0x40
#define IO_SMALL_FONT_ICON 0
#else
typedef int IO_WINDOW_FIELD;
#define IO_WINDOW_SIZE 0x3cc
#define IO_WINDOW_LINES 0x2c
#define IO_WINDOW_TEXT 0x3c
#define IO_WINDOW_STATE 0x278
#define IO_WINDOW_ELEMENT_ID 0x27c
#define IO_WINDOW_FONT 0x28c
#define IO_WINDOW_ACTIVE 0x290
#define IO_WINDOW_CHILDREN 0x294
#define IO_WINDOW_CHILD_COUNT 0x394
#define IO_ELEMENT_SIZE 0x2f4
#define IO_ELEMENT_FORM 0x50
#define IO_SMALL_FONT_ICON 2
#endif

/* The window selected on entry, and the one selected now. */

/* The fields of a window this file uses. */
typedef struct TEXT_WINDOW {
	int id;
	char pad004[0x38];
	char* text;
	char pad040[0x238];
	int redraw;
	char pad27c[0x10];
	int kind;
	int active;
	int icons[0x40];
	int icon_count;
	char pad398[0x34];
} TEXT_WINDOW;

/* The fields of the sample date behind '%D'. */
typedef struct TEXT_TIME {
	int tag;
	int value_004;
	int value_008;
	short value_00c;
} TEXT_TIME;

#pragma pack(push, 1)
/* SIZE 0xa9; the sample person behind '%G'. */
typedef struct TEXT_PERSON {
	unsigned char kind;
	char pad001[4];
	char name[0x22];
	short value_027;
	char pad029[0x80];
} TEXT_PERSON;
#pragma pack(pop)

int sprintf(char*, const char*, ...);
char* io_SelectDelimitedString(char*, int, int);
#ifndef REBREW_GOLD
#endif
void ReportMessage(char*);
int gm_RandomMod(int);
void d2_DrawWindow(int, int);
int d2_ClearWindowChildren(int, int);
int gm_PackGameTime(int, void*);
void d2_FormatCurrencyString(int value, unsigned char mode, char* dst);
int toupper(int);
int atoi(const char*);
extern int d2_SuppressTextOutput;
char* itoa(int, char*, int);
int printf(const char*, ...);
int d2_SetForm(int, int);

/* ADDRESS: GOLDDETL 0x00502600 */
/* ADDRESS: GOLDDE 0x00514360 */
int io_CopyTrailingDigits(char* s, int end, char* out)
{
	int i;

	i = end;
	while (i >= 0 && isdigit(s[i])) {
		i--;
	}
	i++;
	memcpy(out, s + i, end - i + 1);
	out[end - i + 1] = 0;
	return i;
}

/* ADDRESS: GOLDTL 0x00517c00 */
/* ADDRESS: GOLDDETL 0x00502670 */
/* ADDRESS: GOLD 0x00514400 */
/* ADDRESS: GOLDDE 0x005143d0 */
int gm_FormatEntityTitleAndName(int entityIndex, unsigned char name_variant, unsigned char format, char* nameOut)
{
	unsigned char b1[0x100] = "";
	unsigned char b3[0x100] = "";
	unsigned char b2[0x100] = "";
	unsigned char loc[0x21c];
	char* p;
	int i;
	if (entityIndex < 0 || entityIndex == 0xffff) {
		strcpy(nameOut, txt_TextTable.txt_TextEntries[TXT_NO_ENTITY_NAME]);
		return 0;
	}
	if (entityIndex != 0xfffe) {
		p = ((char*) spiel_ActorSlots.gm_EntitySlotTable) + entityIndex * 0x21c;
	}
	else {
		memset(loc, 0, 0x21c);
		p = (char*) loc;
		strcpy(p + 0x30, txt_TextTable.txt_TextEntries[278]);
	}
	if (p == gm_CityEntity) {
		strcpy(nameOut, gm_TownBaseBlock.gm_TownTable + gm_ActiveTownIndex * 0x2f4);
		if (name_variant == 2) {
			strcat(nameOut, "'s");
		}
		return 1;
	}
	switch (format) {
	case 1:
		strcpy(nameOut, p + 0x30);
		if (name_variant != 2) {
			break;
		}
		if (nameOut[strlen(nameOut) - 1] == 's' || nameOut[strlen(nameOut) - 1] == 'z' ||
			(unsigned char) nameOut[strlen(nameOut) - 1] == 0xdf || nameOut[strlen(nameOut) - 1] == 'x') {
			strcat(nameOut, "'");
		}
		else {
			strcat(nameOut, "s");
		}
		break;
	case 2:
		if (((ENTITY_SLOT*) p)->is_active.u8) {
			if (!p[0x40]) {
				sprintf(
					nameOut,
					"%s %s",
					io_SelectDelimitedString(
						txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + ((ENTITY_SLOT*) p)->is_active.u8],
						1,
						4
					),
					p + 0x30
				);
			}
			else {
				sprintf(
					nameOut,
					"%s %s %s",
					io_SelectDelimitedString(
						txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + ((ENTITY_SLOT*) p)->is_active.u8],
						1,
						4
					),
					p + 0x30,
					p + 0x40
				);
			}
		}
		else {
			sprintf(nameOut, "%s", p + 0x30);
		}
		break;
	case 3:
		if (((ENTITY_SLOT*) p)->f_166.u8) {
			if (p[0x40]) {
				sprintf(
					nameOut,
					"%s %s %s",
					io_SelectDelimitedString(
						txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + ((ENTITY_SLOT*) p)->f_166.u8],
						1,
						4
					),
					p + 0x30,
					p + 0x40
				);
			}
			else {
				sprintf(
					nameOut,
					"%s %s",
					io_SelectDelimitedString(
						txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + ((ENTITY_SLOT*) p)->f_166.u8],
						1,
						4
					),
					p + 0x30
				);
			}
		}
		else if (p[0x40]) {
			sprintf(nameOut, "%s %s", p + 0x30, p + 0x40);
		}
		else {
			sprintf(nameOut, "%s", p + 0x30);
		}
		if (name_variant != 2) {
			break;
		}
		if (ENDS_APOSTROPHE((char*) p + 0x40)) {
			strcat(nameOut, "'");
		}
		else {
			strcat(nameOut, "s");
		}
		break;
	case 4:
		if (((ENTITY_SLOT*) p)->occupation_code.u8) {
			i = ((ENTITY_SLOT*) p)->occupation_code.u8;
			i += p[9] != 0 ? 0x18f : 0x130;
			sprintf(nameOut, "%s %s", io_SelectDelimitedString(txt_TextTable.txt_TextEntries[i], 1, 4), p + 0x30);
		}
		else if (((ENTITY_SLOT*) p)->role_id.u8) {
			sprintf(
				nameOut,
				"%s %s",
				io_SelectDelimitedString(
					txt_TextTable.txt_TextEntries[((ENTITY_SLOT*) p)->role_id.u8 + (p[9] != 0 ? 0x230 : 0x20d)],
					1,
					4
				),
				p + 0x30
			);
		}
		else {
			sprintf(nameOut, "%s", p + 0x30);
		}
		if (name_variant != 2) {
			break;
		}
		if (ENDS_APOSTROPHE((char*) p + 0x30)) {
			strcat(nameOut, "'");
		}
		else {
			strcat(nameOut, "s");
		}
		break;
	case 5:
		sprintf(
			nameOut,
			"%s",
			io_SelectDelimitedString(
				txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + ((ENTITY_SLOT*) p)->f_166.u8],
				1,
				4
			)
		);
		break;
	case 6:
		if (p[0x40]) {
			char* name;
			char c;
			unsigned int delta;

			name = p + 0x40;
			delta = (unsigned int) nameOut - (unsigned int) name;
			do {
				c = *name;
				*(delta + name) = c;
				name++;
			} while (c != 0);
		}
		else {
			char* name;
			char c;
			unsigned int delta;

			name = p + 0x30;
			delta = (unsigned int) nameOut - (unsigned int) name;
			do {
				c = *name;
				*(delta + name) = c;
				name++;
			} while (c != 0);
		}
		break;
	case 7:
		if (name_variant == 2) {
			if (ENDS_APOSTROPHE((char*) p + 0x40)) {
				if (p[0x40]) {
					sprintf(nameOut, "%s %s'", p + 0x30, p + 0x40);
				}
				else {
					sprintf(nameOut, "%s'", p + 0x30);
				}
			}
			else if (p[0x40]) {
				sprintf(nameOut, "%s %ss", p + 0x30, p + 0x40);
			}
			else {
				sprintf(nameOut, "%ss", p + 0x30);
			}
		}
		else if (p[0x40]) {
			sprintf(nameOut, "%s %s", p + 0x30, p + 0x40);
		}
		else {
			sprintf(nameOut, "%s", p + 0x30);
		}
		break;
	case 8:
		if (((ENTITY_SLOT*) p)->is_active.u8) {
			strcpy(
				(char*) b3,
				io_SelectDelimitedString(
					txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + ((ENTITY_SLOT*) p)->is_active.u8],
					name_variant,
					4
				)
			);
		}
		if (((ENTITY_SLOT*) p)->f_166.u8) {
			strcpy(
				(char*) b2,
				io_SelectDelimitedString(
					txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + ((ENTITY_SLOT*) p)->f_166.u8],
					name_variant,
					4
				)
			);
		}
		if (name_variant == 2) {
			if (ENDS_APOSTROPHE((char*) p + 0x30)) {
				sprintf((char*) b1, "%s'", p + 0x30);
			}
			else {
				sprintf((char*) b1, "%ss", p + 0x30);
			}
		}
		else {
			strcpy((char*) b1, p + 0x30);
		}
		if (((ENTITY_SLOT*) p)->f_166.u8) {
			sprintf(nameOut, "%s %s", (char*) b2, (char*) b1);
		}
		else {
			sprintf(nameOut, "%s %s", (char*) b3, (char*) b1);
		}
		break;
	case 9:
		if (((ENTITY_SLOT*) p)->entity_flags.u32 & 0x3e00) {
			if (((ENTITY_SLOT*) p)->entity_flags.u32 & 0x1000) {
				i = 0x26;
			}
			else if (((ENTITY_SLOT*) p)->entity_flags.u32 & 0x2000) {
				i = 0x27;
			}
			else if (((ENTITY_SLOT*) p)->entity_flags.u32 & 0x800) {
				i = 0x25;
			}
			else if (((ENTITY_SLOT*) p)->entity_flags.u32 & 0x400) {
				i = 0x24;
			}
			else {
				i = (((ENTITY_SLOT*) p)->entity_flags.u32 & 0x200) != 0 ? 0x23 : 0;
			}
		}
		else {
			i = ((ENTITY_SLOT*) p)->f_166.u8;
		}
		if (((ENTITY_SLOT*) p)->is_active.u8) {
			strcpy(
				(char*) b3,
				io_SelectDelimitedString(
					txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + ((ENTITY_SLOT*) p)->is_active.u8],
					name_variant,
					4
				)
			);
		}
		if (i != 0) {
			strcpy(
				(char*) b2,
				io_SelectDelimitedString(
					txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + i],
					name_variant,
					4
				)
			);
		}
		if (name_variant == 2) {
			if (ENDS_APOSTROPHE((char*) p + 0x30)) {
				sprintf((char*) b1, "%s'", p + 0x30);
			}
			else {
				sprintf((char*) b1, "%ss", p + 0x30);
			}
		}
		else {
			strcpy((char*) b1, p + 0x30);
		}
		if (i != 0) {
			sprintf(nameOut, "%s %s", (char*) b2, (char*) b1);
		}
		else {
			sprintf(nameOut, "%s %s", (char*) b3, (char*) b1);
		}
		break;
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x005186c0 */
/* ADDRESS: GOLDDETL 0x00503130 */
/* ADDRESS: GOLDDE 0x00514e90 */
int io_FormatEntityNameMarkup(int entityIndex, unsigned char name_variant, unsigned char format, char* out)
{
	unsigned char b1[0x100] = "";
	unsigned char b3[0x100] = "";
	unsigned char b2[0x100] = "";
	unsigned char loc[0x21c];
	unsigned char* p;
	int i;
	if (entityIndex < 0 || entityIndex >= 0x300) {
		strcpy(out, txt_TextTable.txt_TextEntries[1165]);
		return 0;
	}
	if (entityIndex != 0xfffe) {
		p = (unsigned char*) spiel_ActorSlots.gm_EntitySlotTable + entityIndex * 0x21c;
	}
	else {
		memset(loc, 0, 0x21c);
		p = loc;
		strcpy((char*) p + 0x30, txt_TextTable.txt_TextEntries[278]);
	}
	if (p == (unsigned char*) gm_CityEntity) {
		strcpy(out, gm_TownBaseBlock.gm_TownTable + gm_ActiveTownIndex * 0x2f4);
		if (name_variant == 2) {
			strcat(out, "s");
		}
		return 1;
	}
	switch (format) {
	case 1:
		strcpy(out, (char*) p + 0x30);
		if (name_variant != 2) {
			break;
		}
		if (ENDS_APOSTROPHE((char*) p + 0x30)) {
			strcat(out, "'");
		}
		else {
			strcat(out, "s");
		}
		break;
	case 2:
		if (p[0xd]) {
			sprintf(
				out,
				"%s$A%s",
				io_SelectDelimitedString(txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + p[0xd]], 1, 4),
				(char*) p + 0x30
			);
		}
		else {
			sprintf(out, "%s", (char*) p + 0x30);
		}
		break;
	case 3:
		if (p[0x166]) {
			if (p[0x40]) {
				sprintf(
					out,
					"%s %s %s",
					io_SelectDelimitedString(
						txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + p[0x166]],
						1,
						4
					),
					(char*) p + 0x30,
					(char*) p + 0x40
				);
			}
			else {
				sprintf(
					out,
					"%s %s",
					io_SelectDelimitedString(
						txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + p[0x166]],
						1,
						4
					),
					(char*) p + 0x30
				);
			}
		}
		else if (p[0x40]) {
			sprintf(out, "%s %s", (char*) p + 0x30, (char*) p + 0x40);
		}
		else {
			sprintf(out, "%s", (char*) p + 0x30);
		}
		if (name_variant != 2) {
			break;
		}
		if (ENDS_APOSTROPHE((char*) p + 0x40)) {
			strcat(out, "'");
		}
		else {
			strcat(out, "s");
		}
		break;
	case 4:
		if (p[0x164]) {
			sprintf(
				out,
				"%s$A%s",
				io_SelectDelimitedString(txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x18f : 0x130) + p[0x164]], 1, 4),
				(char*) p + 0x30
			);
		}
		else if (p[0x165]) {
			sprintf(
				out,
				"%s$A%s",
				io_SelectDelimitedString(txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x230 : 0x20d) + p[0x165]], 1, 4),
				(char*) p + 0x30
			);
		}
		else if (name_variant == 2) {
			if (ENDS_APOSTROPHE((char*) p + 0x30)) {
				sprintf(out, "%s'", (char*) p + 0x30);
			}
			else {
				sprintf(out, "%ss", (char*) p + 0x30);
			}
		}
		else {
			sprintf(out, "%s", (char*) p + 0x30);
		}
		if (name_variant != 2) {
			break;
		}
		if (ENDS_APOSTROPHE((char*) p + 0x30)) {
			strcat(out, "'");
		}
		else {
			strcat(out, "s");
		}
		break;
	case 5:
		sprintf(
			out,
			"%s",
			io_SelectDelimitedString(txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + p[0x166]], 1, 4)
		);
		break;
	case 6:
		if (p[0x40]) {
			strcpy(out, (char*) p + 0x40);
		}
		else {
			char* name;
			char c;
			unsigned int delta;

			name = (char*) p + 0x30;
			delta = (unsigned int) out - (unsigned int) name;
			do {
				c = *name;
				*(delta + name) = c;
				name++;
			} while (c != 0);
		}
		break;
	case 7:
		if (name_variant == 2) {
			if (ENDS_APOSTROPHE((char*) p + 0x40)) {
				if (p[0x40]) {
					sprintf(out, "%s$A%s'", (char*) p + 0x30, (char*) p + 0x40);
				}
				else {
					sprintf(out, "%s'", (char*) p + 0x30);
				}
			}
			else if (p[0x40]) {
				sprintf(out, "%s$A%ss", (char*) p + 0x30, (char*) p + 0x40);
			}
			else {
				sprintf(out, "%ss", (char*) p + 0x30);
			}
		}
		else if (p[0x40]) {
			sprintf(out, "%s$A%s", (char*) p + 0x30, (char*) p + 0x40);
		}
		else {
			sprintf(out, "%s", (char*) p + 0x30);
		}
		break;
	case 8:
		if (p[0xd]) {
			strcpy(
				(char*) b3,
				io_SelectDelimitedString(txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + p[0xd]], 1, 4)
			);
		}
		if (p[0x166]) {
			strcpy(
				(char*) b2,
				io_SelectDelimitedString(txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + p[0x166]], 1, 4)
			);
		}
		if (name_variant == 2) {
			if (ENDS_APOSTROPHE((char*) p + 0x30)) {
				sprintf((char*) b1, "%s'", (char*) p + 0x30);
			}
			else {
				sprintf((char*) b1, "%ss", (char*) p + 0x30);
			}
		}
		if (p[0x166]) {
			sprintf(out, "%s$A%s", (char*) b2, (char*) b1);
		}
		else {
			sprintf(out, "%s$A%s", (char*) b3, (char*) b1);
		}
		break;
	case 9:
		if (((ENTITY_SLOT*) p)->entity_flags.u32 & 0x3e00) {
			if (((ENTITY_SLOT*) p)->entity_flags.u32 & 0x1000) {
				i = 0x26;
			}
			else if (((ENTITY_SLOT*) p)->entity_flags.u32 & 0x2000) {
				i = 0x27;
			}
			else if (((ENTITY_SLOT*) p)->entity_flags.u32 & 0x800) {
				i = 0x25;
			}
			else if (((ENTITY_SLOT*) p)->entity_flags.u32 & 0x400) {
				i = 0x24;
			}
			else {
				i = (((ENTITY_SLOT*) p)->entity_flags.u32 & 0x200) != 0 ? 0x23 : 0;
			}
		}
		else {
			i = p[0x166];
		}
		if (p[0xd]) {
			strcpy(
				(char*) b3,
				io_SelectDelimitedString(
					txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + p[0xd]],
					name_variant,
					4
				)
			);
		}
		if (i != 0) {
			strcpy(
				(char*) b2,
				io_SelectDelimitedString(
					txt_TextTable.txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + i],
					name_variant,
					4
				)
			);
		}
		if (name_variant == 2) {
			if (ENDS_APOSTROPHE((char*) p + 0x30)) {
				sprintf((char*) b1, "%s'", (char*) p + 0x30);
			}
			else {
				sprintf((char*) b1, "%ss", (char*) p + 0x30);
			}
		}
		else {
			strcpy((char*) b1, (char*) p + 0x30);
		}
		if (i != 0) {
			sprintf(out, "%s %s", (char*) b2, (char*) b1);
		}
		else {
			sprintf(out, "%s %s", (char*) b3, (char*) b1);
		}
		break;
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x00519190 */
/* ADDRESS: GOLDDE 0x00515960 */
int io_AppendText(char* format_selector, ...)
{
	char text[0x17d0];
	char work[0x17d0];
	char name_buf[0x100];
	char digit_bufs[3][0x40];
	char random_count[0x20];
	char scratch_buf[0x20];
	char number_buf[0x14];
	short date[6];
	int text_index;
	int present_frame;
	int redraw;
	int plural;
	int variant;
	char* windows;
	int window_offset;
	int inflection_mode;
	char* source;
	char* arg_cursor;
	char* article;
	int digit;
	int value;
	int target;
	int k;
	int e;
	int result;
	int directive_length;
	char* person;
	int* form;
	int saved;
	char directive;
	char c;
	int next;
	char* window_text;
	char* number_text;
	char* random_text;
	int category;

	text_index = 0;
	redraw = 0;
	present_frame = 0;
	inflection_mode = 0;
	variant = 0;
	plural = 0;
	if (hst_CommandlineErrorFlag == 0) {
		return -1;
	}
	windows = (char*) ((Win_1015f40*) d2_FramePool.d2_Windows);
	window_offset = d2_CurrentWindowId * IO_WINDOW_SIZE;
	if ((*(int*) (windows + window_offset + (IO_WINDOW_ACTIVE))) == 0) {
		return -1;
	}
	arg_cursor = (char*) &format_selector + 4;
	memset(text, 0, 0x17d0);
	if ((unsigned) format_selector < 0x4800) {
		source = txt_TextTable.txt_TextEntries[(int) format_selector];
		if (source == 0) {
			return -1;
		}
		if (strlen(source) > 0x17c0) {
			return -1;
		}
		strncpy(text, source, 0x17c0);
	}
	else {
		strcpy(text, format_selector);
	}
	for (; text_index < strlen(text); text_index++) {
		if (text_index > 0x17d0) {
			break;
		}
		for (;;) {
			c = text[text_index];
			if (c != '%' && c != '$' && c != '{') {
				break;
			}
			digit = text[++text_index] - '0';
			if (digit >= 0) {
				if (digit <= 9) {
					text_index++;
				}
				else {
					digit = -1;
				}
			}
			else {
				digit = -1;
			}
			directive = text[text_index];
			switch (directive) {
			case 'C':
				text_index++;
				memset((*(char**) (windows + window_offset + (IO_WINDOW_TEXT))), 0, 0x80);
				(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT))) = 0;
				memset(&(*(int*) (windows + window_offset + (IO_WINDOW_CHILDREN))), 0, 0x100);
				d2_ClearWindowChildren((*(int*) (windows + window_offset + (0))), 0);
				break;
			case 'S':
			case 's':
				if (text[text_index - 1] == '$') {
					memmove(text + text_index + 9, text + text_index + 1, strlen(text) - text_index);
					memset(text + text_index - 1, ' ', 10);
					break;
				}
				variant = 0xff;
				if (text[text_index - 1] == '{') {
					text_index++;
					break;
				}
				text_index++;
				/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
				if (digit != -1) {
					value = (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
				}
				else {
					value = (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
				}
				if (value > 0x4800) {
					source = (char*) value;
				}
				else {
					source = txt_TextTable.txt_TextEntries[value];
					variant = text_RecordTables.txt_EntryVariantKinds[value];
				}
				directive_length = (digit != -1) + 2;
				if (variant != 0xff) {
					if (digit == -1) {
						digit = 1;
					}
					if (text[text_index - 1] == 's' && plural == 0) {
						source = io_SelectDelimitedString(source, digit, 4);
					}
					else {
						source = io_SelectDelimitedString(source, digit, 8);
					}
				}
				else if (source == 0) {
					source = txt_TextTable.txt_TextEntries[value];
				}
				if (inflection_mode == 0) {
					if (strlen(source) + text_index > 0x17cb) {
						return -1;
					}
					target = text_index - directive_length;
					memmove(text + target + strlen(source), text + text_index, strlen(text) + 2 - text_index);
					memcpy(text + target, source, strlen(source));
					text_index = target;
				}
				else {
					for (e = text_index - directive_length - 1; e >= 0; e--) {
						if (isdigit(text[e])) {
							break;
						}
						if (text[e] != ' ') {
							e = -1;
							break;
						}
					}
					if (inflection_mode == 1 || inflection_mode == 2) {
						if (text[text_index - 1] == 's' && plural == 0) {
							result = (int)
								io_SelectDelimitedString((txt_TextTable.txt_TextEntries + 0x3b)[variant], digit, 4);
						}
						else {
							result = (int)
								io_SelectDelimitedString((txt_TextTable.txt_TextEntries + 0x3b)[variant], digit, 8);
						}
						if (e <= -1) {
							sprintf(work, "%s %s", result, source);
						}
						else {
							k = io_CopyTrailingDigits(text, e, digit_bufs[2]);
							sprintf(work, "%s %s %s", result, digit_bufs[2], source);
							directive_length = text_index - k;
						}
						if (main_GetLanguage() == 0 && inflection_mode == 2) {
							work[0] = toupper(work[0]);
						}
					}
					if (inflection_mode == 3 || inflection_mode == 4) {
						if (text[text_index - 1] == 's' && plural == 0) {
							result = (int)
								io_SelectDelimitedString((txt_TextTable.txt_TextEntries + 0x38)[variant], digit, 4);
						}
						else {
							result = (int)
								io_SelectDelimitedString((txt_TextTable.txt_TextEntries + 0x38)[variant], digit, 8);
						}
						if (e <= -1) {
							sprintf(work, "%s %s", result, source);
						}
						else {
							k = io_CopyTrailingDigits(text, e, digit_bufs[1]);
							sprintf(work, "%s %s %s", result, digit_bufs[1], source);
							directive_length = text_index - k;
						}
						if (main_GetLanguage() == 0 && inflection_mode == 4) {
							work[0] = toupper(work[0]);
						}
					}
					if (inflection_mode == 5 || inflection_mode == 6) {
						if (text[text_index - 1] == 's' && plural == 0) {
							result = (int)
								io_SelectDelimitedString((txt_TextTable.txt_TextEntries + 0x3e)[variant], digit, 4);
						}
						else {
							result = (int)
								io_SelectDelimitedString((txt_TextTable.txt_TextEntries + 0x3e)[variant], digit, 8);
						}
						if (e <= -1) {
							sprintf(work, "%s %s", result, source);
						}
						else {
							k = io_CopyTrailingDigits(text, e, digit_bufs[0]);
							sprintf(work, "%s %s %s", result, digit_bufs[0], source);
							directive_length = text_index - k;
						}
						if (main_GetLanguage() == 0 && inflection_mode == 6) {
							work[0] = toupper(work[0]);
						}
					}
					if (strlen(work) + text_index > 0x17cb) {
						return -1;
					}
					target = text_index - directive_length;
					memmove(
						text + target + strlen(work),
						text + text_index,
						strlen(text) + directive_length - text_index
					);
					memcpy(text + target, work, strlen(work));
					text_index = target;
					inflection_mode = 0;
				}
				plural = 0;
				break;
			case 'l':
			case 't':
				redraw = 1;
				(&(*(int*) (windows + window_offset +
							(IO_WINDOW_CHILDREN))))[(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))] =
					(*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
				(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))++;
				text_index++;
				break;
			case 'T':
				if (text[text_index - 1] == '%') {
					d2_FormatCurrencyString(
						(*(int*) ((arg_cursor += sizeof(int)) - sizeof(int))),
						gm_ActiveTownIndex,
						work
					);
					memmove(
						(text + (text_index + strlen(work) - 1)),
						text + text_index + 1,
						strlen(text) + 1 - text_index
					);
					memcpy(text + text_index - 1, work, strlen(work));
				}
				text_index++;
				break;
			case 'w':
				/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
				if (digit != -1) {
					value = (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
				}
				else {
					value = (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
				}
				strcpy(
					work,
					io_SelectDelimitedString(
						(txt_TextTable.txt_TextEntries +
						 0x9a8)[*(unsigned short*) (gm_TownBaseBlock.gm_TownTable + 0x54 + value * 0x2f4) * 2],
						1,
						8
					)
				);
				memmove((text + (text_index + strlen(work) - 1)), text + text_index + 1, strlen(text) + 1 - text_index);
				memcpy(text + text_index - 1, work, strlen(work));
				break;
			case 'i':
				next = text_index + 1;
				c = text[next];
				if (c != 'i' && c != 'c' && c != 'b' && c != 'a' && c != 'n' && c != 't') {
					if (digit != -1) {
						itoa(digit, number_buf, 10);
						strcpy(scratch_buf, "%0");
						strcat(scratch_buf, number_buf);
						strcat(scratch_buf, "i");
						value = (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
						if (value > 1 || value == 0) {
							plural = 2;
						}
						sprintf(work, scratch_buf, value);
						result = -1;
						value = strlen(work) / 3 + strlen(work);
						e = value;
						for (k = strlen(work); k >= 0; k--) {
							scratch_buf[e--] = work[k];
							if (k != 0 && result > 0 && (result + 1) % 3 == 0) {
								scratch_buf[e--] = '.';
							}
							result++;
						}
						scratch_buf[value] = 0;
						memmove(
							text + text_index - 3 + strlen(scratch_buf),
							text + text_index,
							strlen(text) + 1 - text_index
						);
						memcpy(text + text_index - 2, scratch_buf, strlen(scratch_buf));
					}
					else {
						value = (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
						if (value > 1 || value == 0) {
							plural = 2;
						}
						sprintf(scratch_buf, "%i", value);
						result = -1;
						value = (strlen(scratch_buf) - 1) / 3 + strlen(scratch_buf);
						e = value;
						for (k = strlen(scratch_buf); k >= 0; k--) {
							work[e--] = scratch_buf[k];
							if (k != 0 && result > 0 && (result + 1) % 3 == 0) {
								work[e--] = '.';
							}
							result++;
						}
						work[value] = 0;
						memmove(
							(text + (text_index + strlen(work) - 1)),
							text + text_index + 1,
							strlen(text) + 1 - text_index
						);
						memcpy(text + text_index - 1, work, strlen(work));
					}
					break;
				}
				if ((*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT))) > 0x40) {
					ReportMessage("io_Text(): too many icons before redraw!");
					text_index += 2;
					break;
				}
				(&(*(int*) (windows + window_offset +
							(IO_WINDOW_CHILDREN))))[(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))] = -1;
				/* NOLINTBEGIN(bugprone-branch-clone): identical branches reproduce the native code */
				/* Gold keeps one copy of the 'a' and 'n' arms, the first (0x516516); the early exits select it. */
				do {
					if (text[text_index + 1] == 'a') {
						if ((*(IO_WINDOW_FIELD*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
												  d2_CurrentWindowId * IO_WINDOW_SIZE + (IO_WINDOW_FONT))) == 0x53 ||
							(*(IO_WINDOW_FIELD*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
												  d2_CurrentWindowId * IO_WINDOW_SIZE + (IO_WINDOW_FONT))) == 0x55) {
							(&(
								*(int*) (windows + window_offset + (IO_WINDOW_CHILDREN))
							))[(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))] = -1;
							(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))++;
							text_index += 2;
						}
						else {
							(&(
								*(int*) (windows + window_offset + (IO_WINDOW_CHILDREN))
							))[(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))] = -1;
							(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))++;
							text_index += 2;
						}
					}
					else if (text[text_index + 1] == 'n') {
						if ((*(IO_WINDOW_FIELD*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
												  d2_CurrentWindowId * IO_WINDOW_SIZE + (IO_WINDOW_FONT))) == 0x53 ||
							(*(IO_WINDOW_FIELD*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
												  d2_CurrentWindowId * IO_WINDOW_SIZE + (IO_WINDOW_FONT))) == 0x55) {
							(&(
								*(int*) (windows + window_offset + (IO_WINDOW_CHILDREN))
							))[(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))] = -1;
							(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))++;
							text_index += 2;
						}
						else {
							(&(
								*(int*) (windows + window_offset + (IO_WINDOW_CHILDREN))
							))[(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))] = -1;
							(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))++;
							text_index += 2;
						}
#if defined(REBREW_GOLD)
						break;
#endif
					}
					else if (text[text_index + 1] == 't') {
						if ((*(IO_WINDOW_FIELD*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
												  d2_CurrentWindowId * IO_WINDOW_SIZE + (IO_WINDOW_FONT))) == 0x53 ||
							(*(IO_WINDOW_FIELD*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
												  d2_CurrentWindowId * IO_WINDOW_SIZE + (IO_WINDOW_FONT))) == 0x55) {
							(&(
								*(int*) (windows + window_offset + (IO_WINDOW_CHILDREN))
							))[(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))] = IO_SMALL_FONT_ICON;
							(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))++;
							text_index += 2;
						}
						else {
							(&(
								*(int*) (windows + window_offset + (IO_WINDOW_CHILDREN))
							))[(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))] = 5;
							(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))++;
							text_index += 2;
						}
					}
					else {
						(&(
							*(int*) (windows + window_offset + (IO_WINDOW_CHILDREN))
						))[(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))] =
							(*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
						(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))++;
						text_index += 2;
#if defined(REBREW_GOLD)
						break;
#endif
					}
				} while (0);
				/* NOLINTEND(bugprone-branch-clone) */
				redraw = 1;
				break;
			case 'I':
				if (digit != -1) {
					value = (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
					sprintf(scratch_buf, "%0%ii", digit);
					sprintf(work, scratch_buf, value);
					memmove(text + text_index - 3 + strlen(work), text + text_index, strlen(text) + 1 - text_index);
					memcpy(text + text_index - 2, work, strlen(work));
				}
				else {
					sprintf(work, "%i", (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int))));
					memmove(
						(text + (text_index + strlen(work) - 1)),
						text + text_index + 1,
						strlen(text) + 1 - text_index
					);
					memcpy(text + text_index - 1, work, strlen(work));
				}
				break;
			case 'f':
				result = text[text_index + 1] - '0';
				if (result > 0 && result < 9) {
					text_index++;
				}
				else {
					result = 2;
				}
				if (digit != -1) {
					itoa(digit, number_buf, 10);
					strcpy(scratch_buf, "%0");
					strcat(scratch_buf, number_buf);
					itoa(result, number_buf, 10);
					strcat(scratch_buf, ".");
					strcat(scratch_buf, number_buf);
					strcat(scratch_buf, "f");
					{
						double number = (*(double*) ((arg_cursor += sizeof(double)) - sizeof(double)));
						sprintf(work, scratch_buf, number);
					}
					if (strlen(work) + text_index > 0x17cb) {
						return -1;
					}
					text_index++;
					number_text = text + (text_index - (result != -1) - 2);
					memmove(number_text + strlen(work), text + text_index, strlen(text) + 1 - text_index);
					memcpy(number_text, work, strlen(work));
				}
				else {
					itoa(result, number_buf, 10);
					strcpy(scratch_buf, "%.");
					strcat(scratch_buf, number_buf);
					strcat(scratch_buf, "f");
					{
						double number = (*(double*) ((arg_cursor += sizeof(double)) - sizeof(double)));
						sprintf(work, scratch_buf, number);
					}
					if (strlen(work) + text_index > 0x17cb) {
						return -1;
					}
					text_index++;
					number_text = text + (text_index - (result != -1) - 2);
					memmove(number_text + strlen(work), text + text_index, strlen(text) + 1 - text_index);
					memcpy(number_text, work, strlen(work));
				}
				break;
			case 'v':
				text_index++;
				if (text[text_index] == 'v') {
					arg_cursor += 4;
				}
				break;
			case 'm':
				text_index++;
				redraw = 1;
				if (text[text_index] == 't') {
					(&(*(int*) (windows + window_offset +
								(IO_WINDOW_CHILDREN))))[(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))] =
						(*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
					(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))++;
					(&(*(int*) (windows + window_offset +
								(IO_WINDOW_CHILDREN))))[(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))] =
						(*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
					(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))++;
					text_index++;
				}
				else if (text[text_index] == 'b') {
					(&(*(int*) (windows + window_offset +
								(IO_WINDOW_CHILDREN))))[(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))] =
						-1;
					(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))++;
					text_index++;
				}
				else {
					(&(*(int*) (windows + window_offset +
								(IO_WINDOW_CHILDREN))))[(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))] =
						-1;
					(*(int*) (windows + window_offset + (IO_WINDOW_CHILD_COUNT)))++;
				}
				break;
			case 'X':
				text[text_index - 1] = ' ';
				present_frame = 1;
				text[text_index] = ' ';
				text_index++;
				break;
			case 'W':
				if (digit == -1) {
					digit = 0;
				}
				result = text[text_index + 1] - '0';
				if (result <= 0 || result >= 9) {
					result = -1;
				}
				window_text = (*(char**) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
										  d2_CurrentWindowId * IO_WINDOW_SIZE + (IO_WINDOW_TEXT)));
				if (strlen(window_text) + strlen(text) < 0x17cf) {
					strncat(window_text, text, text_index);
					strcat(
						(*(char**) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
									d2_CurrentWindowId * IO_WINDOW_SIZE + (IO_WINDOW_TEXT))),
						" "
					);
					(*(IO_WINDOW_FIELD*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
										  d2_CurrentWindowId * IO_WINDOW_SIZE + (IO_WINDOW_STATE))) = 2;
				}
				memmove(text, text + text_index + 2, strlen(text) - text_index);
				text[strlen(text) - text_index] = 0;
				d2_SetForm(digit, result);
				if (result != -1) {
					text_index += 2;
				}
				else {
					text_index++;
				}
				break;
			case 'u':
				inflection_mode = 1;
				target = text_index - (digit != -1 ? 2 : 1);
				memmove(text + target, text + text_index + 1, strlen(text) - text_index);
				text_index = target - 1;
				break;
			case 'U':
				inflection_mode = 2;
				target = text_index - (digit != -1 ? 2 : 1);
				memmove(text + target, text + text_index + 1, strlen(text) - text_index);
				text_index = target - 1;
				break;
			case 'b':
				if (digit != -1) {
					k = 2;
				}
				else {
					k = 1;
				}
				digit = text_index - k;
				if (text[digit] == '%') {
					inflection_mode = 3;
					memmove(text + digit, text + text_index + 1, strlen(text) - text_index);
					text_index = digit - 1;
				}
				else {
					text_index++;
				}
				break;
			case 'B':
				k = (digit != -1 ? 2 : 1);
				digit = text_index - k;
				if (text[digit] == '%') {
					inflection_mode = 4;
					memmove(text + digit, text + text_index + 1, strlen(text) - text_index);
					text_index = digit - 1;
				}
				else {
					text_index++;
				}
				break;
			case 'e':
				inflection_mode = 5;
				k = (digit != -1 ? 2 : 1);
				if (text[text_index + 1] != ' ') {
					target = text_index - k;
					memmove(text + target, text + text_index + 2, strlen(text) + 2 - text_index);
				}
				else {
					target = text_index - k;
					memmove(text + target, text + text_index + 1, strlen(text) + 2 - text_index);
				}
				text_index = target - 1;
				break;
			case 'E':
				inflection_mode = 6;
				k = (digit != -1 ? 2 : 1);
				if (text[text_index + 1] != ' ') {
					target = text_index - k;
					memmove(text + target, text + text_index + 2, strlen(text) + 2 - text_index);
				}
				else {
					target = text_index - k;
					memmove(text + target, text + text_index + 1, strlen(text) + 2 - text_index);
				}
				text_index = target - 1;
				break;
			case 'N':
				text_index++;
				if (digit != -1 && text[text_index - 3] == '%' && text[text_index - 2] != '$') {
					gm_FormatEntityTitleAndName(
						(*(int*) ((arg_cursor += sizeof(int)) - sizeof(int))),
						digit,
						text[text_index] - '0',
						work
					);
					memmove(text + text_index - 4 + strlen(work), text + text_index, strlen(text) + 2 - text_index);
					memcpy(text + text_index - 3, work, strlen(work));
				}
				break;
			case 'a':
				if (text[text_index - 1] == '%') {
					sprintf(work, "%i%c", (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int))), 0x14);
					memmove(
						(text + (text_index + strlen(work) - 1)),
						text + text_index + 1,
						strlen(text) + 1 - text_index
					);
					memcpy(text + text_index - 1, work, strlen(work));
				}
				else {
					sprintf(work, "%c", 0x14);
					memmove(
						(text + (text_index + strlen(work) - 1)),
						text + text_index + 1,
						strlen(text) + 1 - text_index
					);
					memcpy(text + text_index - 1, work, strlen(work));
				}
				break;
			case 'r':
				if (directive == 'r') {
					category = 0;
					memset(random_count, 0, sizeof(random_count));
					value = text[text_index + 1] - '1';
					if (value >= 0 && value <= 9) {
						category = value + 9;
					}
					result = text_index + 3;
					while (isdigit(text[result++])) {
					}
					result = result - text_index - 4;
					strncpy(random_count, text + text_index + 3, result);
					value = atoi(random_count);
					for (k = (int) format_selector; k < txt_EntryCount; k++) {
						if (text_RecordTables.txt_EntryVariantKinds[k] == category) {
							break;
						}
					}
					if (k < txt_EntryCount) {
						random_text = txt_TextTable.txt_TextEntries[(gm_RandomMod(value) & 0xffff) + k];
						if (random_text != 0) {
							memmove(
								text + strlen(random_text) + (text_index - result - 5),
								text + text_index,
								strlen(text) + (result - text_index) + 5
							);
							memcpy(text + text_index - 1, random_text, strlen(random_text));
						}
						break;
					}
					ReportMessage("io_Text(): Missing Random-Text (e.g. {r1})...");
				}
				break;
			case 'D':
				gm_PackGameTime((*(int*) ((arg_cursor += sizeof(int)) - sizeof(int))), date);
				sprintf(
					work,
					"%s %i",
					(txt_TextTable.txt_TextEntries + 0x4c)[gm_GetSeasonFromDate((char*) date)],
					date[1]
				);
				memmove(text + text_index - 2 + strlen(work), text + text_index, strlen(text) + 2 - text_index);
				memcpy(text + text_index - 1, work, strlen(work));
				break;
			case 'G':
				text_index++;
				person = (*(char**) ((arg_cursor += sizeof(char*)) - sizeof(char*)));
				value = *(unsigned char*) person * 14 + 0x48e;
				if (value > 0x4800) {
					source = (char*) value;
				}
				else {
					source = txt_TextTable.txt_TextEntries[value];
					variant = text_RecordTables.txt_EntryVariantKinds[value];
				}
				if (digit != -1) {
					source = io_SelectDelimitedString(source, digit, 4);
					text_index--;
				}
				if (source == 0) {
					source = txt_TextTable.txt_TextEntries[value];
				}
				if (person[5] != 0) {
					sprintf(name_buf, "%s >%s<", source, person + 5);
				}
				else {
					strcpy(name_buf, source);
				}
				if (inflection_mode == 0) {
					if (strlen(name_buf) + text_index > 0x17cb) {
						return -1;
					}
					if (digit != -1) {
						memmove(
							text + text_index - 3 + strlen(name_buf),
							text + text_index,
							strlen(text) + 2 - text_index
						);
					}
					else {
						memmove(
							text + text_index - 2 + strlen(name_buf),
							text + text_index,
							strlen(text) + 2 - text_index
						);
					}
					memcpy(text + text_index - 2, name_buf, strlen(name_buf));
					text_index -= 2;
				}
				else {
					if (inflection_mode == 1 || inflection_mode == 2) {
						article = io_SelectDelimitedString((txt_TextTable.txt_TextEntries + 0x3b)[variant], digit, 4);
						sprintf(work, "%s %s", article, name_buf);
						if (main_GetLanguage() == 0 && inflection_mode == 2) {
							work[0] = toupper(work[0]);
						}
					}
					if (inflection_mode == 3 || inflection_mode == 4) {
						article = io_SelectDelimitedString((txt_TextTable.txt_TextEntries + 0x38)[variant], digit, 4);
						sprintf(work, "%s %s", article, name_buf);
						if (main_GetLanguage() == 0 && inflection_mode == 4) {
							work[0] = toupper(work[0]);
						}
					}
					if (inflection_mode == 5 || inflection_mode == 6) {
						article = io_SelectDelimitedString((txt_TextTable.txt_TextEntries + 0x3e)[variant], digit, 4);
						sprintf(work, "%s %s", article, name_buf);
						if (main_GetLanguage() == 0 && inflection_mode == 6) {
							work[0] = toupper(work[0]);
						}
					}
					if (strlen(work) + text_index > 0x17cb) {
						return -1;
					}
					if (digit != -1) {
						memmove(text + text_index - 3 + strlen(work), text + text_index, strlen(text) + 2 - text_index);
					}
					else {
						memmove(text + text_index - 2 + strlen(work), text + text_index, strlen(text) + 2 - text_index);
					}
					memcpy(text + text_index - 2, work, strlen(work));
					text_index -= 2;
					inflection_mode = 0;
				}
				break;
			case '%':
				text[text_index - 1] = 0x16;
				memmove(text + text_index, text + text_index + 1, strlen(text) + 1 - text_index);
				break;
			case 'F':
				text_index++;
				break;
			default:
				break;
			}
		}
	}
	source = (*(char**) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + d2_CurrentWindowId * IO_WINDOW_SIZE +
						 (IO_WINDOW_TEXT)));
	if (strlen(source) + strlen(text) > 0x17cf) {
		return -1;
	}
	strcat(source, text);
	(*(IO_WINDOW_FIELD*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + d2_CurrentWindowId * IO_WINDOW_SIZE +
						  (IO_WINDOW_STATE))) = 2;
	result = (*(IO_WINDOW_FIELD*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
								   d2_CurrentWindowId * IO_WINDOW_SIZE + (IO_WINDOW_LINES)));
	if (redraw && !present_frame) {
		saved = d2_SuppressTextOutput;
		d2_SuppressTextOutput = 1;
		form = *(int**) ((char*) d2_GuiElementTable +
						 (*(int*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
								   d2_CurrentWindowId * IO_WINDOW_SIZE + (IO_WINDOW_ELEMENT_ID))) *
							 IO_ELEMENT_SIZE +
						 IO_ELEMENT_FORM);
		if (form != 0) {
			if (form[0x198 / 4] != 0) {
				d2_RenderFormToTextures(*form);
			}
			else {
				d2_DrawWindow(d2_CurrentWindowId, d2_ScreenSurface);
			}
		}
		else {
			d2_DrawWindow(d2_CurrentWindowId, d2_ScreenSurface);
		}
		d2_SuppressTextOutput = saved;
	}
	else if (present_frame) {
		d2_RenderAndPresentFrame();
	}
	return result;
}

/* ADDRESS: GOLDTL 0x0051af00 */
/* ADDRESS: GOLDDETL 0x00505970 */
/* ADDRESS: GOLDDE 0x005176d0 */
void io_FormatTextBuffer(char* output, int format_selector, ...)
{
	char haupt_buf[0x17d0];
	char zwischen_buf[0x17d0];
	char slot298[0x100];
	char slot98[0x80];
	char slot258[0x40];
	char slot198[0x40];
	char slot218[0x40];
	char slot1d8[0x40];
	char slot118[0x40];
	char slot158[0x40];
	char tab78[0x20];
	char zahl_buf[0x20];
	char itoa_buf[0x20];
	short datum[6];
	int i = 0;
	int erfolg_flag;
	int art;
	int grammatik_zustand;
	char* eingabe_zeiger;
	char* arg_cursor;
	char* vorlage;
	char* wort;
	int k;
	int e;
	int r;
	int j;
	int wert;
	int ergebnis;
	int stellen;
	int entity;
	int nachkomma;
	int eintrag;
	int zufall;
	char c;

	grammatik_zustand = 0;
	art = 0;
	erfolg_flag = 0;
	if (hst_CommandlineErrorFlag == 0) {
		return;
	}
	arg_cursor = (char*) &format_selector + 4;
	memset(haupt_buf, 0, 0x17d0);
	if (format_selector < 0x4800) {
		vorlage = txt_TextTable.txt_TextEntries[format_selector];
		if (vorlage == 0) {
			return;
		}
		if (strlen(vorlage) > 0x17c0) {
			return;
		}
		strncpy(haupt_buf, vorlage, 0x17c0);
	}
	else {
		strcpy(haupt_buf, (char*) format_selector);
	}
	if (strlen(haupt_buf) == 0) {
		goto done;
	}
	for (;;) {
		if (i > 0x17d0) {
			break;
		}
		for (;;) {
			c = haupt_buf[i];
			if (c != '%' && c != '$' && c != '{') {
				break;
			}
			r = haupt_buf[++i] - '0';
			if (r < 0 || r > 9) {
				r = -1;
			}
			else {
				i++;
			}
			switch (haupt_buf[i]) {
			case 'C':
				i++;
				memset(output, 0, 0x80);
				break;
			case 'S':
			case 's':
				i++;
				j = (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
				if (j > 0x4800) {
					eingabe_zeiger = (char*) j;
				}
				else {
					art = text_RecordTables.txt_EntryVariantKinds[j];
					eingabe_zeiger = txt_TextTable.txt_TextEntries[j];
				}
				k = (r != -1) + 2;
				if (art != 0xff) {
					if (r == -1) {
						r = 1;
					}
					if (haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
						eingabe_zeiger = io_SelectDelimitedString(eingabe_zeiger, r, 4);
					}
					else {
						eingabe_zeiger = io_SelectDelimitedString(eingabe_zeiger, r, 8);
					}
				}
				else if (eingabe_zeiger == 0) {
					eingabe_zeiger = txt_TextTable.txt_TextEntries[j];
				}
				if (grammatik_zustand == 0) {
					if (strlen(eingabe_zeiger) + i > 0x17cb) {
						return;
					}
					ergebnis = i - k;
					memmove(haupt_buf + ergebnis + strlen(eingabe_zeiger), haupt_buf + i, strlen(haupt_buf) + 2 - i);
					memcpy(haupt_buf + ergebnis, eingabe_zeiger, strlen(eingabe_zeiger));
					i = ergebnis;
				}
				else {
					for (e = i - k - 1; e >= 0; e--) {
						if (isdigit(haupt_buf[e])) {
							break;
						}
						if (haupt_buf[e] != ' ') {
							e = -1;
							break;
						}
					}
					if (grammatik_zustand == 1 || grammatik_zustand == 2) {
						if (haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
							ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixU[art], r, 4);
						}
						else {
							ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixU[art], r, 8);
						}
						if (e <= -1) {
							sprintf(zwischen_buf, "%s %s", ergebnis, eingabe_zeiger);
						}
						else {
							k = io_CopyTrailingDigits(haupt_buf, e, slot258);
							sprintf(zwischen_buf, "%s %s %s", ergebnis, slot258, eingabe_zeiger);
							k = i - k;
						}
						if (main_GetLanguage() == 0 && grammatik_zustand == 2) {
							zwischen_buf[0] = toupper(zwischen_buf[0]);
						}
					}
					if (grammatik_zustand == 3 || grammatik_zustand == 4) {
						if (haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
							ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixB[art], r, 4);
						}
						else {
							ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixB[art], r, 8);
						}
						if (e <= -1) {
							sprintf(zwischen_buf, "%s %s", ergebnis, eingabe_zeiger);
						}
						else {
							k = io_CopyTrailingDigits(haupt_buf, e, slot198);
							sprintf(zwischen_buf, "%s %s %s", ergebnis, slot198, eingabe_zeiger);
							k = i - k;
						}
						if (main_GetLanguage() == 0 && grammatik_zustand == 4) {
							zwischen_buf[0] = toupper(zwischen_buf[0]);
						}
					}
					if (grammatik_zustand == 5 || grammatik_zustand == 6) {
						if (haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
							ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixE[art], r, 4);
						}
						else {
							ergebnis = (int) io_SelectDelimitedString(io_DirectivePrefixE[art], r, 8);
						}
						if (e <= -1) {
							sprintf(zwischen_buf, "%s %s", ergebnis, eingabe_zeiger);
						}
						else {
							k = io_CopyTrailingDigits(haupt_buf, e, slot218);
							sprintf(zwischen_buf, "%s %s %s", ergebnis, slot218, eingabe_zeiger);
							k = i - k;
						}
						if (main_GetLanguage() == 0 && grammatik_zustand == 6) {
							zwischen_buf[0] = toupper(zwischen_buf[0]);
						}
					}
					if (strlen(zwischen_buf) + i > 0x17cb) {
						return;
					}
					ergebnis = i - k;
					memmove(haupt_buf + ergebnis + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 2 - i);
					memcpy(haupt_buf + ergebnis, zwischen_buf, strlen(zwischen_buf));
					i = ergebnis;
					grammatik_zustand = 0;
					erfolg_flag = 0;
				}
				break;
			case 'i':
				c = haupt_buf[i + 1];
				if (c == 'i' || c == 'c' || c == 'b' || c == 'a' || c == 'n') {
					i += 2;
				}
				else if (r != -1) {
					j = (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
					if (j > 1 || j == 0) {
						erfolg_flag = 1;
					}
					sprintf(zahl_buf, "%0%ii", r);
					sprintf(zwischen_buf, zahl_buf, j);
					memmove(haupt_buf + i - 3 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 2, zwischen_buf, strlen(zwischen_buf));
				}
				else {
					j = (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
					if (j > 1 || j == 0) {
						erfolg_flag = 1;
					}
					sprintf(zwischen_buf, "%i", j);
					memmove((haupt_buf + (i + strlen(zwischen_buf) - 1)), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
				}
				break;
			case 'I':
				if (r != -1) {
					itoa(r, itoa_buf, 10);
					strcpy(zahl_buf, "%0");
					strcat(zahl_buf, itoa_buf);
					strcat(zahl_buf, "i");
					j = (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
					if (j > 1 || j == 0) {
						erfolg_flag = 1;
					}
					sprintf(zwischen_buf, zahl_buf, j);
					stellen = -1;
					j = strlen(zwischen_buf) / 3 + strlen(zwischen_buf);
					e = j;
					for (k = strlen(zwischen_buf); k >= 0; k--) {
						zahl_buf[e--] = zwischen_buf[k];
						if (k != 0 && stellen > 0 && (stellen + 1) % 3 == 0) {
							zahl_buf[e--] = '.';
						}
						stellen++;
					}
					zahl_buf[j] = 0;
					memmove(haupt_buf + i - 3 + strlen(zahl_buf), haupt_buf + i, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 2, zahl_buf, strlen(zahl_buf));
				}
				else {
					wert = (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
					if (wert > 1 || wert == 0) {
						erfolg_flag = 1;
					}
					if (wert < 0) {
						sprintf(zahl_buf, "%i", -wert);
						stellen = -1;
						j = (strlen(zahl_buf) - 1) / 3 + strlen(zahl_buf);
					}
					else {
						sprintf(zahl_buf, "%i", wert);
						stellen = -1;
						j = (strlen(zahl_buf) - 1) / 3 + strlen(zahl_buf);
					}
					e = j;
					k = strlen(zahl_buf);
					while (k >= 0) {
						zwischen_buf[e--] = zahl_buf[k];
						if (k != 0 && stellen > 0 && (stellen + 1) % 3 == 0) {
							zwischen_buf[e--] = '.';
						}
						stellen++;
						k--;
					}
					zwischen_buf[j] = 0;
					if (wert >= 0) {
						strcpy(slot298, zwischen_buf);
					}
					else {
						strcpy(slot298 + 1, zwischen_buf);
						slot298[0] = '-';
					}
					memmove((haupt_buf + (i + strlen(slot298) - 1)), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 1, slot298, strlen(slot298));
				}
				break;
			case 'T':
				if (haupt_buf[i - 1] == '%') {
					d2_FormatCurrencyString(
						(*(int*) ((arg_cursor += sizeof(int)) - sizeof(int))),
						gm_ActiveTownIndex,
						zwischen_buf
					);
					memmove((haupt_buf + (i + strlen(zwischen_buf) - 1)), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
				}
				break;
			case 'w':
				entity = (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
				strcpy(
					zwischen_buf,
					io_SelectDelimitedString(
						(
							(char**) ((char*) txt_TextTable.txt_TextEntries + 0x26a0)
						)[*(unsigned short*) (((int) gm_TownBaseBlock.gm_TownTable + 0x54) + entity * 189 * 4) * 2],
						1,
						8
					)
				);
				memmove((haupt_buf + (i + strlen(zwischen_buf) - 1)), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
				memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
				break;
			case 'f':
				nachkomma = haupt_buf[i + 1] - '0';
				if (nachkomma > 0 && nachkomma < 9) {
					i++;
				}
				else {
					nachkomma = 0;
				}
				if (r != -1) {
					itoa(r, itoa_buf, 10);
					strcpy(zahl_buf, "%0");
					strcat(zahl_buf, itoa_buf);
					itoa(nachkomma, itoa_buf, 10);
					strcat(zahl_buf, ".");
					strcat(zahl_buf, itoa_buf);
					strcat(zahl_buf, "f");
					{
						double d = (*(double*) ((arg_cursor += sizeof(double)) - sizeof(double)));
						sprintf(zwischen_buf, zahl_buf, d);
					}
					if (strlen(zwischen_buf) + i > 0x17cb) {
						return;
					}
					i++;
					memmove(haupt_buf + i - 4 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 4, zwischen_buf, strlen(zwischen_buf));
				}
				else {
					itoa(nachkomma, itoa_buf, 10);
					strcpy(zahl_buf, "%.");
					strcat(zahl_buf, itoa_buf);
					strcat(zahl_buf, "f");
					{
						double d = (*(double*) ((arg_cursor += sizeof(double)) - sizeof(double)));
						sprintf(zwischen_buf, zahl_buf, d);
					}
					if (strlen(zwischen_buf) + i > 0x17cb) {
						return;
					}
					i++;
					memmove(haupt_buf + i - 3 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 3, zwischen_buf, strlen(zwischen_buf));
				}
				break;
			case 'v':
				i++;
				if (haupt_buf[i] == 'v') {
					arg_cursor += 4;
				}
				break;
			case 'F':
				i++;
				break;
			case 'u':
				k = (r != -1 ? 2 : 1);
				grammatik_zustand = 1;
				memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
				i = i - k - 1;
				break;
			case 'U':
				k = (r != -1 ? 2 : 1);
				grammatik_zustand = 2;
				memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
				i = i - k - 1;
				break;
			case 'b':
				k = (r != -1 ? 2 : 1);
				grammatik_zustand = 3;
				memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
				i = i - k - 1;
				break;
			case 'B':
				k = (r != -1 ? 2 : 1);
				if (haupt_buf[i - k] == '%') {
					grammatik_zustand = 4;
					memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
					i = i - k - 1;
				}
				else {
					i++;
				}
				break;
			case 'e':
				k = (r != -1 ? 2 : 1);
				grammatik_zustand = 5;
				memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
				i = i - k - 1;
				break;
			case 'E':
				k = (r != -1 ? 2 : 1);
				grammatik_zustand = 6;
				memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
				i = i - k - 1;
				break;
			case 'N':
				i++;
				if (r != -1 && haupt_buf[i - 3] == '%' && haupt_buf[i - 2] != '$') {
					gm_FormatEntityTitleAndName(
						(*(int*) ((arg_cursor += sizeof(int)) - sizeof(int))),
						r,
						haupt_buf[i] - '0',
						zwischen_buf
					);
					memmove(haupt_buf + i - 4 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 2 - i);
					memcpy(haupt_buf + i - 3, zwischen_buf, strlen(zwischen_buf));
				}
				break;
			case 'a':
				if (haupt_buf[i - 1] == '%') {
					sprintf(zwischen_buf, "%i%c", (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int))), 0x14);
					memmove((haupt_buf + (i + strlen(zwischen_buf) - 1)), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
				}
				else {
					sprintf(zwischen_buf, "%c", 0x14);
					memmove((haupt_buf + (i + strlen(zwischen_buf) - 1)), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
				}
				break;
			case 'D':
				gm_PackGameTime((*(int*) ((arg_cursor += sizeof(int)) - sizeof(int))), datum);
				sprintf(
					zwischen_buf,
					"%s %i",
					(&txt_TextTable.txt_TextEntries[76])[gm_GetSeasonFromDate((char*) datum)],
					datum[1]
				);
				memmove(haupt_buf + i - 2 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 2 - i);
				memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
				break;
			case 'G':
				i++;
				eintrag = (*(int*) ((arg_cursor += sizeof(int)) - sizeof(int)));
				j = *(unsigned char*) eintrag * 14 + 0x48e;
				if (j > 0x4800) {
					wort = (char*) j;
				}
				else {
					wort = txt_TextTable.txt_TextEntries[j];
					art = text_RecordTables.txt_EntryVariantKinds[j];
				}
				if (r == -1) {
					k = 2;
					r = 1;
				}
				else {
					k = 3;
				}
				wort = io_SelectDelimitedString(wort, r, 4);
				if (wort == 0) {
					wort = txt_TextTable.txt_TextEntries[j];
				}
				if (((char*) eintrag)[5] != 0) {
					sprintf(slot98, "%s >%s<", wort, (char*) eintrag + 5);
				}
				else {
					strcpy(slot98, wort);
				}
				if (grammatik_zustand == 0) {
					if (strlen(slot98) + i > 0x17cb) {
						return;
					}
					eintrag = i - k;
					memmove(haupt_buf + eintrag + strlen(slot98), haupt_buf + i, strlen(haupt_buf) + 2 - i);
					memcpy(haupt_buf + eintrag, slot98, strlen(slot98));
					i = eintrag;
				}
				else {
					for (e = i - k - 1; e >= 0; e--) {
						if (isdigit(haupt_buf[e])) {
							break;
						}
						if (haupt_buf[e] != ' ') {
							e = -1;
							break;
						}
					}
					if (grammatik_zustand == 1 || grammatik_zustand == 2) {
						eintrag = (int) io_SelectDelimitedString(io_DirectivePrefixU[art], r, 4);
						if (e <= -1) {
							sprintf(zwischen_buf, "%s %s", eintrag, slot98);
						}
						else {
							k = io_CopyTrailingDigits(haupt_buf, e, slot1d8);
							sprintf(zwischen_buf, "%s %s %s", eintrag, slot1d8, slot98);
							k = i - k;
						}
						if (main_GetLanguage() == 0 && grammatik_zustand == 2) {
							zwischen_buf[0] = toupper(zwischen_buf[0]);
						}
					}
					if (grammatik_zustand == 3 || grammatik_zustand == 4) {
						eintrag = (int) io_SelectDelimitedString(io_DirectivePrefixB[art], r, 4);
						if (e <= -1) {
							sprintf(zwischen_buf, "%s %s", eintrag, slot98);
						}
						else {
							k = io_CopyTrailingDigits(haupt_buf, e, slot118);
							sprintf(zwischen_buf, "%s %s %s", eintrag, slot118, slot98);
							k = i - k;
						}
						if (main_GetLanguage() == 0 && grammatik_zustand == 4) {
							zwischen_buf[0] = toupper(zwischen_buf[0]);
						}
					}
					if (grammatik_zustand == 5 || grammatik_zustand == 6) {
						eintrag = (int) io_SelectDelimitedString(io_DirectivePrefixE[art], r, 4);
						if (e <= -1) {
							sprintf(zwischen_buf, "%s %s", eintrag, slot98);
						}
						else {
							k = io_CopyTrailingDigits(haupt_buf, e, slot158);
							sprintf(zwischen_buf, "%s %s %s", eintrag, slot158, slot98);
							k = i - k;
						}
						if (main_GetLanguage() == 0 && grammatik_zustand == 6) {
							zwischen_buf[0] = toupper(zwischen_buf[0]);
						}
					}
					if (strlen(zwischen_buf) + i > 0x17cb) {
						return;
					}
					eintrag = i - k;
					memmove(haupt_buf + eintrag + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 2 - i);
					memcpy(haupt_buf + eintrag, zwischen_buf, strlen(zwischen_buf));
					i = eintrag;
					grammatik_zustand = 0;
				}
				break;
			case 'r':
				if (haupt_buf[i] == 'r') {
					zufall = 0;
					memset(tab78, 0, 0x20);
					j = haupt_buf[i + 1] - '1';
					if (j >= 0 && j <= 9) {
						zufall = j + 9;
					}
					r = i + 3;
					while (isdigit(haupt_buf[r++])) {
					}
					r = r - i - 4;
					strncpy(tab78, haupt_buf + i + 3, r);
					j = atoi(tab78);
					for (e = format_selector; e < txt_EntryCount; e++) {
						if (text_RecordTables.txt_EntryVariantKinds[e] == zufall) {
							break;
						}
					}
					if (e < txt_EntryCount) {
						zufall = (int) txt_TextTable.txt_TextEntries[(gm_RandomMod(j) & 0xffff) + e];
						if (zufall != 0) {
							memmove(
								haupt_buf + strlen((char*) zufall) + (i - r - 5),
								haupt_buf + i,
								strlen(haupt_buf) + (r - i) + 5
							);
							memcpy(haupt_buf + i - 1, (char*) zufall, strlen((char*) zufall));
						}
					}
					else {
						ReportMessage("io_Text(): Missing Random-Text (e.g. {r1})...");
					}
				}
				break;
			case '%':
				haupt_buf[i - 1] = 0x16;
				memmove(haupt_buf + i, haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
				break;
			default:
				break;
			}
		}
		i++;
		if (i < strlen(haupt_buf)) {
			continue;
		}
		break;
	}
done:
	strcpy(output, haupt_buf);
}

/* ADDRESS: GOLDTL 0x0051c840 */
int d2_AppendPlaceholderMarkup(int text_id)
{
	char zahl_buf[0xc];
	int grammatik_zustand;
	int art;
	int erfolg_flag = art = grammatik_zustand = 0;
	char muster[0x10] = "XXXXXXXXX";
	int i = 0;
	TEXT_TIME spielzeit;
	short datum[6];
	char itoa_buf[0x14];
	char tab78[0x20];
	char name[0x100];
	TEXT_PERSON person;
	char slot_b[0x40];
	char slot_e[0x40];
	char slot_u[0x40];
	char haupt_buf[0x17d0];
	char zwischen_buf[0x17d0];
	int window_offset;
	char* vorlage;
	char* wort;
	char* praefix;
	int stellen;
	int zufall;
	int k;
	int e;
	int r;
	int j;
	char c;

	memset(&spielzeit, 0, 0xe);
	spielzeit.tag = 4;
	memset(&person, 0, sizeof(person));
	person.kind = 0xb;
	person.value_027 = -1;
	if (hst_CommandlineErrorFlag == 0) {
		return -1;
	}
	window_offset = d2_CurrentWindowId * sizeof(TEXT_WINDOW);
	if ((*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset)).active == 0) {
		return -1;
	}
	memset(haupt_buf, 0, 0x17d0);
	if ((unsigned) text_id < 0x4800) {
		vorlage = txt_TextTable.txt_TextEntries[text_id];
		if (vorlage == 0) {
			return -1;
		}
		if (strlen(vorlage) > 0x17c0) {
			return -1;
		}
		strncpy(haupt_buf, vorlage, 0x17c0);
	}
	else {
		strcpy(haupt_buf, (char*) text_id);
	}
	if (strlen(haupt_buf) != 0) {
		while (i <= 0x17d0) {
			for (;;) {
				c = haupt_buf[i];
				if (c != '%' && c != '$' && c != '{') {
					break;
				}
				r = haupt_buf[++i] - '0';
				if (r < 0 || r > 9) {
					r = -1;
				}
				else {
					i++;
				}
				switch (haupt_buf[i]) {
				case 'C':
					i++;
					memset(
						(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset)).text,
						0,
						0x80
					);
					(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset)).icon_count = 0;
					memset(
						(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset)).icons,
						0,
						sizeof(
							(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset)).icons
						)
					);
					d2_ClearWindowChildren(
						(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset)).id,
						0
					);
					break;
				case 'S':
				case 's':
					if (haupt_buf[i - 1] == '$') {
						memmove(haupt_buf + i + 9, haupt_buf + i + 1, strlen(haupt_buf) - i);
						memset(haupt_buf + i - 1, ' ', 10);
						break;
					}
					art = 0xff;
					if (haupt_buf[i - 1] == '{') {
						i++;
						break;
					}
					i++;
					k = (r != -1) + 2;
					if (grammatik_zustand == 0) {
						if (strlen(muster) + i > 0x17cb) {
							return -1;
						}
						memmove(haupt_buf + i - k + strlen(muster), haupt_buf + i, strlen(haupt_buf) + 2 - i);
						memcpy(haupt_buf + i - k, muster, strlen(muster));
						i -= k;
					}
					else {
						for (e = i - k - 1; e >= 0; e--) {
							if (isdigit(haupt_buf[e])) {
								break;
							}
							if (haupt_buf[e] != ' ') {
								e = -1;
								break;
							}
						}
						if (grammatik_zustand == 1 || grammatik_zustand == 2) {
							if (haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
								praefix = io_SelectDelimitedString(io_DirectivePrefixU[0], r, 4);
							}
							else {
								praefix = io_SelectDelimitedString(io_DirectivePrefixU[0], r, 8);
							}
							if (e <= -1) {
								sprintf(zwischen_buf, "%s %s", praefix, muster);
							}
							else {
								k = io_CopyTrailingDigits(haupt_buf, e, slot_u);
								sprintf(zwischen_buf, "%s %s %s", praefix, slot_u, muster);
								k = i - k;
							}
							if (main_GetLanguage() == 0 && grammatik_zustand == 2) {
								zwischen_buf[0] = toupper(zwischen_buf[0]);
							}
						}
						if (grammatik_zustand == 3 || grammatik_zustand == 4) {
							if (haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
								praefix = io_SelectDelimitedString(io_DirectivePrefixB[0], r, 4);
							}
							else {
								praefix = io_SelectDelimitedString(io_DirectivePrefixB[0], r, 8);
							}
							if (e <= -1) {
								sprintf(zwischen_buf, "%s %s", praefix, muster);
							}
							else {
								k = io_CopyTrailingDigits(haupt_buf, e, slot_b);
								sprintf(zwischen_buf, "%s %s %s", praefix, slot_b, muster);
								k = i - k;
							}
							if (main_GetLanguage() == 0 && grammatik_zustand == 4) {
								zwischen_buf[0] = toupper(zwischen_buf[0]);
							}
						}
						if (grammatik_zustand == 5 || grammatik_zustand == 6) {
							if (haupt_buf[i - 1] == 's' && erfolg_flag == 0) {
								praefix = io_SelectDelimitedString(io_DirectivePrefixE[0], r, 4);
							}
							else {
								praefix = io_SelectDelimitedString(io_DirectivePrefixE[0], r, 8);
							}
							if (e <= -1) {
								sprintf(zwischen_buf, "%s %s", praefix, muster);
							}
							else {
								k = io_CopyTrailingDigits(haupt_buf, e, slot_e);
								sprintf(zwischen_buf, "%s %s %s", praefix, slot_e, muster);
								k = i - k;
							}
							if (main_GetLanguage() == 0 && grammatik_zustand == 6) {
								zwischen_buf[0] = toupper(zwischen_buf[0]);
							}
						}
						if (strlen(zwischen_buf) + i > 0x17cb) {
							return -1;
						}
						memmove(haupt_buf + i - k + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + (k - i));
						memcpy(haupt_buf + i - k, zwischen_buf, strlen(zwischen_buf));
						i -= k;
						grammatik_zustand = 0;
					}
					erfolg_flag = 0;
					break;
				case 'F':
					i++;
					break;
				/* NOLINTNEXTLINE(bugprone-branch-clone): native has both copies */
				case 't':
					((*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
						 .icons[(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
									.icon_count] = (0x1c70));
					(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset)).icon_count++;
					i++;
					break;
				case 'l':
					((*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
						 .icons[(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
									.icon_count] = (0x1c70));
					(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset)).icon_count++;
					i++;
					break;
				case 'T':
					if (haupt_buf[i - 1] == '%') {
						/* Native calls printf here, with the buffer as the format. */
						printf(zwischen_buf, "%i%c", 1000, 0x11);
						memmove(
							(haupt_buf + (i + strlen(zwischen_buf) - 1)),
							haupt_buf + i + 1,
							strlen(haupt_buf) + 1 - i
						);
						memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
					}
					i++;
					break;
				case 'w':
					strcpy(zwischen_buf, io_SelectDelimitedString(txt_TextTable.txt_TextEntries[2596], 1, 8));
					memmove((haupt_buf + (i + strlen(zwischen_buf) - 1)), haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
					memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
					break;
				case 'i':
					c = haupt_buf[i + 1];
					if (c == 'i' || c == 'c' || c == 'b' || c == 'a' || c == 'n' || c == 't') {
						if ((*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
								.icon_count > 0x40) {
							ReportMessage("io_Text(): too many icons before redraw!");
							i += 2;
							break;
						}
						((*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
							 .icons[(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
										.icon_count] = (-1));
						wort = haupt_buf + i + 1;
						/* NOLINTBEGIN(bugprone-branch-clone): native has these equal branches */
						if (*wort == 'a') {
							if ((((TEXT_WINDOW*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId]).kind ==
									0x53 ||
								(((TEXT_WINDOW*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId]).kind ==
									0x55) {
								((*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
									 .icons[(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
															  window_offset))
												.icon_count] = (-1));
							}
							else {
								((*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
									 .icons[(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
															  window_offset))
												.icon_count] = (-1));
							}
						}
						else if (*wort == 'n') {
							if ((((TEXT_WINDOW*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId]).kind ==
									0x53 ||
								(((TEXT_WINDOW*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId]).kind ==
									0x55) {
								((*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
									 .icons[(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
															  window_offset))
												.icon_count] = (-1));
							}
							else {
								((*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
									 .icons[(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
															  window_offset))
												.icon_count] = (-1));
							}
						}
						else if (*wort == 't') {
							if ((((TEXT_WINDOW*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId]).kind ==
									0x53 ||
								(((TEXT_WINDOW*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId]).kind ==
									0x55) {
								((*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
									 .icons[(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
															  window_offset))
												.icon_count] = (2));
							}
							else {
								((*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
									 .icons[(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
															  window_offset))
												.icon_count] = (5));
							}
						}
						else {
							((*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
								 .icons[(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
														  window_offset))
											.icon_count] = (2));
						}
						/* NOLINTEND(bugprone-branch-clone) */
						(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
							.icon_count++;
						i += 2;
						break;
					}
					if (r != -1) {
						itoa(r, itoa_buf, 10);
						strcpy(zahl_buf, "%0");
						strcat(zahl_buf, itoa_buf);
						strcat(zahl_buf, "i");
						erfolg_flag = 2;
						sprintf(zwischen_buf, zahl_buf, 999);
						stellen = -1;
						j = strlen(zwischen_buf) / 3 + strlen(zwischen_buf);
						e = j;
						for (k = strlen(zwischen_buf); k >= 0; k--) {
							zahl_buf[e--] = zwischen_buf[k];
							if (k != 0 && stellen > 0 && (stellen + 1) % 3 == 0) {
								zahl_buf[e--] = '.';
							}
							stellen++;
						}
						zahl_buf[j] = 0;
						memmove(haupt_buf + i - 3 + strlen(zahl_buf), haupt_buf + i, strlen(haupt_buf) + 1 - i);
						memcpy(haupt_buf + i - 2, zahl_buf, strlen(zahl_buf));
					}
					else {
						erfolg_flag = 2;
						sprintf(zahl_buf, "%i", 999);
						stellen = -1;
						j = (strlen(zahl_buf) - 1) / 3 + strlen(zahl_buf);
						e = j;
						for (k = strlen(zahl_buf); k >= 0; k--) {
							zwischen_buf[e--] = zahl_buf[k];
							if (k != 0 && stellen > 0 && (stellen + 1) % 3 == 0) {
								zwischen_buf[e--] = '.';
							}
							stellen++;
						}
						zwischen_buf[j] = 0;
						memmove(
							(haupt_buf + (i + strlen(zwischen_buf) - 1)),
							haupt_buf + i + 1,
							strlen(haupt_buf) + 1 - i
						);
						memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
					}
					break;
				case 'I':
					if (r != -1) {
						sprintf(zahl_buf, "%0%ii", r);
						sprintf(zwischen_buf, zahl_buf, 9999);
						memmove(haupt_buf + i - 3 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 1 - i);
						memcpy(haupt_buf + i - 2, zwischen_buf, strlen(zwischen_buf));
					}
					else {
						sprintf(zwischen_buf, "%i", 9999);
						memmove(
							(haupt_buf + (i + strlen(zwischen_buf) - 1)),
							haupt_buf + i + 1,
							strlen(haupt_buf) + 1 - i
						);
						memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
					}
					break;
				case 'm':
					i++;
					if (haupt_buf[i] == 't') {
						((*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
							 .icons[(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
										.icon_count] = (0x1c70));
						(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
							.icon_count++;
						((*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
							 .icons[(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
										.icon_count] = (0x1c70));
						(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
							.icon_count++;
						i++;
					}
					else if (haupt_buf[i] == 'b') {
						((*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
							 .icons[(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
										.icon_count] = (-1));
						(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
							.icon_count++;
						i++;
					}
					else {
						((*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
							 .icons[(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
										.icon_count] = (-1));
						(*(TEXT_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + window_offset))
							.icon_count++;
					}
					break;
				case 'W':
					if (r == -1) {
						r = 0;
					}
					e = haupt_buf[i + 1] - '0';
					if (e <= 0 || e >= 9) {
						e = -1;
					}
					if (strlen((((TEXT_WINDOW*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId]).text) +
							strlen(haupt_buf) <
						0x17cf) {
						strncat(
							(((TEXT_WINDOW*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId]).text,
							haupt_buf,
							i
						);
						strcat(
							(((TEXT_WINDOW*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId]).text,
							" "
						);
						(((TEXT_WINDOW*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId]).redraw = 2;
					}
					memmove(haupt_buf, haupt_buf + i + 2, strlen(haupt_buf) - i);
					haupt_buf[strlen(haupt_buf) - i] = 0;
					d2_SetForm(r, e);
					if (e != -1) {
						i += 2;
					}
					else {
						i++;
					}
					break;
				case 'u':
					k = (r != -1 ? 2 : 1);
					grammatik_zustand = 1;
					memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
					i = i - k - 1;
					break;
				case 'U':
					k = (r != -1 ? 2 : 1);
					grammatik_zustand = 2;
					memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
					i = i - k - 1;
					break;
				case 'b':
					k = (r != -1 ? 2 : 1);
					if (haupt_buf[i - k] == '%') {
						grammatik_zustand = 3;
						memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
						i = i - k - 1;
					}
					else {
						i++;
					}
					break;
				case 'B':
					k = (r != -1 ? 2 : 1);
					if (haupt_buf[i - k] == '%') {
						grammatik_zustand = 4;
						memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) - i);
						i = i - k - 1;
					}
					else {
						i++;
					}
					break;
				case 'e':
					grammatik_zustand = 5;
					k = (r != -1 ? 2 : 1);
					if (haupt_buf[i + 1] != ' ') {
						memmove(haupt_buf + i - k, haupt_buf + i + 2, strlen(haupt_buf) + 2 - i);
					}
					else {
						memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) + 2 - i);
					}
					i = i - k - 1;
					break;
				case 'E':
					grammatik_zustand = 6;
					k = (r != -1 ? 2 : 1);
					if (haupt_buf[i + 1] != ' ') {
						memmove(haupt_buf + i - k, haupt_buf + i + 2, strlen(haupt_buf) + 2 - i);
					}
					else {
						memmove(haupt_buf + i - k, haupt_buf + i + 1, strlen(haupt_buf) + 2 - i);
					}
					i = i - k - 1;
					break;
				case 'N':
					i++;
					if (r != -1 && haupt_buf[i - 3] == '%' && haupt_buf[i - 2] != '$') {
						strcpy(zwischen_buf, "Spielername");
						memmove(haupt_buf + i - 4 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 2 - i);
						memcpy(haupt_buf + i - 3, zwischen_buf, strlen(zwischen_buf));
					}
					break;
				case 'a':
					if (haupt_buf[i - 1] == '%') {
						sprintf(zwischen_buf, "%i%c", 4, 0x14);
						memmove(
							(haupt_buf + (i + strlen(zwischen_buf) - 1)),
							haupt_buf + i + 1,
							strlen(haupt_buf) + 1 - i
						);
						memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
					}
					else {
						sprintf(zwischen_buf, "%c", 0x14);
						memmove(
							(haupt_buf + (i + strlen(zwischen_buf) - 1)),
							haupt_buf + i + 1,
							strlen(haupt_buf) + 1 - i
						);
						memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
					}
					break;
				case 'r':
					if (haupt_buf[i] == 'r') {
						zufall = 0;
						memset(tab78, 0, 0x20);
						j = haupt_buf[i + 1] - '1';
						if (j >= 0 && j <= 9) {
							zufall = j + 9;
						}
						r = i + 3;
						while (isdigit(haupt_buf[r++])) {
						}
						r = r - i - 4;
						strncpy(tab78, haupt_buf + i + 3, r);
						j = atoi(tab78);
						for (e = text_id; e < txt_EntryCount; e++) {
							if (text_RecordTables.txt_EntryVariantKinds[e] == zufall) {
								break;
							}
						}
						if (e < txt_EntryCount) {
							zufall = (int) txt_TextTable.txt_TextEntries[(gm_RandomMod(j) & 0xffff) + e];
							if (zufall != 0) {
								memmove(
									haupt_buf + strlen((char*) zufall) + (i - r - 5),
									haupt_buf + i,
									strlen(haupt_buf) + (r - i) + 5
								);
								memcpy(haupt_buf + i - 1, (char*) zufall, strlen((char*) zufall));
							}
						}
						else {
							ReportMessage("io_Text(): Missing Random-Text (e.g. {r1})...");
						}
					}
					break;
				case 'D':
					gm_PackGameTime((int) &spielzeit, datum);
					sprintf(
						zwischen_buf,
						"%s %i",
						(&txt_TextTable.txt_TextEntries[76])[gm_GetSeasonFromDate((char*) datum)],
						datum[1]
					);
					memmove(haupt_buf + i - 2 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 2 - i);
					memcpy(haupt_buf + i - 1, zwischen_buf, strlen(zwischen_buf));
					break;
				case 'G':
					i++;
					j = person.kind * 14 + 0x48e;
					if (j > 0x4800) {
						wort = (char*) j;
					}
					else {
						wort = txt_TextTable.txt_TextEntries[j];
						art = text_RecordTables.txt_EntryVariantKinds[j];
					}
					if (r != -1) {
						wort = io_SelectDelimitedString(wort, r, 4);
						i--;
					}
					if (wort == 0) {
						wort = txt_TextTable.txt_TextEntries[j];
					}
					if (person.name[0] != 0) {
						sprintf(name, "%s >%s<", wort, person.name);
					}
					else {
						strcpy(name, wort);
					}
					if (grammatik_zustand == 0) {
						if (strlen(name) + i > 0x17cb) {
							return -1;
						}
						if (r != -1) {
							memmove(haupt_buf + i - 3 + strlen(name), haupt_buf + i, strlen(haupt_buf) + 2 - i);
						}
						if (r == -1) {
							memmove(haupt_buf + i - 2 + strlen(name), haupt_buf + i, strlen(haupt_buf) + 2 - i);
						}
						memcpy(haupt_buf + i - 2, name, strlen(name));
						i -= 2;
					}
					else {
						if (grammatik_zustand == 1 || grammatik_zustand == 2) {
							wort = io_SelectDelimitedString(io_DirectivePrefixU[art], r, 4);
							sprintf(zwischen_buf, "%s %s", wort, name);
							if (main_GetLanguage() == 0 && grammatik_zustand == 2) {
								zwischen_buf[0] = toupper(zwischen_buf[0]);
							}
						}
						if (grammatik_zustand == 3 || grammatik_zustand == 4) {
							wort = io_SelectDelimitedString(io_DirectivePrefixB[art], r, 4);
							sprintf(zwischen_buf, "%s %s", wort, name);
							if (main_GetLanguage() == 0 && grammatik_zustand == 4) {
								zwischen_buf[0] = toupper(zwischen_buf[0]);
							}
						}
						if (grammatik_zustand == 5 || grammatik_zustand == 6) {
							wort = io_SelectDelimitedString(io_DirectivePrefixE[art], r, 4);
							sprintf(zwischen_buf, "%s %s", wort, name);
							if (main_GetLanguage() == 0 && grammatik_zustand == 6) {
								zwischen_buf[0] = toupper(zwischen_buf[0]);
							}
						}
						if (strlen(zwischen_buf) + i > 0x17cb) {
							return -1;
						}
						if (r != -1) {
							memmove(haupt_buf + i - 3 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 2 - i);
						}
						else {
							memmove(haupt_buf + i - 2 + strlen(zwischen_buf), haupt_buf + i, strlen(haupt_buf) + 2 - i);
						}
						memcpy(haupt_buf + i - 2, zwischen_buf, strlen(zwischen_buf));
						grammatik_zustand = 0;
						i -= 2;
					}
					break;
				case '%':
					haupt_buf[i - 1] = 0x16;
					memmove(haupt_buf + i, haupt_buf + i + 1, strlen(haupt_buf) + 1 - i);
					break;
				default:
					break;
				}
			}
			i++;
			if (i < strlen(haupt_buf)) {
				continue;
			}
			break;
		}
	}
	if (strlen((((TEXT_WINDOW*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId]).text) +
			strlen(haupt_buf) >
		0x17cf) {
		return -1;
	}
	strcat((((TEXT_WINDOW*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId]).text, haupt_buf);
	(((TEXT_WINDOW*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId]).redraw = 2;
	return 0;
}
