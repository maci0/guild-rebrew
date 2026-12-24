#include <stdio.h>
#include <string.h>
#pragma intrinsic(memset)
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
extern char d2_FormRecordsV1[96][3796];
extern char d2_FormRecordsV2[96][4124];
extern char* d3_FlaggedObjects[];
extern GOLD_GUI_WINDOW d2_Windows[];
extern char d2_FormPageWindows[];
extern char d2_Forms[];
extern char* txt_TextEntries[];

extern char str_empty[];
extern int d2_LoadFormDirectFlag;
extern int g_1038580;
extern int d2_MaxAllocatedElementId;
extern int d2_WinBorderResourceId;
extern int vfs_RootDir;
extern char s_67d268[];
extern char s_67d774[];

void* vfs_Tfopen(const char* name, const char* mode, void* root);
unsigned int vfs_ReadData(void* buf, unsigned int size, unsigned int count, void* stream);
int vfs_fseek(void* f, int off, int whence);
void CloseVfsStream(void* f);
#if defined(REBREW_GOLD)
int d2_CreateWindow(short, short, short, int, unsigned int);
#else
int d2_CreateWindow(int a, int b, int c, int d, int e);
#endif
int d2_CreateChildWindow(short, short, short, short, unsigned int, int);
void d2_SetBackgroundTexture(char* name, int win);
int d2_FindResourceByName(const char* name);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
int txt_FindEntryIndex(const char*);
#if defined(REBREW_GOLD)
int d2_AddWindowValueGauge(
	int x,
	int y,
	unsigned char barLength,
	int value,
	int maxValue,
	int resourceId,
	unsigned char flags,
	int windowId
);
#else
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
#endif
#if defined(REBREW_GOLD)
void d2_PositionControl(short, short, int);
#else
void d2_PositionControl(int x, int y, int slot);
#endif

#define I32(p) (*(int*) (p))
#define S16(p) (*(short*) (p))
#define U8(p) (*(unsigned char*) (p))
#define F32(p) (*(float*) (p))

