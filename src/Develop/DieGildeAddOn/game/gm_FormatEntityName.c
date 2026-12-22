#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/entity.h"
extern char* txt_TextEntries[];
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOnServer/server_internal.h"

#include <stdio.h>
#include <string.h>
extern char str_empty[];
char* txt_GetPackedStringEntry(char*, int, int);

/* Native cases3-9 compare the zero-extended byte to -33 (514807/51491c); preserve that failed sharp-s test. */
#define ENDS_APOSTROPHE(x)                                                                                             \
	((x)[strlen(x) - 1] == 's' || (x)[strlen(x) - 1] == 'z' || (unsigned char) (x)[strlen(x) - 1] == -0x21 ||          \
	 (x)[strlen(x) - 1] == 'x')

/* ADDRESS: GOLD 0x00514400 */
/* ADDRESS: GOLDDE 0x005143d0 */
int gm_FormatEntityName(int entityId, unsigned char gramCase, unsigned char formatMode, char* outBuf)
{
	unsigned char b1[0x100];
	unsigned char b3[0x100];
	unsigned char b2[0x100];
	unsigned char loc[0x21c];
	char* p;
	int i;

	b1[0] = str_empty[0];
	memset(&b1[1], 0, 255);
	b3[0] = str_empty[0];
	memset(&b3[1], 0, 255);
	b2[0] = str_empty[0];
	memset(&b2[1], 0, 255);
	if (entityId < 0 || entityId == 0xffff) {
		strcpy(outBuf, (*(char**) 0x1440ac8));
		return 0;
	}
	if (entityId != 0xfffe) {
		p = (char*) g_slot_table + entityId * 0x21c;
	}
	else {
		memset(loc, 0, 0x21c);
		p = (char*) loc;
		strcpy(p + 0x30, txt_TextEntries_view_at_1104[2]);
	}
	if (p == gm_CityEntity) {
		strcpy(outBuf, gm_TownTable + gm_ActiveTownIndex * 0x2f4);
		if (gramCase == 2) {
			strcat(outBuf, "'s");
		}
		return 1;
	}
	switch (formatMode) {
	case 1:
		strcpy(outBuf, p + 0x30);
		if (gramCase == 2) {
			if (outBuf[strlen(outBuf) - 1] == 's' || outBuf[strlen(outBuf) - 1] == 'z' ||
				(unsigned char) outBuf[strlen(outBuf) - 1] == 0xdf || outBuf[strlen(outBuf) - 1] == 'x') {
				strcat(outBuf, "'");
			}
			else {
				strcat(outBuf, "s");
			}
		}
		break;
	case 2:
		if (((ENTITY_SLOT*) p)->is_active.u8) {
			if (!p[0x40]) {
				sprintf(
					outBuf,
					"%s %s",
					txt_GetPackedStringEntry(
						txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + ((ENTITY_SLOT*) p)->is_active.u8],
						1,
						4
					),
					p + 0x30
				);
			}
			else {
				sprintf(
					outBuf,
					"%s %s %s",
					txt_GetPackedStringEntry(
						txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + ((ENTITY_SLOT*) p)->is_active.u8],
						1,
						4
					),
					p + 0x30,
					p + 0x40
				);
			}
		}
		else {
			sprintf(outBuf, "%s", p + 0x30);
		}
		break;
	case 3:
		if (((ENTITY_SLOT*) p)->f_166.u8) {
			if (p[0x40]) {
				sprintf(
					outBuf,
					"%s %s %s",
					txt_GetPackedStringEntry(
						txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + ((ENTITY_SLOT*) p)->f_166.u8],
						1,
						4
					),
					p + 0x30,
					p + 0x40
				);
			}
			else {
				sprintf(
					outBuf,
					"%s %s",
					txt_GetPackedStringEntry(
						txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + ((ENTITY_SLOT*) p)->f_166.u8],
						1,
						4
					),
					p + 0x30
				);
			}
		}
		else if (p[0x40]) {
			sprintf(outBuf, "%s %s", p + 0x30, p + 0x40);
		}
		else {
			sprintf(outBuf, "%s", p + 0x30);
		}
		if (gramCase == 2) {
			if (ENDS_APOSTROPHE((char*) p + 0x40)) {
				strcat(outBuf, "'");
			}
			else {
				strcat(outBuf, "s");
			}
		}
		break;
	case 4:
		if (((ENTITY_SLOT*) p)->occupation_code.u8) {
			i = ((ENTITY_SLOT*) p)->occupation_code.u8;
			i += p[9] != 0 ? 0x18f : 0x130;
			sprintf(
				outBuf,
				"%s %s",
				txt_GetPackedStringEntry(
					txt_TextEntries[i],
					1,
					4
				),
				p + 0x30
			);
		}
		else if (((ENTITY_SLOT*) p)->role_id.u8) {
			sprintf(
				outBuf,
				"%s %s",
				txt_GetPackedStringEntry(
					txt_TextEntries[(p[9] != 0 ? 0x230 : 0x20d) + ((ENTITY_SLOT*) p)->role_id.u8],
					1,
					4
				),
				p + 0x30
			);
		}
		else {
			sprintf(outBuf, "%s", p + 0x30);
		}
		if (gramCase == 2) {
			if (ENDS_APOSTROPHE((char*) p + 0x30)) {
				strcat(outBuf, "'");
			}
			else {
				strcat(outBuf, "s");
			}
		}
		break;
	case 5:
		sprintf(
			outBuf,
			"%s",
			txt_GetPackedStringEntry(txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + ((ENTITY_SLOT*) p)->f_166.u8], 1, 4)
		);
		break;
	case 6:
		if (p[0x40]) {
			char* name;
			char c;
			unsigned int delta;

			name = p + 0x40;
			delta = (unsigned int) outBuf - (unsigned int) name;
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
			delta = (unsigned int) outBuf - (unsigned int) name;
			do {
				c = *name;
				*(delta + name) = c;
				name++;
			} while (c != 0);
		}
		break;
	case 7:
		if (gramCase == 2) {
			if (ENDS_APOSTROPHE((char*) p + 0x40)) {
				if (p[0x40]) {
					sprintf(outBuf, "%s %s'", p + 0x30, p + 0x40);
				}
				else {
					sprintf(outBuf, "%s'", p + 0x30);
				}
			}
			else if (p[0x40]) {
				sprintf(outBuf, "%s %ss", p + 0x30, p + 0x40);
			}
			else {
				sprintf(outBuf, "%ss", p + 0x30);
			}
		}
		else if (p[0x40]) {
			sprintf(outBuf, "%s %s", p + 0x30, p + 0x40);
		}
		else {
			sprintf(outBuf, "%s", p + 0x30);
		}
		break;
	case 8:
		if (((ENTITY_SLOT*) p)->is_active.u8) {
			strcpy(
				(char*) b3,
				txt_GetPackedStringEntry(
					txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + ((ENTITY_SLOT*) p)->is_active.u8],
					gramCase,
					4
				)
			);
		}
		if (((ENTITY_SLOT*) p)->f_166.u8) {
			strcpy(
				(char*) b2,
				txt_GetPackedStringEntry(
					txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + ((ENTITY_SLOT*) p)->f_166.u8],
					gramCase,
					4
				)
			);
		}
		if (gramCase == 2) {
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
			sprintf(outBuf, "%s %s", (char*) b2, (char*) b1);
		}
		else {
			sprintf(outBuf, "%s %s", (char*) b3, (char*) b1);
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
				txt_GetPackedStringEntry(
					txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + ((ENTITY_SLOT*) p)->is_active.u8],
					gramCase,
					4
				)
			);
		}
		if (i != 0) {
			strcpy(
				(char*) b2,
				txt_GetPackedStringEntry(txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + i], gramCase, 4)
			);
		}
		if (gramCase == 2) {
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
			sprintf(outBuf, "%s %s", (char*) b2, (char*) b1);
		}
		else {
			sprintf(outBuf, "%s %s", (char*) b3, (char*) b1);
		}
		break;
	}
	return 1;
}
