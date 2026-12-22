#include "Develop/DieGildeAddOn/game/entity_slot.h"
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

/* ADDRESS: GOLDTL 0x00517c00 */
/* ADDRESS: GOLDDETL 0x00502670 */
int gm_FormatEntityTitleAndName(int entityIndex, unsigned char a2, int a3, char* nameOut)
{
	char* nameOut_local = nameOut;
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
	if (entityIndex < 0 || entityIndex == 0xffff) {
		strcpy(nameOut_local, txt_NoEntityName);
		return 0;
	}
	if (!(entityIndex == 0xfffe)) {
		p = gm_EntitySlotTable + entityIndex * 0x21c;
	}
	else {
		memset(loc, 0, 0x21c);
		p = (char*) loc;
		strcpy(p + 0x30, txt_TextEntries_view_at_1104[2]);
	}
	if (p == gm_CityEntity) {
		strcpy(nameOut_local, gm_TownTable + gm_ActiveTownIndex * 0x2f4);
		if (a2 != 2) {
			return 1;
		}
		strcat(nameOut_local, "'s");
		return 1;
	}
	switch (a3 & 0xff) {
	case 1:
		strcpy(nameOut_local, p + 0x30);
		if (a2 != 2) {
			break;
		}
		if (nameOut_local[strlen(nameOut_local) - 1] == 's' || nameOut_local[strlen(nameOut_local) - 1] == 'z' ||
			(unsigned char) nameOut_local[strlen(nameOut_local) - 1] == 0xdf ||
			nameOut_local[strlen(nameOut_local) - 1] == 'x') {
			strcat(nameOut_local, "'");
		}
		else {
			strcat(nameOut_local, "s");
		}
		return 1;
	case 2:
		if (((ENTITY_SLOT*) p)->is_active.u8) {
			if (!p[0x40]) {
				sprintf(
					nameOut_local,
					"%s %s",
					io_SelectDelimitedString(
						txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + ((ENTITY_SLOT*) p)->is_active.u8],
						1,
						4
					),
					p + 0x30
				);
			}
			else {
				sprintf(
					nameOut_local,
					"%s %s %s",
					io_SelectDelimitedString(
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
			sprintf(nameOut_local, "%s", p + 0x30);
		}
		return 1;
	case 3:
		if (((ENTITY_SLOT*) p)->f_166.u8) {
			if (p[0x40]) {
				sprintf(
					nameOut_local,
					"%s %s %s",
					io_SelectDelimitedString(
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
					nameOut_local,
					"%s %s",
					io_SelectDelimitedString(
						txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + ((ENTITY_SLOT*) p)->f_166.u8],
						1,
						4
					),
					p + 0x30
				);
			}
		}
		else if (p[0x40]) {
			sprintf(nameOut_local, "%s %s", p + 0x30, p + 0x40);
		}
		else {
			sprintf(nameOut_local, "%s", p + 0x30);
		}
		if (a2 != 2) {
			break;
		}
		if (ENDS_APOSTROPHE((char*) p + 0x40)) {
			strcat(nameOut_local, "'");
		}
		else {
			strcat(nameOut_local, "s");
		}
		goto ret_one;
	case 4:
		if (((ENTITY_SLOT*) p)->occupation_code.u8) {
			sprintf(
				nameOut_local,
				"%s %s",
				io_SelectDelimitedString(
					txt_TextEntries[(p[9] != 0 ? 0x18f : 0x130) + ((ENTITY_SLOT*) p)->occupation_code.u8],
					1,
					4
				),
				p + 0x30
			);
		}
		else if (((ENTITY_SLOT*) p)->role_id.u8) {
			sprintf(
				nameOut_local,
				"%s %s",
				io_SelectDelimitedString(
					txt_TextEntries[(p[9] != 0 ? 0x230 : 0x20d) + ((ENTITY_SLOT*) p)->role_id.u8],
					1,
					4
				),
				p + 0x30
			);
		}
		else {
			sprintf(nameOut_local, "%s", p + 0x30);
		}
		if (a2 != 2) {
			break;
		}
		if (ENDS_APOSTROPHE((char*) p + 0x30)) {
			strcat(nameOut_local, "'");
		}
		else {
			strcat(nameOut_local, "s");
		}
		return 1;
	case 5:
		sprintf(
			nameOut_local,
			"%s",
			io_SelectDelimitedString(txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + ((ENTITY_SLOT*) p)->f_166.u8], 1, 4)
		);
		return 1;
	case 6:
		if (p[0x40]) {
			strcpy(nameOut_local, p + 0x40);
		}
		else {
			strcpy(nameOut_local, p + 0x30);
		}
		return 1;
	case 7:
		if (a2 == 2) {
			if (ENDS_APOSTROPHE((char*) p + 0x40)) {
				if (p[0x40]) {
					sprintf(nameOut_local, "%s %s'", p + 0x30, p + 0x40);
				}
				else {
					sprintf(nameOut_local, "%s'", p + 0x30);
				}
			}
			else if (p[0x40]) {
				sprintf(nameOut_local, "%s %ss", p + 0x30, p + 0x40);
			}
			else {
				sprintf(nameOut_local, "%ss", p + 0x30);
			}
		}
		else if (p[0x40]) {
			sprintf(nameOut_local, "%s %s", p + 0x30, p + 0x40);
		}
		else {
			sprintf(nameOut_local, "%s", p + 0x30);
		}
		goto ret_one;
	case 8:
		if (((ENTITY_SLOT*) p)->is_active.u8) {
			strcpy(
				(char*) b3,
				io_SelectDelimitedString(
					txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + ((ENTITY_SLOT*) p)->is_active.u8],
					a2,
					4
				)
			);
		}
		if (((ENTITY_SLOT*) p)->f_166.u8) {
			strcpy(
				(char*) b2,
				io_SelectDelimitedString(
					txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + ((ENTITY_SLOT*) p)->f_166.u8],
					a2,
					4
				)
			);
		}
		if (a2 == 2) {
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
			sprintf(nameOut_local, "%s %s", (char*) b2, (char*) b1);
			return 1;
		}
		else {
			sprintf(nameOut_local, "%s %s", (char*) b3, (char*) b1);
			return 1;
		}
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
					txt_TextEntries[(p[9] != 0 ? 0x11e : 0x114) + ((ENTITY_SLOT*) p)->is_active.u8],
					a2,
					4
				)
			);
		}
		if (i != 0) {
			strcpy((char*) b2, io_SelectDelimitedString(txt_TextEntries[(p[9] != 0 ? 0x27b : 0x253) + i], a2, 4));
		}
		if (a2 == 2) {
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
		sprintf(nameOut_local, "%s %s", (char*) (i != 0 ? b2 : b3), (char*) b1);
		return 1;
	}
ret_one:
	return 1;
}
unsigned char _dpad_149d188[33176];
unsigned char _dpad_14a5320[620];
unsigned char _dpad_14abc28[38612];
