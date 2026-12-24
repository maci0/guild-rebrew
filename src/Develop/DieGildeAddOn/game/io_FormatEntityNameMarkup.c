#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char* txt_TextEntries[];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOnServer/server_internal.h"
extern char str_empty[];
extern char* gm_CityEntity;

#include <string.h>

int sprintf(char*, const char*, ...);
char* io_SelectDelimitedString(char*, int, int);

/* genitive ending test on the last character of a name */
#define ENDS_APOSTROPHE(x)                                                                                             \
	((x)[strlen(x) - 1] == 's' || (x)[strlen(x) - 1] == 'z' || (unsigned char) (x)[strlen(x) - 1] == -0x21 ||          \
	 (x)[strlen(x) - 1] == 'x')

/* ADDRESS: GOLDTL 0x005186c0 */
/* ADDRESS: GOLDDETL 0x00503130 */
/* ADDRESS: GOLDDE 0x00514e90 */
int io_FormatEntityNameMarkup(int entityIndex, unsigned char name_variant, unsigned char format, char* out)
{
	unsigned char b1[0x100];
	unsigned char b3[0x100];
	unsigned char b2[0x100];
	unsigned char loc[0x21c];
	unsigned char* p;
	int i;
	b1[0] = str_empty[0];
	memset(&b1[1], 0, 255);
	b3[0] = str_empty[0];
	memset(&b3[1], 0, 255);
	b2[0] = str_empty[0];
	memset(&b2[1], 0, 255);
	if (entityIndex < 0 || entityIndex >= 0x300) {
		strcpy(out, txt_TextEntries[1165]);
		return 0;
	}
	if (entityIndex != 0xfffe) {
		p = (unsigned char*) gm_EntitySlotTable + entityIndex * 0x21c;
	}
	else {
		memset(loc, 0, 0x21c);
		p = loc;
		strcpy((char*) p + 0x30, txt_TextEntries[278]);
	}
	if (p == (unsigned char*) gm_CityEntity) {
		strcpy(out, gm_TownTable + gm_ActiveTownIndex * 0x2f4);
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
				io_SelectDelimitedString(txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + p[0xd]], 1, 4),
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
					io_SelectDelimitedString(txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + p[0x166]], 1, 4),
					(char*) p + 0x30,
					(char*) p + 0x40
				);
			}
			else {
				sprintf(
					out,
					"%s %s",
					io_SelectDelimitedString(txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + p[0x166]], 1, 4),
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
				io_SelectDelimitedString(txt_TextEntries[(p[9] != 0 ? 0x18f : 0x130) + p[0x164]], 1, 4),
				(char*) p + 0x30
			);
		}
		else if (p[0x165]) {
			sprintf(
				out,
				"%s$A%s",
				io_SelectDelimitedString(txt_TextEntries[(p[9] != 0 ? 0x230 : 0x20d) + p[0x165]], 1, 4),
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
		sprintf(out, "%s", io_SelectDelimitedString(txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + p[0x166]], 1, 4));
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
			strcpy((char*) b3, io_SelectDelimitedString(txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + p[0xd]], 1, 4));
		}
		if (p[0x166]) {
			strcpy((char*) b2, io_SelectDelimitedString(txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + p[0x166]], 1, 4));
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
				io_SelectDelimitedString(txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + p[0xd]], name_variant, 4)
			);
		}
		if (i != 0) {
			strcpy(
				(char*) b2,
				io_SelectDelimitedString(txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + i], name_variant, 4)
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