#if defined(REBREW_GOLD)
extern char* txt_TextEntries[18432];
extern char d2_Forms[];
extern int d2_CurrentFormIndex;
extern char d2_FormsPath[];
extern short d2_ViewportWidth;
/* ADDRESS: GOLD 0x004741e0 */
/* ADDRESS: GOLDDE 0x004741f0 */
int d2_LoadForm(short x, short y, char* name)
{
	int window_height;
	char message[256];
	char path[256] = "";
	char header[5];
	char* file;
	int version;
	int count;
	int slot;
	int dialogOff;
	int dialogWords;
	int* winSlot;
	int p;
	int* q;
	int i;
	int j;
	char* record;
	char* legacy_form_record;
	char* form_v2_parent_slot;
	char* window;
	char* current;
	int windowID;
	int resource;
	int element;
	char* coords;
	char* imageName;
	unsigned char* aux;
	unsigned char aux0;

	strcpy(path, name);
	if (!I32(((int) &d2_LoadFormDirectFlag))) {
		strcpy(path, (char*) d2_FormsPath);
		strcat(path, name);
		strcat(path, ".form");
	}
	file = vfs_Tfopen(path, "rb", (void*) vfs_RootDir);
	if (!file) {
		sprintf(message, "Konnte die Form\n %s\nnicht laden...", name);
		return -1;
	}
	vfs_ReadData(header, 1, 4, file);
	version = (signed char) header[3] - '0';
	header[4] = 0;
	if (version == 2) {
		vfs_ReadData(&count, 4, 1, file);
		vfs_ReadData((void*) d2_FormRecordsV2, 0x101c, count, file);
	}
	else {
		version = 0;
		vfs_fseek(file, 0, 0);
		vfs_ReadData(&count, 4, 1, file);
		vfs_ReadData((void*) d2_FormRecordsV1, 0xed4, count, file);
	}
	slot = 1;
	CloseVfsStream(file);
	if (I32(((int) d2_Forms + 0x430))) {
		p = ((int) d2_Forms + 0x430);
		do {
			if (p >= ((int) d3_FlaggedObjects + 0x4)) {
				return -1;
			}
			q = (int*) (p + 0x2ac);
			p += 0x2ac;
			slot++;
		} while (*q);
		if (slot >= 0x30) {
			return -1;
		}
	}
	dialogOff = slot * 0x2ac;
	I32(dialogOff + ((int) d2_Forms + 0x194)) = I32(((int) &d2_MaxAllocatedElementId)) - 1;
	if (count > 0) {
		legacy_form_record = (char*) d2_FormRecordsV1;
		form_v2_parent_slot = (char*) ((char*) d2_FormRecordsV2 + 0xed0);
		dialogWords = slot * 0xab;
		winSlot = (int*) (dialogWords * 4 + ((int) d2_Forms + 0x4));
		i = 0;
		do {
			int ver = version;
			record = form_v2_parent_slot - 0xed0;
			switch (ver) {
			case 2: {
				if (I32(form_v2_parent_slot)) {
					p = I32((dialogWords + I32(form_v2_parent_slot)) * 4 + d2_Forms);
					file = (char*) &d2_Windows[p];
					windowID = d2_CreateChildWindow(
						(S16(record) - S16(file + 4)),
						(S16(form_v2_parent_slot - 0xece) - S16(file + 6)),
						S16(form_v2_parent_slot - 0xecc),
						S16(form_v2_parent_slot - 0xeca),
						I32(form_v2_parent_slot - 0xec8),
						p
					);
					*winSlot = windowID;
				}
				else {
					window_height = S16(form_v2_parent_slot - 0xeca);
					windowID = d2_CreateWindow(
						S16(record),
						S16(form_v2_parent_slot - 0xece),
						S16(form_v2_parent_slot - 0xecc),
						window_height,
						I32(form_v2_parent_slot - 0xec8)
					);
					*winSlot = windowID;
				}
				if (form_v2_parent_slot[0x7c]) {
					d2_SetBackgroundTexture(form_v2_parent_slot + 0x7c, d2_CurrentWindowId);
				}
				current = (char*) &d2_Windows[d2_CurrentWindowId];
				if ((U8(current + 0xc) & 1) && F32(form_v2_parent_slot + 0xbc) == flt_0_0) {
					I32(current + 0x394) = 0x3f266666;
				}
				else {
					I32(current + 0x394) = I32(form_v2_parent_slot + 0xbc);
				}
				break;
			}
			case 0: {
				record = legacy_form_record;
				p = I32(record + 0xe94);
				if (p) {
					int pWin = I32((dialogWords + p) * 4 + d2_Forms);
					file = (char*) &d2_Windows[pWin];
					p = pWin;
				}
				if (I32(record + 0xe94)) {
					*winSlot = d2_CreateChildWindow(
						(S16(record) - S16(file + 4)),
						(S16(record + 2) - S16(file + 6)),
						S16(record + 4),
						S16(record + 6),
						I32(record + 8),
						p
					);
				}
				else {
					*winSlot = d2_CreateWindow(
						S16(record),
						S16(record + 2),
						S16(record + 4),
						S16(record + 6),
						I32(record + 8)
					);
				}
			}
			}
			window = (char*) &d2_Windows[*winSlot];
			if (ver == 2) {
				S16(window + 0x27c) = d2_FindResourceByName(record[0xe90] ? record + 0xe90 : "_FONT");
				if (record[0xed4]) {
					resource = d2_FindResourceByName(record + 0xed4);
					I32(window + 0x388) = resource;
					d2_AddRefcount(resource);
				}
				S16(window + 0x10) = S16(record + 0xf14);
				S16(window + 0x12) = S16(record + 0xf16);
				S16(window + 0x14) = S16(record + 0xf18);
				S16(window + 0x16) = S16(record + 0xf1a);
				if (U8(window + 0xc) & 4) {
					resource = d2_FindResourceByName(record + 0xf90);
					I32(window + 0x278) = resource;
					if (resource == -1) {
						I32(window + 0x278) = I32(((int) &d2_WinBorderResourceId));
					}
				}
			}
			d2_Controls[I32(window + 0x26c)].f40 = dialogOff + (int) d2_Forms;
			windowID = *winSlot;
			I32(dialogOff + ((int) d2_Forms + 0x184))++;
			j = 0;
			if (S16(record + 0xcc) > 0) {
				coords = record + 0xc;
				imageName = record + 0x190;
				q = (int*) (record + 0xd90);
				do {
					if (q[-0x330] < 0x40) {
						resource = d2_FindResourceByName(imageName);
						if (resource != -1) {
							element = d2_AddElementToWindow(S16(coords), S16(coords + 0x60), resource, windowID);
							if (*q == 0x12) {
								d2_Controls[element].dirty = 1;
								d2_Controls[element].f4c = 0;
							}
							if (*q == 8) {
								d2_Controls[element].dirty = 0;
								d2_Controls[element].f4c = 1;
							}
							d2_Controls[element].f40 = dialogOff + (int) d2_Forms;
						}
					}
					if (q[-0x330] != 'C' || strcmp(imageName, str_empty) == 0) {
						if (q[-0x330] == 'A') {
							aux = (unsigned char*) q;
							aux0 = aux[0];
							element = d2_AddWindowInputIcon(
								S16(coords),
								S16(coords + 0x60),
								aux[1],
								aux[2],
								(unsigned char) aux0,
								windowID
							);
							d2_Controls[element].f40 = dialogOff + (int) d2_Forms;
						}
						else if (q[-0x330] == 'E') {
							aux = (unsigned char*) q;
							aux0 = aux[0];
							resource = d2_FindResourceByName(imageName);
							element = d2_AddWindowValueGauge(
								S16(coords),
								S16(coords + 0x60),
								U8(record + 0xf1c + j),
								0,
								100,
								resource,
								aux0,
								windowID
							);
							d2_Controls[element].f40 = dialogOff + (int) d2_Forms;
						}
					}
					else {
						resource = txt_FindEntryIndex(imageName);
						if (resource != -1) {
							element = d2_ShowTxt(S16(coords), S16(coords + 0x60), txt_TextEntries[resource], windowID);
							d2_Controls[element].f08 = txt_FindEntryIndex(imageName);
							d2_Controls[element].f40 = dialogOff + (int) d2_Forms;
						}
					}
					j++;
					q++;
					coords += 2;
					imageName += 0x40;
				} while (j < S16(record + 0xcc));
			}
			if (record[0xe50]) {
				resource = txt_FindEntryIndex(record + 0xe50);
				if (resource != -1) {
					strcpy(*(char**) (window + 0x2c), txt_TextEntries[resource]);
				}
				I32(window + 0x240) = resource;
			}
			else {
				I32(window + 0x240) = -1;
			}
			if (version == 0) {
				S16(window + 0x10) = S16(record + 0xe9c);
				S16(window + 0x12) = S16(record + 0xe9e);
				S16(window + 0x14) = S16(record + 0xea0);
				S16(window + 0x16) = S16(record + 0xea2);
				resource = S16(record + 0xe90);
				if (resource == 0) {
					resource = d2_FindResourceByName("_FONT");
				}
				S16(window + 0x27c) = resource;
				if (I32(record + 0xe98) >= 1) {
					I32(window + 0x388) = I32(record + 0xe98);
				}
			}
			i++;
			winSlot++;
			form_v2_parent_slot += 0x101c;
			legacy_form_record += 0xed4;
		} while (i < count);
	}
	I32(dialogOff + ((int) d2_Forms + 0x190)) = 1;
	I32(dialogOff + ((int) d2_Forms + 0x19c)) = 1;
	I32(dialogOff + ((int) d2_Forms + 0x1a0)) = 1;
	I32(dialogOff + d2_Forms) = slot;
	I32(((int) &d2_CurrentFormIndex)) = slot;
	I32(((int) &d2_LoadFormDirectFlag)) = 0;
	strcpy((char*) (dialogOff + ((int) d2_Forms + 0x22c)), name);
	window = (char*) &d2_Windows[I32(dialogOff + ((int) d2_Forms + 0x4))];
	if (x != 0 && y != 0) {
		d2_PositionControl(x, y, I32(window + 0x26c));
	}
	if ((int) S16(window + 4) + S16(window + 8) > (int) S16(((int) &d2_ViewportWidth))) {
		d2_PositionControl((S16(((int) &d2_ViewportWidth)) - S16(window + 8)), S16(window + 6), I32(window + 0x26c));
	}
	return slot;
}
#else
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x463d60: addresses read from its body (D18) */
#define FORM_ADDR(tl, de) (de)
#define ADDR_1038580 ((int) d2_Forms + 0x440)
#else
#define FORM_ADDR(tl, de) (tl)
#define ADDR_1038580 ((int) &d2_Forms + 0x440)
#endif
extern char d2_Forms[];
extern char d2_WindowElementIdView[];
/* ADDRESS: GOLDTL 0x00470820 */
/* ADDRESS: GOLDDETL 0x00463d60 */
int d2_LoadForm(int posX, int posY, char* formName)
{
	char error_message_buffer[256];
	char formPath[256];
	char form_header[16];
	int form_version;
	int formCount;
	int form_context_scan_address;
	int* next_form_in_use_flag;
	int* form_record_base;
	int* window_id_slot_cursor;
	int* current_form_record;
	int current_window_id;
	int form_slot_index;
	int* form_v2_records_cursor;
	int element_index;
	int* legacy_form_records_cursor;
	int current_window_record;
	int parent_window_record;
	int dialog_slot_stride;
	int form_record_index;
	int parent_window_id;
	unsigned char auxiliary_data_first_byte;
	int form_window_setting_4;
	int input_icon_height;
	int input_icon_width;
	int record_version;
	int form_window_setting_2;
	int border_resource_id;
	int created_control_id;
	int button_text_index;
	int text_button_byte_offset;
	int caption_text_index;
	int loaded_form_slot;
	int form_stream_handle;
	int form_slot_byte_offset;
	int created_window_id;
	int window_byte_offset;
	int form_window_setting_1;
	int font_resource_id;
	int auxiliary_resource_id;
	int form_window_setting_3;
	int text_button_id;
	int control_name_cursor;
	int* caption_source_cursor;
	int* control_position_cursor;
	int* control_descriptor_cursor;
	char* caption_destination;
	char caption_character;

	formPath[0] = str_empty[0];
	memset(formPath + 1, 0, 255);
	strcpy(formPath, formName);
	if (d2_LoadFormDirectFlag == 0) {
		strcpy(formPath, s_67d268);
		strcat(formPath, formName);
		strcat(formPath, ".form");
	}
	form_stream_handle = (int) vfs_Tfopen(formPath, (char*) "rb", (void*) vfs_RootDir);
	if (!form_stream_handle) {
		sprintf(error_message_buffer, s_67d774, formName);
		return -1;
	}
	vfs_ReadData(form_header, 1, 4, (void*) form_stream_handle);
	form_version = (signed char) form_header[3] - 0x30;
	form_header[4] = 0;
	if (form_version == 2) {
		vfs_ReadData((char*) &formCount, 4, 1, (void*) form_stream_handle);
		vfs_ReadData((char*) d2_FormRecordsV2, 0x101c, formCount, (void*) form_stream_handle);
	}
	else {
		form_version = 0;
		vfs_fseek((void*) form_stream_handle, 0, 0);
		vfs_ReadData((char*) &formCount, 4, 1, (void*) form_stream_handle);
		vfs_ReadData((char*) d2_FormRecordsV1, 0xed4, formCount, (void*) form_stream_handle);
	}
	CloseVfsStream((void*) form_stream_handle);
	form_slot_index = 1;
	if (g_1038580) {
		form_context_scan_address = ADDR_1038580;
		do {
			if (form_context_scan_address >= (int) d2_Forms + 0x84c4) {
				return -1;
			}
			next_form_in_use_flag = (int*) (form_context_scan_address + 700);
			form_context_scan_address += 700;
			form_slot_index++;
		} while (*next_form_in_use_flag);
		if (form_slot_index >= 0x30) {
			return -1;
		}
	}
	form_slot_byte_offset = form_slot_index * 700;
	form_record_index = 0;
	*(int*) (form_slot_byte_offset + FORM_ADDR(((int) &d2_Forms + 0x194), ((int) d2_Forms + 0x194))) =
		d2_MaxAllocatedElementId - 1;
	if (formCount > 0) {
		legacy_form_records_cursor = (int*) d2_FormRecordsV1;
		form_v2_records_cursor = (int*) ((char*) d2_FormRecordsV2 + 0xed0);
		window_id_slot_cursor =
			(int*) (form_slot_byte_offset + FORM_ADDR(((int) d2_FormPageWindows), ((int) d2_Forms + 0x4)));
		dialog_slot_stride = form_slot_index * 0xaf;
		do {
			record_version = form_version;
			form_record_base = (int*) ((char*) form_v2_records_cursor - 0xed0);
			if (form_version) {
				current_form_record = form_record_base;
				if (form_version == 2) {
					if (*form_v2_records_cursor) {
						parent_window_id = *(int*) ((*form_v2_records_cursor + dialog_slot_stride) * 4 +
													FORM_ADDR(((int) d2_Forms), (int) d2_Forms));
						parent_window_record = parent_window_id * 0x3cc + ((int) d2_Windows);
						created_window_id = d2_CreateChildWindow(
							((short) *form_record_base - *(short*) (parent_window_record + 4)),
							(*((short*) form_v2_records_cursor - 0x767) - *(short*) (parent_window_record + 8)),
							form_v2_records_cursor[-0x3b3],
							*((short*) form_v2_records_cursor - 0x765),
							form_v2_records_cursor[-0x3b2],
							parent_window_id
						);
						*window_id_slot_cursor = created_window_id;
					}
					else {
						created_window_id = d2_CreateWindow(
							(short) *form_record_base,
							*((short*) form_v2_records_cursor - 0x767),
							(short) form_v2_records_cursor[-0x3b3],
							*((short*) form_v2_records_cursor - 0x765),
							form_v2_records_cursor[-0x3b2]
						);
						*window_id_slot_cursor = created_window_id;
					}
					if ((char) form_v2_records_cursor[0x1f]) {
						d2_SetBackgroundTexture((char*) &form_v2_records_cursor[0x1f], d2_CurrentWindowId);
					}
					window_byte_offset = d2_CurrentWindowId * 0x3cc;
					if ((*(unsigned char*) (window_byte_offset + ((int) d2_Windows + 0x14)) & 1) &&
						*(float*) ((char*) form_v2_records_cursor + 0xbc) == flt_0_0) {
						*(unsigned int*) (window_byte_offset + ((int) d2_Windows + 0x3a4)) = 0x3f266666;
					}
					else {
						*(int*) (window_byte_offset + ((int) d2_Windows + 0x3a4)) =
							*(int*) ((char*) form_v2_records_cursor + 0xbc);
					}
				}
			}
			else {
				current_form_record = legacy_form_records_cursor;
				form_record_base = legacy_form_records_cursor;
				if (legacy_form_records_cursor[0x3a5]) {
					parent_window_id = *(int*) ((legacy_form_records_cursor[0x3a5] + dialog_slot_stride) * 4 +
												FORM_ADDR(((int) d2_Forms), (int) d2_Forms));
					parent_window_record = parent_window_id * 0x3cc + ((int) d2_Windows);
					*window_id_slot_cursor = d2_CreateChildWindow(
						((short) *legacy_form_records_cursor - *(short*) (parent_window_record + 4)),
						(*((short*) legacy_form_records_cursor + 1) - *(short*) (parent_window_record + 8)),
						*((short*) legacy_form_records_cursor + 2),
						*((short*) legacy_form_records_cursor + 3),
						legacy_form_records_cursor[2],
						parent_window_id
					);
				}
				else {
					*window_id_slot_cursor = d2_CreateWindow(
						*((short*) legacy_form_records_cursor),
						*((short*) legacy_form_records_cursor + 1),
						*((short*) legacy_form_records_cursor + 2),
						*((short*) legacy_form_records_cursor + 3),
						legacy_form_records_cursor[2]
					);
				}
			}
			current_window_record = *window_id_slot_cursor * 0x3cc + ((int) d2_Windows);
			if (record_version == 2) {
				if (*((char*) form_record_base + 0xe90)) {
					font_resource_id = d2_FindResourceByName((char*) form_record_base + 0xe90);
				}
				else {
					font_resource_id = d2_FindResourceByName("_FONT");
				}
				*(unsigned int*) (current_window_record + 0x28c) = font_resource_id;
				if (*((char*) form_record_base + 0xed4)) {
					auxiliary_resource_id = d2_FindResourceByName((char*) form_record_base + 0xed4);
					*(unsigned int*) (current_window_record + 0x398) = auxiliary_resource_id;
					d2_AddRefcount(auxiliary_resource_id);
				}
				form_window_setting_1 = *(short*) ((char*) form_record_base + 0xf14);
				form_window_setting_3 = *(short*) ((char*) form_record_base + 0xf18);
				form_window_setting_4 = *(short*) ((char*) form_record_base + 0xf1a);
				form_window_setting_2 = *(short*) ((char*) form_record_base + 0xf16);
				*(int*) (current_window_record + 0x18) = form_window_setting_1;
				*(int*) (current_window_record + 0x20) = form_window_setting_3;
				*(int*) (current_window_record + 0x1c) = form_window_setting_2;
				*(int*) (current_window_record + 0x24) = form_window_setting_4;
				if (*(unsigned char*) (current_window_record + 0x14) & 4) {
					border_resource_id = d2_FindResourceByName((char*) form_record_base + 0xf90);
					*(int*) (current_window_record + 0x288) = border_resource_id;
					if (border_resource_id == -1) {
						*(unsigned int*) (current_window_record + 0x288) = d2_WinBorderResourceId;
					}
				}
			}
			element_index = 0;
			*(&(
				   (D2_CONTROL_TL*) d2_Controls
			)[*(int*) (*window_id_slot_cursor * 0x3cc +
					   FORM_ADDR(((int) d2_Windows + 0x27c), (int) d2_WindowElementIdView))]
				   .value_050) = form_slot_byte_offset + FORM_ADDR(((int) d2_Forms), (int) d2_Forms);
			current_window_id = *window_id_slot_cursor;
			*(int*) (form_slot_byte_offset + FORM_ADDR(((int) &d2_Forms + 0x184), ((int) d2_Forms + 0x184))) =
				*(int*) (form_slot_byte_offset + FORM_ADDR(((int) &d2_Forms + 0x184), ((int) d2_Forms + 0x184))) + 1;
			if (*(short*) ((char*) current_form_record + 0xcc) > 0) {
				control_position_cursor = (int*) ((char*) current_form_record + 0xc);
				control_name_cursor = (int) ((char*) current_form_record + 0x190);
				control_descriptor_cursor = (int*) ((char*) current_form_record + 0xd90);
				do {
					if (control_descriptor_cursor[-0x330] < 0x40) {
						created_control_id = d2_AddElementToWindow(
							(short) *control_position_cursor,
							(short) control_position_cursor[0x18],
							d2_FindResourceByName((char*) control_name_cursor),
							current_window_id
						);
						if (*control_descriptor_cursor == 0x12) {
							*(unsigned int*) (&((D2_CONTROL_TL*) d2_Controls)[created_control_id].value_058) = 1;
							*(unsigned int*) (&((D2_CONTROL_TL*) d2_Controls)[created_control_id].value_05c) = 0;
						}
						if (*control_descriptor_cursor == 8) {
							*(unsigned int*) (&((D2_CONTROL_TL*) d2_Controls)[created_control_id].value_058) = 0;
							*(unsigned int*) (&((D2_CONTROL_TL*) d2_Controls)[created_control_id].value_05c) = 1;
						}
						*(&((D2_CONTROL_TL*) d2_Controls)[created_control_id].value_050) =
							form_slot_byte_offset + FORM_ADDR(((int) d2_Forms), (int) d2_Forms);
					}
					if (control_descriptor_cursor[-0x330] == 0x43) {
						if (strcmp((char*) control_name_cursor, str_empty) != 0) {
							button_text_index = txt_FindEntryIndex((char*) control_name_cursor);
							if (button_text_index != -1) {
								/* Gold d2_gui.h declares short coordinates; this call passes ints. */
								text_button_id = ((int (*)(int, int, int, int)) d2_ShowTxt)(
									(short) *control_position_cursor,
									(short) control_position_cursor[0x18],
									*(int*) (button_text_index * 4 + ((int) txt_TextEntries)),
									current_window_id
								);
								text_button_byte_offset = text_button_id * 0x2f4;
								*(unsigned int*) (&((D2_CONTROL_TL*) (d2_Controls + text_button_byte_offset))
													   ->value_008) = txt_FindEntryIndex((char*) control_name_cursor);
								*(&((D2_CONTROL_TL*) (d2_Controls + text_button_byte_offset))->value_050) =
									form_slot_byte_offset + FORM_ADDR(((int) d2_Forms), (int) d2_Forms);
							}
						}
					}
					else if (control_descriptor_cursor[-0x330] == 0x41) {
						auxiliary_data_first_byte = (unsigned char) *control_descriptor_cursor;
						input_icon_width = *(unsigned char*) ((char*) control_descriptor_cursor + 1);
						input_icon_height = *(unsigned char*) ((char*) control_descriptor_cursor + 2);
						created_control_id = d2_AddWindowInputIcon(
							(short) *control_position_cursor,
							(short) control_position_cursor[0x18],
							input_icon_width,
							input_icon_height,
							auxiliary_data_first_byte,
							current_window_id
						);
						*(&((D2_CONTROL_TL*) d2_Controls)[created_control_id].value_050) =
							form_slot_byte_offset + FORM_ADDR(((int) d2_Forms), (int) d2_Forms);
					}
					else if (control_descriptor_cursor[-0x330] == 0x45) {
						auxiliary_data_first_byte = (unsigned char) *control_descriptor_cursor;
						created_control_id = d2_AddWindowValueGauge(
							(short) *control_position_cursor,
							(short) control_position_cursor[0x18],
							*(unsigned char*) ((char*) current_form_record + element_index + 0xf1c),
							0,
							100,
							d2_FindResourceByName((char*) control_name_cursor),
							auxiliary_data_first_byte,
							current_window_id
						);
						*(&((D2_CONTROL_TL*) d2_Controls)[created_control_id].value_050) =
							form_slot_byte_offset + FORM_ADDR(((int) d2_Forms), (int) d2_Forms);
					}
					control_descriptor_cursor++;
					element_index++;
					control_position_cursor = (int*) ((char*) control_position_cursor + 2);
					control_name_cursor = (int) ((char*) control_name_cursor + 0x40);
				} while (element_index < (short) current_form_record[0x33]);
			}
			if (*((char*) current_form_record + 0xe50)) {
				caption_text_index = txt_FindEntryIndex((char*) current_form_record + 0xe50);
				if (caption_text_index != -1) {
					caption_source_cursor = (int*) *(char**) (caption_text_index * 4 + ((int) txt_TextEntries));
					caption_destination = *(char**) (current_window_record + 0x3c);
					do {
						caption_character = *(char*) caption_source_cursor;
						caption_source_cursor = (int*) ((char*) caption_source_cursor + 1);
						*caption_destination = caption_character;
						caption_destination++;
					} while (caption_character);
				}
				*(int*) (current_window_record + 0x250) = caption_text_index;
			}
			else {
				*(unsigned int*) (current_window_record + 0x250) = 0xffffffff;
			}
			if (!form_version) {
				*(int*) (current_window_record + 0x18) = *(short*) ((char*) current_form_record + 0xe9c);
				*(int*) (current_window_record + 0x1c) = *(short*) ((char*) current_form_record + 0xe9e);
				*(int*) (current_window_record + 0x20) = *(short*) ((char*) current_form_record + 0xea0);
				*(int*) (current_window_record + 0x24) = *(short*) ((char*) current_form_record + 0xea2);
				if (*(short*) ((char*) current_form_record + 0xe90)) {
					font_resource_id = *(short*) ((char*) current_form_record + 0xe90);
				}
				else {
					font_resource_id = d2_FindResourceByName("_FONT");
				}
				*(int*) (current_window_record + 0x28c) = font_resource_id;
				if (current_form_record[0x3a6] > 0) {
					*(int*) (current_window_record + 0x398) = current_form_record[0x3a6];
				}
			}
			form_record_index++;
			window_id_slot_cursor++;
			form_v2_records_cursor += 0x407;
			legacy_form_records_cursor += 0x3b5;
		} while (form_record_index < formCount);
	}
	loaded_form_slot = form_slot_index;
	*(unsigned int*) (form_slot_byte_offset + FORM_ADDR(((int) &d2_Forms + 0x190), ((int) d2_Forms + 0x190))) = 1;
	*(unsigned int*) (form_slot_byte_offset + FORM_ADDR(((int) &d2_Forms + 0x19c), ((int) d2_Forms + 0x19c))) = 1;
	*(unsigned int*) (form_slot_byte_offset + FORM_ADDR(((int) &d2_Forms + 0x1a0), ((int) d2_Forms + 0x1a0))) = 1;
	*(int*) (form_slot_byte_offset + FORM_ADDR(((int) d2_Forms), (int) d2_Forms)) = form_slot_index;
	d2_CurrentFormIndex = form_slot_index;
	d2_LoadFormDirectFlag = 0;
	strcpy(
		(char*) ((form_slot_index * 700) + FORM_ADDR(((int) &d2_Forms + 0x234), ((int) d2_Forms + 0x234))),
		formName
	);
	current_window_record =
		*(int*) (form_slot_byte_offset + FORM_ADDR(((int) d2_FormPageWindows), ((int) d2_Forms + 0x4))) * 0x3cc +
		((int) d2_Windows);
	if (posX || posY) {
		d2_PositionControl(posX, posY, *(int*) (current_window_record + 0x27c));
	}
	if (*(int*) (current_window_record + 4) + *(int*) (current_window_record + 0xc) > d2_ViewportWidth) {
		d2_PositionControl(
			d2_ViewportWidth - *(int*) (current_window_record + 0xc),
			*(int*) (current_window_record + 8),
			*(int*) (current_window_record + 0x27c)
		);
	}
	return loaded_form_slot;
}
#endif
