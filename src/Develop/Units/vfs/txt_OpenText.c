#include <stdio.h>
#include <string.h>
#include <windows.h>

typedef struct {
	char name[0x60];
	int first;
	int count;
	char* text;
	char pad6c[8];
} TextBank_42bf20;

extern char txt_ResourceOutputDir[];
extern char txt_TextSourceDir[];
extern char txt_HeaderFileName[];
extern char txt_TextRecords[][0x50];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/txt_text_entries.h"
extern char str_empty[];
extern int txt_LabelCount;
#include "Develop/Units/vfs/vfs.h"
#include "txt_text_buffer.h"

char* m_alloc(int size, char* tag);
void m_FreeTracked(void* p);
void ReportClientMessage(char* msg);
char* fgets(char* buf, int n, FILE* f);
int fputs(char* s, FILE* f);
char* strncat(char* dst, char* src, int n);

/* Reads the stdio EOF flag at FILE+0xc. */
#define STREAM_FLAG(f) (*(int*) ((char*) (f) + 0xc))

#define BANK(i) ((TextBank_42bf20*) txt_TextBanks)[i]

/* ADDRESS: GOLDTL 0x0042bf20 */
/* ADDRESS: GOLDDETL 0x00425eb0 */
int txt_OpenText(char* definitionPath, char* writeHeader)
{
	int zeilen_pos;
	int spalten_pos;
	int label_count;
	int zeilen_nr;
	int block_comment_depth;
	char* cursor;
	char* cursor_b;
	char* cursor_c;
	char* datei_name;
	FILE* fp;
	int datei_index;
	int ende_pos;
	int k;
	int len;
	int offset;
	int datei_zahl;
	int start_eintrag;
	int define_zahl;
	int entry_needs_semicolon;
	int indentation_limits[10];
	char line[0xc8];
	char msg[0x100];
	char path[0x104];
	char label_pfad[0x80];
	char label_paths_by_depth[10][0xc4];
	char decimal_index_text[0x14];
	char header_define_lines[0x60][0x100];
	char included_source_paths[0x80][0x100];

	indentation_limits[0] = 0;
	indentation_limits[1] = 0x14;
	indentation_limits[2] = 0x28;
	indentation_limits[3] = 0x3c;
	indentation_limits[4] = 0x50;
	indentation_limits[5] = 0x64;
	indentation_limits[6] = 0x78;
	indentation_limits[7] = 0x8c;
	indentation_limits[8] = 0xa0;
	indentation_limits[9] = 0xb4;
	label_count = 0;
	start_eintrag = 0;
	block_comment_depth = 0;
	define_zahl = 0;
	entry_needs_semicolon = 0;
	datei_zahl = 0;
	txt_EntryCount = 0;
	zeilen_pos = 0x80;
	cursor = (char*) &BANK(0).text;
	do {
		*(int*) cursor = 0;
		cursor += 0x74;
	} while ((int) cursor < (int) ((char*) &BANK(0).text + 0x3a00));

	cursor = m_alloc(0x4800000, "txt_txt_t:TextArray");
	txt_TextBuffer = cursor;
	if (cursor == 0) {
		MessageBoxA((HWND) 0, "Konnte speicher nicht reservieren!", "txt_OpenText", 0x30);
		return 0;
	}
	memset(txt_FullLabelNames, 0, 0x168000);
	memset(cursor, 0, 0x4800000);
	memset(txt_TextRecords, 0, 0x168000);
	memset(txt_LabelNames, 0, 0x168000);
	memset(txt_TextEntries, 0, 0x12000);
	memset(txt_TextBanks, 0, 0x3a00);
	for (cursor = (char*) txt_EntryVariantKinds; cursor < (char*) (txt_EntryVariantKinds + 0x4800); cursor += 4) {
		*(int*) cursor = 0xff;
	}

	txt_EntryCount = 0;
	txt_TextBufferSize = 0;
	zeilen_pos = 0x4800;
	cursor = strrchr(definitionPath, '\\');
	if (cursor != 0) {
		memset(txt_ResourceOutputDir, 0, 0x100);
		memset(path, 0, 0x104);
		memcpy(path, definitionPath, cursor - definitionPath + 1);
		strcpy(txt_TextSourceDir, path);
		strcat(txt_TextSourceDir, "text\\");
		strcpy(txt_ResourceOutputDir, definitionPath);
		cursor = strrchr(txt_ResourceOutputDir, '\\');
		if (cursor != 0) {
			*cursor = 0;
		}
		cursor = strrchr(txt_ResourceOutputDir, '\\');
		if (cursor != 0) {
			*cursor = 0;
		}
		sprintf(path, "german\\resources\\textbin_%s\\", main_IniLanguage);
		strcpy(txt_ResourceOutputDir, path);
	}
	else {
		strcpy(txt_TextSourceDir, "text\\");
		strcpy(txt_ResourceOutputDir, "\\project\\DieGilde\\gfx\\textbin\\");
	}

	fp = (FILE*) fopen(definitionPath, "rt");
	if (fp == 0) {
		MessageBoxA((HWND) 0, "Could not open Textfiledefinition!", "Error", 0x30);
		goto pass1_fail;
	}

	/* Pass 1: collect output path, header path and the include list. */
	do {
		memset(line, 0, 0xc8);
		fgets(line, 0xc8, fp);
		if (strstr(line, "//") != 0) {
			goto pass1_done;
		}
		cursor = strstr(line, "#outputpath");
		if (cursor != 0) {
			cursor = strchr(cursor, '"');
			if (cursor == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			cursor++;
			cursor_b = strchr(cursor, '"');
			if (cursor_b == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			*cursor_b = 0;
			strcpy(txt_ResourceOutputDir, cursor);
		}
		cursor = strstr(line, "#headerfile");
		if (cursor != 0) {
			cursor = strchr(cursor, '"');
			if (cursor == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			cursor++;
			cursor_b = strchr(cursor, '"');
			if (cursor_b == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			*cursor_b = 0;
			strcpy(txt_HeaderFileName, cursor);
		}
		cursor = strstr(line, "#include");
		if (cursor != 0) {
			cursor = strchr(cursor, '"');
			if (cursor == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			cursor++;
			cursor_b = strchr(cursor, '"');
			if (cursor_b == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			*cursor_b = 0;
			strcpy(included_source_paths[datei_zahl++], cursor);
			if (datei_zahl > 0x80) {
				goto pass1_fail;
			}
		}
	pass1_done:;
	} while ((STREAM_FLAG(fp) & 0x10) == 0);
	fclose(fp);
	goto pass2_start;
pass1_fail:
	m_FreeTracked(txt_TextBuffer);
	txt_TextBuffer = 0;
	return 0;
pass2_start:;

	/* Pass 2: compile every listed text file into its binary resource. */
	for (datei_index = 0; datei_index < datei_zahl; datei_index++) {
		strcpy(line, txt_TextSourceDir);
		datei_name = included_source_paths[datei_index];
		strcat(line, datei_name);
		fp = (FILE*) fopen(line, "rt");
		if (fp == 0) {
			sprintf(msg, "Could not open TextFile: '%s' !", line);
			MessageBoxA((HWND) 0, msg, "Error", 0x30);
			m_FreeTracked(txt_TextBuffer);
			txt_TextBuffer = 0;
			return 0;
		}
		zeilen_nr = 0;
		do {
			memset(line, 0, 0xc8);
			fgets(line, 0xc8, fp);
			if (strcmp(line, str_empty) == 0) {
				break;
			}
			zeilen_nr++;
			zeilen_pos = 0;
			if (strstr(line, "#define") != 0) {
				line[strlen(line) - 1] = 0;
				sprintf(header_define_lines[define_zahl++], "%s\n", line);
				if (define_zahl > 0x60) {
					MessageBoxA((HWND) 0, "To many defines!", "Error", 0x30);
				}
				zeilen_pos = strlen(line);
			}
			if (block_comment_depth != 0) {
				if (strchr(line, '"') == 0 && strstr(line, "*/") != 0) {
					block_comment_depth = 0;
				}
				zeilen_pos = strlen(line);
			}
			while (line[zeilen_pos++] == ' ') {
			}
			zeilen_pos--;
			for (spalten_pos = zeilen_pos; (unsigned int) zeilen_pos < strlen(line); zeilen_pos++, spalten_pos++) {
				cursor = line + zeilen_pos;
				switch (line[zeilen_pos]) {
				case '\t':
					spalten_pos += 4;
					continue;
				case '(':
					if (txt_ParseTextVariants(cursor, label_count) == 0) {
						sprintf(msg, "Syntax error in file %s in line %i", datei_name, zeilen_nr);
						MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
					}
					zeilen_pos = strlen(line);
					break;
				case '{':
					txt_ParseRandomText(cursor);
					zeilen_pos = spalten_pos + 4;
					continue;
				case '/':
					if (line[zeilen_pos + 1] == '*') {
						block_comment_depth++;
						if (strstr(line + zeilen_pos + 1, "*/") != 0) {
							block_comment_depth--;
						}
					}
					zeilen_pos = strlen(line);
					break;
				case '*':
					if (line[zeilen_pos + 1] == '/') {
						block_comment_depth--;
					}
					if (block_comment_depth < 0) {
						sprintf(
							msg,
							"txt_TextOpen(): nested comments found. in file %s in line %i",
							datei_name,
							zeilen_nr
						);
					}
					break;
				case '_':
					if (entry_needs_semicolon != 0) {
						sprintf(
							msg,
							"Syntax error in file %s in line %i: missing ';'",
							included_source_paths[datei_index],
							zeilen_nr
						);
						MessageBoxA((HWND) 0, msg, "txt_OpenText", 0x30);
						m_FreeTracked(txt_TextBuffer);
						txt_TextBuffer = 0;
						fclose(fp);
						return 0;
					}
					txt_LabelEntryIndices[label_count] = txt_EntryCount;
					ende_pos = zeilen_pos;
					while ((unsigned int) ende_pos < strlen(line) && line[ende_pos] != 0xa && line[ende_pos] != 0x20 &&
						   line[ende_pos] != 9) {
						ende_pos++;
					}
					memset(txt_LabelNames[label_count], 0, 0x50);
					strncpy(txt_LabelNames[label_count], line + zeilen_pos, ende_pos - zeilen_pos);
					for (k = 0; k < 8; k++) {
						if (spalten_pos <= indentation_limits[k]) {
							txt_LabelDepths[label_count] = k;
							memset(label_paths_by_depth[k], 0, 0x80);
							indentation_limits[k] = spalten_pos;
							indentation_limits[k + 1] = spalten_pos + 0xa;
							memset(txt_FullLabelNames[label_count], 0, 0x50);
							if (k == 0) {
								strncpy(label_paths_by_depth[0], line + zeilen_pos, ende_pos - zeilen_pos);
								strcpy(label_pfad, label_paths_by_depth[0]);
								for (k = 1; k < 8; k++) {
									indentation_limits[k] = spalten_pos + k * 0xa;
								}
								k = 0;
							}
							else {
								strcpy(label_paths_by_depth[k], label_paths_by_depth[k - 1]);
								strncat(label_paths_by_depth[k], line + zeilen_pos, ende_pos - zeilen_pos);
								strcpy(label_pfad, label_paths_by_depth[k - 1]);
								strcat(label_pfad, label_paths_by_depth[k]);
							}
							strcpy(txt_FullLabelNames[label_count], label_paths_by_depth[k]);
							label_count++;
							if (label_count > 0x4800) {
								sprintf(msg, "Zuviele Label! Zeile:%i", zeilen_nr);
								MessageBoxA((HWND) 0, msg, "txt_OpenText", 0x30);
								m_FreeTracked(txt_TextBuffer);
								txt_TextBuffer = 0;
								fclose(fp);
								return 0;
							}
							spalten_pos = spalten_pos + (ende_pos - zeilen_pos) - 2;
							break;
						}
					}
					zeilen_pos = ende_pos - 2;
					spalten_pos = spalten_pos + (ende_pos - zeilen_pos) - 2;
					break;
				case '"':
					zeilen_pos++;
					spalten_pos++;
					cursor = strchr(line + zeilen_pos, '"');
					k = (cursor - (line + zeilen_pos));
					if (k < 0) {
						sprintf(msg, "Syntax error in file %s in line %i", datei_name, zeilen_nr);
						MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
						break;
					}
					memset(msg, 0, sizeof(msg));
					if (k > 0xff) {
						sprintf(msg, "Line too long in file %s in line %i", datei_name, zeilen_nr);
						MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
						break;
					}
					strncpy(msg, line + zeilen_pos, k);
					cursor = strstr(msg, "/*");
					if (cursor != 0) {
						zeilen_pos += k + 1;
						spalten_pos += k + 1;
						while (cursor != 0) {
							cursor_c = strstr(msg, "*/");
							if (cursor_c < cursor) {
								sprintf(msg, "Syntax error in file %s in line %i: Missing '/*'", datei_name, zeilen_nr);
								MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
								break;
							}
							if (cursor_c == 0) {
								sprintf(msg, "Syntax error in file %s in line %i: Missing '*/'", datei_name, zeilen_nr);
								MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
								break;
							}
							memmove(cursor, cursor_c + 2, strlen(cursor_c + 2) + 1);
							cursor = strstr(msg, "/*");
						}
						k = strlen(msg);
						if (strlen(&txt_TextBuffer[txt_EntryCount * 0x1000]) + k > 0xfff) {
							sprintf(
								msg,
								"String too long in file %s in line %i",
								included_source_paths[datei_index],
								zeilen_nr
							);
							m_FreeTracked(txt_TextBuffer);
							txt_TextBuffer = 0;
							return 0;
						}
						strncat(&txt_TextBuffer[txt_EntryCount * 0x1000], msg, k);
					}
					else {
						if (strlen(&txt_TextBuffer[txt_EntryCount * 0x1000]) + k > 0xfff) {
							sprintf(
								msg,
								"String too long in file %s in line %i",
								included_source_paths[datei_index],
								zeilen_nr
							);
							m_FreeTracked(txt_TextBuffer);
							txt_TextBuffer = 0;
							return 0;
						}
						strncat(&txt_TextBuffer[txt_EntryCount * 0x1000], line + zeilen_pos, k);
						zeilen_pos += k + 1;
						spalten_pos += k + 1;
					}
					txt_TextBufferSize += k;
					entry_needs_semicolon = 1;
					if (line[zeilen_pos] == ',') {
						do {
							zeilen_pos += 2;
							cursor = strchr(line + zeilen_pos, '"');
							k = (cursor - (line + zeilen_pos));
							if (k < 0) {
								sprintf(msg, "Syntax error in file %s in line %i", datei_name, zeilen_nr);
								MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
								zeilen_pos = strlen(line);
								break;
							}
							msg[0] = '|';
							strcpy(msg + 1, line + zeilen_pos);
							if (strlen(&txt_TextBuffer[txt_EntryCount * 0x4800000]) + strlen(msg) > 0xfff) {
								sprintf(
									msg,
									"String too long in file %s in line %i",
									included_source_paths[datei_index],
									zeilen_nr
								);
								m_FreeTracked(txt_TextBuffer);
								txt_TextBuffer = 0;
								return 0;
							}
							strncat(&txt_TextBuffer[txt_EntryCount * 0x1000], msg, strlen(msg));
							txt_TextBufferSize += (int) strlen(msg);
							zeilen_pos += k + 1;
							spalten_pos += k + 1;
						} while (line[zeilen_pos] == ',');
					}
					zeilen_pos--;
					spalten_pos--;
					break;
				case ';':
					strcpy(txt_TextRecords[txt_EntryCount], txt_FullLabelNames[label_count - 1]);
					strcat(txt_TextRecords[txt_EntryCount], "+");
					itoa(txt_EntryCount - txt_LabelEntryIndices[label_count - 1], decimal_index_text, 10);
					strcat(txt_TextRecords[txt_EntryCount], decimal_index_text);
					txt_TextBufferSize = txt_TextBufferSize + 1;
					txt_EntryCount = txt_EntryCount + 1;
					if (txt_EntryCount > 0x4800) {
						MessageBoxA((HWND) 0, "Zuviele Textenums!", "txt_OpenText", 0x30);
						m_FreeTracked(txt_TextBuffer);
						txt_TextBuffer = 0;
						fclose(fp);
						return 0;
					}
					entry_needs_semicolon = 0;
					spalten_pos++;
					continue;
				default:
					break;
				}
			}
		} while ((STREAM_FLAG(fp) & 0x10) == 0);
		fclose(fp);
		cursor = m_alloc(txt_TextBufferSize, "txt_txt:txt_textbuffer");
		BANK(datei_index).text = cursor;
		if (cursor == 0) {
			MessageBoxA((HWND) 0, "Memory could not be allocated!", "txt_openText", 0x30);
			if (txt_TextBuffer != 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
			}
			return 0;
		}
		memset(cursor, 0, txt_TextBufferSize);
		offset = 0;
		for (zeilen_pos = start_eintrag; zeilen_pos < txt_EntryCount; zeilen_pos++) {
			len = (int) strlen(&txt_TextBuffer[zeilen_pos * 0x1000]);
			memcpy(BANK(datei_index).text + offset, &txt_TextBuffer[zeilen_pos * 0x1000], len + 1);
			txt_TextEntries[zeilen_pos] = BANK(datei_index).text + offset;
			offset += len + 1;
			if (offset > txt_TextBufferSize) {
				ReportClientMessage("txt_OpenText():Zugriffsverletzung!");
			}
			len = (int) strlen(&txt_TextBuffer[zeilen_pos * 0x1000]);
			for (k = 0; k < len; k++) {
				if (txt_TextEntries[zeilen_pos][k] == '|') {
					txt_TextEntries[zeilen_pos][k] = 0;
				}
			}
		}
		strcpy(line, txt_ResourceOutputDir);
		strcat(line, datei_name);
		cursor_b = strrchr(line, '.');
		if (cursor_b != 0) {
			*cursor_b = 0;
		}
		strcpy(BANK(datei_index).name, datei_name);
		cursor_b = (char*) strrchr(BANK(datei_index).name, '.');
		if (cursor_b != 0) {
			*cursor_b = 0;
		}
		BANK(datei_index).first = start_eintrag;
		BANK(datei_index).count = txt_EntryCount - 1;
		strcat(line, ".res");
		fp = (FILE*) fopen(line, "wb");
		if (fp == 0) {
			MessageBoxA((HWND) 0, "Could not write ResourceFile!", "txt_OpenText", 0x30);
			m_FreeTracked(txt_TextBuffer);
			txt_TextBuffer = 0;
			return 0;
		}
		fseek(fp, 0, 0);
		zeilen_pos = txt_EntryCount - start_eintrag;
		fwrite(&zeilen_pos, 4, 1, fp);
		fwrite(&BANK(datei_index).first, 4, 1, fp);
		fwrite(&BANK(datei_index).count, 4, 1, fp);
		for (zeilen_pos = start_eintrag; zeilen_pos < txt_EntryCount; zeilen_pos++) {
			k = (txt_TextEntries[zeilen_pos] - BANK(datei_index).text);
			fwrite(&k, 4, 1, fp);
		}
		for (zeilen_pos = start_eintrag; zeilen_pos < txt_EntryCount; zeilen_pos++) {
			fwrite(txt_TextRecords[zeilen_pos], 0x50, 1, fp);
		}
		for (zeilen_pos = start_eintrag; zeilen_pos < txt_EntryCount; zeilen_pos++) {
			fwrite(&txt_EntryVariantKinds[zeilen_pos], 1, 1, fp);
		}
		fwrite(&txt_TextBufferSize, 4, 1, fp);
		fwrite(BANK(datei_index).text, txt_TextBufferSize, 1, fp);
		fclose(fp);
		txt_TextBufferSize = 0;
		sprintf(msg, "txt_OpenText(): %s compiled!", datei_name);
		start_eintrag = txt_EntryCount;
	}

	/* Pass 3: write the C header for the compiled resources. */
	if (writeHeader == 0) {
		goto success;
	}
	strcpy(line, txt_TextSourceDir);
	strcat(line, txt_HeaderFileName);
	fp = (FILE*) fopen(line, "wt");
	if (fp == 0) {
		MessageBoxA((HWND) 0, "Could not write HeaderFile!", "txt_OpenText", 0x30);
		m_FreeTracked(txt_TextBuffer);
		txt_TextBuffer = 0;
		return 0;
	}
	fseek(fp, 0, 0);
	if (label_count > 0) {
		for (zeilen_pos = 0; zeilen_pos < label_count; zeilen_pos++) {
			memset(line, 0, 0xc8);
			strcpy(line, "#define ");
			strcat(line, txt_FullLabelNames[zeilen_pos]);
			strcat(line, "  ");
			itoa(txt_LabelEntryIndices[zeilen_pos], decimal_index_text, 10);
			strcat(line, decimal_index_text);
			strcat(line, "\n");
			fputs(line, fp);
		}
	}
	for (zeilen_pos = 0; zeilen_pos < define_zahl; zeilen_pos++) {
		fputs(header_define_lines[zeilen_pos], fp);
	}
	fclose(fp);

success:
	if (txt_TextBuffer != 0) {
		m_FreeTracked(txt_TextBuffer);
		txt_TextBuffer = 0;
	}
	txt_LabelCount = label_count;
	hst_CommandlineErrorFlag = 1;
	return 1;
}
