/* clang-format off */
#include <string.h>
#include "Units/units_storage.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdio.h>
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/Units/Error/error_message.h"
#include <windows.h>
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/txt_text_buffer.h"
/* clang-format on */

char main_IniLanguage[64] = "german";

/* ADDRESS: GOLD 0x0143a1c0 */
char txt_OutputRootDir[256];
char txt_InputPath[256];
TEXT_RECORDTABLES text_RecordTables;
TEXT_FULLTABLES text_FullTables;
/* ADDRESS: GOLDTL 0x014a5320 */
/* ADDRESS: GOLDDETL 0x0144a280 */
TEXT_ENTRY_TABLE txt_TextTable;
int hst_CommandlineErrorFlag;

/* --- io_SelectDelimitedString.c --- */
/* ADDRESS: GOLDTL 0x0042b2f0 */
/* ADDRESS: GOLDDETL 0x004256a0 */
/* ADDRESS: GOLD 0x0042c3b0 */
/* ADDRESS: GOLDDE 0x0042c3b0 */
char* io_SelectDelimitedString(char* base, int count, char mode)
{
	char* p;
	int n;
	int i;
	char* sel;
	int limit;

	p = base;
	n = 0;
	if (mode == 8) {
		count += 4;
		sel = base;
	}
	limit = count - 1;
	while (n < limit) {
		i = 0;
		while (p[i++] != 0) {
		}
		p = p + i - 1;
		if (p == 0) {
			return base;
		}
		p++;
		n++;
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		if (n == 4) {
			sel = p;
		}
		else if (n == 6 && *p != 0) {
			sel = p;
		}
	}
	if (*p == 0) {
		if (mode == 4) {
			p = base;
		}
		else if (mode == 8) {
			p = sel;
		}
	}
	return p;
}

/* --- txt_text_index.c --- */

#if !defined(REBREW_GOLD)

int txt_FindLabelIndex(const char* name);

/* ADDRESS: GOLDTL 0x0042b370 */
int txt_FindLabelIndex(const char* name)
{
	int i;

	for (i = 0; text_RecordTables.txt_LabelNames[i] != 0 && i < 0x47ff; i++) {
		if (strcmpi(text_RecordTables.txt_LabelNames[i], name) == 0) {
			return txt_TextTable.txt_LabelEntryIndices[i];
		}
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x0042b3c0 */
void txt_GenerateTextIndexHeader(void)
{
	char* p;
	char* q;
	int len;
	int value;
	FILE* out;
	FILE* in;
	int i;
	char c;
	char name[128];
	char line[128];
	char path[256];
	char tmp[128];

	i = 0;
	do {
		c = txt_InputPath[i];
		path[i] = c;
		i++;
	} while (c != 0);
	strcat(path, "f3_textindex.h");
	out = fopen(path, "wt");
	i = 0;
	do {
		c = txt_InputPath[i];
		path[i] = c;
		i++;
	} while (c != 0);
	strcat(path, "a_obj.h");
	in = fopen(path, "rt");
	if (in == 0) {
		return;
	}
	while (!feof(in)) {
		memset(line, 0, sizeof(line));
		memset(name, 0, sizeof(name));
		fgets(line, 127, in);
		line[strlen(line) - 1] = 0;
		p = strstr(line, "ob_");
		if (p != 0) {
			q = strchr(line, ',');
			if (q == 0) {
				q = line + strlen(line);
			}
			len = q - p;
			memcpy(name, p + 2, len - 2);
			name[len] = 0;
			if (strcmp(name, "_NULL") == 0) {
				strcpy(name, "_OB_NULL");
			}
			value = txt_FindLabelIndex(name);
			if (value == -1) {
				printf("Textlabel nicht gefunden: %s\n", name);
			}
			sprintf(tmp, "#define %s %i\n", name, value);
			fputs(tmp, out);
		}
	}
	fclose(in);
	i = 0;
	do {
		c = txt_InputPath[i];
		path[i] = c;
		i++;
	} while (c != 0);
	strcat(path, "a_geb.h");
	in = fopen(path, "rt");
	if (in == 0) {
		return;
	}
	while (!feof(in)) {
		memset(line, 0, sizeof(line));
		memset(name, 0, sizeof(name));
		fgets(line, 127, in);
		line[strlen(line) - 1] = 0;
		p = strstr(line, "gb_");
		if (p != 0) {
			q = strchr(line, ',');
			if (q == 0) {
				q = line + strlen(line);
			}
			len = q - p;
			memcpy(name, p + 2, len - 2);
			name[len] = 0;
			if (strcmp(name, "_NULL") == 0) {
				strcpy(name, "_GB_NULL");
			}
			value = txt_FindLabelIndex(name);
			if (value == -1) {
				printf("Textlabel nicht gefunden: %s\n", name);
			}
			sprintf(tmp, "#define %s %i\n", name, value);
			fputs(tmp, out);
		}
	}
	fclose(in);
	fclose(out);
}
#endif

/* --- txt_SkipLeadingSpaces.c --- */

/* ADDRESS: GOLDTL 0x0042b790 */
/* ADDRESS: GOLDDETL 0x00425720 */
/* ADDRESS: GOLDDE 0x0042c430 */
char* txt_SkipLeadingSpaces(char* s)
{
	unsigned int i;

	for (i = 0; i < strlen(s);) {
		if (s[i++] != ' ') {
			break;
		}
	}
	if (i == strlen(s)) {
		return 0;
	}
	return s + i - 1;
}

/* --- txt_TrimTrailingSpaces.c --- */

#pragma intrinsic(strlen)

/* ADDRESS: GOLDDETL 0x00425770 */
/* ADDRESS: GOLDDE 0x0042c480 */
void txt_TrimTrailingSpaces(char* s)
{
	int n;

	n = (int) strlen(s) - 1;
	if (s[n] == ' ' && n > 0) {
		do {
			if (s[n] != ' ') {
				s[n + 1] = 0;
				return;
			}
			n--;
		} while (n > 0);
	}
}

/* --- txt_ParseTextVariants.c --- */

#pragma intrinsic(memset, strlen, strcpy, strcat)

/* ADDRESS: GOLD 0x0042c4b0 */
/* ADDRESS: GOLDTL 0x0042b810 */
/* ADDRESS: GOLDDETL 0x004257a0 */
/* ADDRESS: GOLDDE 0x0042c4b0 */
int txt_ParseTextVariants(char* text, int index)
{
	char suffixText[128];
	char secondVariantText[128];
	char firstVariantText[128];
	char commonText[128];
	char tokenCopy[256];
	char firstVariantEntries[4][160];
	char secondVariantEntries[4][160];
	unsigned char count;
	unsigned char kind;
	char* currentToken;
	char* trimmedToken;
	char* openBracket;
	char* variantSeparator;
	char* closeBracket;
	int i;

	memset(firstVariantEntries, 0, sizeof(firstVariantEntries));
	memset(secondVariantEntries, 0, sizeof(secondVariantEntries));
	memset(firstVariantText, 0, sizeof(firstVariantText));
	memset(secondVariantText, 0, sizeof(secondVariantText));
	kind = 0;
	count = 0;
	suffixText[0] = 0;
	commonText[0] = 0;
	currentToken = strtok(text, ",\";\n");
	while (currentToken != 0) {
		if (count == 0) {
			strcpy(tokenCopy, currentToken);
			trimmedToken = txt_SkipLeadingSpaces(tokenCopy);
			txt_TrimTrailingSpaces(trimmedToken);
			if (strcmpi(trimmedToken, "(m)") == 0) {
				kind = 0;
			}
			else if (strcmpi(trimmedToken, "(w)") == 0) {
				kind = 1;
			}
			else if (strcmpi(trimmedToken, "(s)") == 0) {
				kind = 2;
			}
		}
		else {
			trimmedToken = txt_SkipLeadingSpaces(currentToken);
			if (trimmedToken != 0) {
				txt_TrimTrailingSpaces(trimmedToken);
				openBracket = strchr(trimmedToken, '[');
				if (openBracket == 0) {
					strcpy(commonText, trimmedToken);
				}
				else {
					if (openBracket != trimmedToken) {
						memset(commonText, 0, sizeof(commonText));
						strncpy(commonText, trimmedToken, (openBracket - trimmedToken));
					}
					variantSeparator = strchr(openBracket, '/');
					if (variantSeparator != 0) {
						openBracket++;
						memset(firstVariantText, 0, sizeof(firstVariantText));
						strncpy(firstVariantText, openBracket, (variantSeparator - openBracket) - 1);
						closeBracket = strchr(variantSeparator, ']');
						if (closeBracket == 0) {
							return 0;
						}
						variantSeparator++;
						memset(secondVariantText, 0, sizeof(secondVariantText));
						strncpy(secondVariantText, variantSeparator, (closeBracket - variantSeparator) - 1);
						currentToken = closeBracket + 1;
						if (strlen(currentToken) != 0) {
							memset(suffixText, 0, sizeof(suffixText));
							strcpy(suffixText, currentToken);
						}
					}
					else {
						closeBracket = strchr(openBracket, ']');
						if (closeBracket == 0) {
							return 0;
						}
						openBracket++;
						memset(firstVariantText, 0, sizeof(firstVariantText));
						strncpy(firstVariantText, openBracket, (closeBracket - openBracket) - 1);
						openBracket++;
						memset(secondVariantText, 0, sizeof(secondVariantText));
						strncpy(secondVariantText, openBracket, (closeBracket - openBracket) - 1);
						currentToken = closeBracket + 1;
						if (strlen(currentToken) != 0) {
							memset(suffixText, 0, sizeof(suffixText));
							strcpy(suffixText, currentToken);
						}
					}
				}
				sprintf(firstVariantEntries[count - 1], "%s%s%s", commonText, firstVariantText, suffixText);
				sprintf(secondVariantEntries[count - 1], "%s%s%s", commonText, secondVariantText, suffixText);
			}
		}
		currentToken = strtok(0, ",\";\n");
		count++;
	}
	for (i = 0; i < 4; i++) {
		strcat(firstVariantEntries[i], "|");
		strcat((char*) ((int) txt_TextBuffer + (txt_EntryCount << 12)), firstVariantEntries[i]);
		txt_TextBufferSize = txt_TextBufferSize + strlen(firstVariantEntries[i]);
	}
	for (i = 0; i < 4; i++) {
		strcat(secondVariantEntries[i], "|");
		strcat((char*) ((int) txt_TextBuffer + (txt_EntryCount << 12)), secondVariantEntries[i]);
		txt_TextBufferSize = txt_TextBufferSize + strlen(secondVariantEntries[i]);
	}
	text_RecordTables.txt_EntryVariantKinds[txt_EntryCount] = kind;
	sprintf(
		text_RecordTables.txt_TextRecords[txt_EntryCount],
		"%s+%i",
		text_FullTables.txt_FullLabelNames[index - 1],
		txt_EntryCount - txt_TextTable.txt_LabelEntryIndices[index - 1]
	);
	txt_TextBufferSize = txt_TextBufferSize + 1;
	txt_EntryCount = txt_EntryCount + 1;
	return 1;
}

/* --- txt_ParseRandomText.c --- */
int strncmp(const char* a, const char* b, unsigned int n);

/* ADDRESS: GOLDDETL 0x00425c40 */
/* ADDRESS: GOLDDE 0x0042c950 */
void txt_ParseRandomText(char* s)
{
	int kind;

	if (strncmp(s, "{r", 2) == 0) {
		int v = s[2] - '1';
		if (v >= 0 && v <= 9) {
			kind = v + 9;
		}
		else {
			ReportMessage("txt_ParseRandomText(): Syntax error...");
		}
	}
	text_RecordTables.txt_EntryVariantKinds[txt_EntryCount] = kind;
}

#if defined(REBREW_GOLD)
/* --- txt_LoadTextDefinitionList.c --- */
extern int txt_EntryCount;

int txt_LoadTextPointerTable(const char*);

/* ADDRESS: GOLD 0x0042c9c0 */
/* ADDRESS: GOLDDE 0x0042c9c0 */
int txt_LoadTextDefinitionList(const char* path)
{
	FILE* stream;
	char line[200];
	char files[128][512];
	char* slash;
	char* start;
	char* finish;
	int count;
	int i;

	count = 0;
	txt_EntryCount = 0;
	slash = strrchr(path, '\\');
	if (slash != 0) {
		memcpy((void*) txt_InputPath, path, slash - path + 1);
		txt_InputPath[slash - path + 1] = 0;
	}
	else {
		txt_InputPath[0] = ""[0];
	}
	stream = fopen(path, "rt");
	if (stream == 0) {
		MessageBoxA(0, "Could not open Textfiledefinition!", "Error", 0x30);
		m_FreeTracked(*(void**) &txt_TextBuffer);
		*(void**) &txt_TextBuffer = 0;
		return 0;
	}
	do {
		memset(line, 0, sizeof(line));
		fgets(line, 200, stream);
		if (strstr(line, "//") == 0) {
			start = strstr(line, "#include");
			if (start != 0) {
				start = strchr(start, '"');
				if (start == 0) {
					m_FreeTracked(*(void**) &txt_TextBuffer);
					*(void**) &txt_TextBuffer = 0;
					return 0;
				}
				start++;
				finish = strchr(start, '"');
				if (finish == 0) {
					m_FreeTracked(*(void**) &txt_TextBuffer);
					*(void**) &txt_TextBuffer = 0;
					return 0;
				}
				*finish = 0;
				*strrchr(start, '.') = 0;
				strcpy(files[count++], start);
				if (count > 128) {
					m_FreeTracked(*(void**) &txt_TextBuffer);
					*(void**) &txt_TextBuffer = 0;
					return 0;
				}
			}
		}
	} while (!feof(stream));
	fclose(stream);
	for (i = 0; i < count; i++) {
		if (!txt_LoadTextPointerTable(files[i])) {
			return 0;
		}
	}
	hst_CommandlineErrorFlag = 1;
	return 1;
}

/* --- txt_CompileTextResources.c --- */

typedef struct {
	char name[0x60];
	int first;
	int count;
	char* text;
	char pad6c[8];
} TextBank_42bf20;

extern int txt_LabelCount;

void m_FreeTracked(void* p);

char* itoa(int value, char* buf, int radix);

/* The scratch buffer holds 0x4800 texts of 0x1000 bytes each. */
#define TEXT_TABLE ((char (*)[0x4800][0x1000]) txt_TextBuffer)

#define BANK(i) ((TextBank_42bf20*) text_FullTables.txt_TextBanks)[i]

/* Inferred name: compiles text definitions, resources and their C header. */

/* ADDRESS: GOLD 0x0042cbc0 */
/* ADDRESS: GOLDDE 0x0042cbc0 */
int txt_CompileTextResources(char* definitionPath, char* writeHeader)
{
	int scan_index;
	unsigned int column_or_offset;
	int label_count;
	int lineNo;
	int block_comment_depth;
	char* p;
	char* q;

	char* fileName;
	FILE* fp;
	int source_file_index;
	int k;

	int source_file_count;
	int first_source_entry;
	int header_directive_count;
	int pending_text;
	int label_end;
	int text_offset;
	int text_length;
	int i;
	char* start;
	char* finish;
	char* text;
	int indentation_limits[10];
	char line[0xc8];
	char msg[0x100];
	char label_path_scratch[0x80];
	char path[0x104];
	char label_paths_by_depth[10][0xc4];
	char decimal_index_text[0x14];
	char header_directive_lines[0x60][0x100];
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
	first_source_entry = 0;
	block_comment_depth = 0;
	header_directive_count = 0;
	pending_text = 0;
	source_file_count = 0;
	txt_EntryCount = 0;
	for (scan_index = 0; scan_index < 0x80; scan_index++) {
		BANK(scan_index).text = 0;
	}

	txt_TextBuffer = m_alloc(0x4800000, "txt_txt_t:TextArray");
	if (txt_TextBuffer == 0) {
		MessageBoxA((HWND) 0, "Konnte speicher nicht reservieren!", "txt_OpenText", 0x30);
		return 0;
	}
	memset(text_FullTables.txt_FullLabelNames, 0, 0x168000);
	memset(txt_TextBuffer, 0, 0x4800000);
	memset(text_RecordTables.txt_TextRecords, 0, 0x168000);
	memset(text_RecordTables.txt_LabelNames, 0, 0x168000);
	memset(txt_TextTable.txt_TextEntries, 0, 0x12000);
	memset(text_FullTables.txt_TextBanks, 0, 0x3a00);
	memset(text_RecordTables.txt_EntryVariantKinds, 0, 0x12000);
	txt_EntryCount = 0;
	txt_TextBufferSize = 0;
	for (scan_index = 0; scan_index < 0x4800; scan_index++) {
		text_RecordTables.txt_EntryVariantKinds[scan_index] = 0xff;
	}

	p = strrchr(definitionPath, '\\');
	if (p != 0) {
		memset(txt_OutputRootDir, 0, 0x100);
		memset(path, 0, 0x104);
		memcpy(path, definitionPath, p - definitionPath + 1);
		strcpy(txt_InputPath, path);
		strcat(txt_InputPath, "text\\");
		strcpy(txt_OutputRootDir, definitionPath);
		p = strrchr(txt_OutputRootDir, '\\');
		if (p != 0) {
			*p = 0;
		}
		p = strrchr(txt_OutputRootDir, '\\');
		if (p != 0) {
			*p = 0;
		}
		sprintf(path, "%s\\resources\\textbin_%s\\", main_IniLanguage);
		strcpy(txt_OutputRootDir, path);
	}
	else {
		strcpy(txt_InputPath, "text\\");
		strcpy(txt_OutputRootDir, "\\project\\DieGilde\\gfx\\textbin\\");
	}

	fp = (FILE*) fopen(definitionPath, "rt");
	if (fp == 0) {
		MessageBoxA((HWND) 0, "Could not open Textfiledefinition!", "Error", 0x30);
		m_FreeTracked(txt_TextBuffer);
		txt_TextBuffer = 0;
		return 0;
	}

	/* Pass 1: collect output path, header path and the include list. */
	do {
		memset(line, 0, 0xc8);
		fgets(line, 0xc8, fp);
		if (strstr(line, "//") != 0) {
			continue;
		}
		start = strstr(line, "#outputpath");
		if (start != 0) {
			start = strchr(start, '"');
			if (start == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			finish = strchr(++start, '"');
			if (finish == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			*finish = 0;
			strcpy(txt_OutputRootDir, start);
		}
		start = strstr(line, "#headerfile");
		if (start != 0) {
			start = strchr(start, '"');
			if (start == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			finish = strchr(++start, '"');
			if (finish == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			*finish = 0;
			strcpy(text_RecordTables.txt_HeaderFileName, start);
		}
		start = strstr(line, "#include");
		if (start != 0) {
			start = strchr(start, '"');
			if (start == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			finish = strchr(++start, '"');
			if (finish == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			*finish = 0;
			strcpy(included_source_paths[source_file_count++], start);
			if (source_file_count > 0x80) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
		}
	} while (!feof(fp));
	fclose(fp);

	/* Pass 2: compile every listed text file into its binary resource. */
	for (source_file_index = 0; source_file_index < source_file_count; source_file_index++) {
		strcpy(line, txt_InputPath);
		fileName = included_source_paths[source_file_index];
		strcat(line, fileName);
		fp = (FILE*) fopen(line, "rt");
		if (fp == 0) {
			sprintf(msg, "Could not open TextFile: '%s' !", line);
			MessageBoxA((HWND) 0, msg, "Error", 0x30);
			m_FreeTracked(txt_TextBuffer);
			txt_TextBuffer = 0;
			return 0;
		}
		lineNo = 0;
		do {
			memset(line, 0, 0xc8);
			fgets(line, 0xc8, fp);
			if (strcmp(line, "") == 0) {
				break;
			}
			lineNo++;
			scan_index = 0;
			if (strstr(line, "#define") != 0) {
				line[strlen(line) - 1] = 0;
				sprintf(header_directive_lines[header_directive_count++], "%s\n", line);
				if (header_directive_count > 0x60) {
					MessageBoxA((HWND) 0, "To many defines!", "Error", 0x30);
				}
				scan_index = strlen(line);
			}
			if (block_comment_depth != 0) {
				if (strchr(line, '"') == 0 && strstr(line, "*/") != 0) {
					block_comment_depth = 0;
				}
				scan_index = strlen(line);
			}
			while (line[scan_index++] == ' ') {
			}
			scan_index--;
			for (column_or_offset = scan_index; (unsigned int) scan_index < strlen(line);
				 scan_index++, column_or_offset++) {
				switch (line[scan_index]) {
				case '\t':
					column_or_offset += 4;
					continue;
				case '(':
					if (txt_ParseTextVariants(line + scan_index, label_count) == 0) {
						sprintf(msg, "Syntax error in file %s in line %i", fileName, lineNo);
						MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
					}
					scan_index = strlen(line);
					break;
				case '{':
					txt_ParseRandomText(line + scan_index);
					scan_index += 4;
					continue;
				case '/':
					if (line[scan_index + 1] == '*') {
						block_comment_depth++;
						if (strstr(line + scan_index + 1, "*/") != 0) {
							block_comment_depth--;
						}
					}
					scan_index = strlen(line);
					break;
				case '*':
					if (line[scan_index + 1] == '/') {
						block_comment_depth--;
					}
					if (block_comment_depth < 0) {
						sprintf(msg, "txt_TextOpen(): nested comments found. in file %s in line %i", fileName, lineNo);
					}
					break;
				case '_':
					if (pending_text != 0) {
						sprintf(
							msg,
							"Syntax error in file %s in line %i: missing ';'",
							included_source_paths[source_file_index],
							lineNo
						);
						MessageBoxA((HWND) 0, msg, "txt_OpenText", 0x30);
						m_FreeTracked(txt_TextBuffer);
						txt_TextBuffer = 0;
						fclose(fp);
						return 0;
					}
					txt_TextTable.txt_LabelEntryIndices[label_count] = txt_EntryCount;
					label_end = scan_index;
					if (txt_EntryCount == 0x71b) {
						label_end = scan_index;
					}
					while ((unsigned int) label_end < strlen(line) && line[label_end] != 0xa &&
						   line[label_end] != 0x20 && line[label_end] != 9) {
						label_end++;
					}
					memset(text_RecordTables.txt_LabelNames[label_count], 0, 0x50);
					strncpy(text_RecordTables.txt_LabelNames[label_count], line + scan_index, label_end - scan_index);
					for (k = 0; k < 8; k++) {
						if ((int) column_or_offset <= indentation_limits[k]) {
							text_FullTables.txt_LabelDepths[label_count] = k;
							memset(label_paths_by_depth[k], 0, 0x80);
							indentation_limits[k] = column_or_offset;
							memset(text_FullTables.txt_FullLabelNames[label_count], 0, 0x50);
							indentation_limits[k + 1] = column_or_offset + 0xa;
							if (k == 0) {
								strncpy(label_paths_by_depth[0], line + scan_index, label_end - scan_index);
								strcpy(label_path_scratch, label_paths_by_depth[0]);
								for (i = 1; i < 8; i++) {
									indentation_limits[i] = column_or_offset + i * 0xa;
								}
							}
							else {
								strcpy(label_paths_by_depth[k], label_paths_by_depth[k - 1]);
								strncat(label_paths_by_depth[k], line + scan_index, label_end - scan_index);
								strcpy(label_path_scratch, label_paths_by_depth[k - 1]);
								strcat(label_path_scratch, label_paths_by_depth[k]);
							}
							strcpy(text_FullTables.txt_FullLabelNames[label_count], label_paths_by_depth[k]);
							label_count++;
							if (label_count > 0x4800) {
								sprintf(msg, "Zuviele Label! Zeile:%i", lineNo);
								MessageBoxA((HWND) 0, msg, "txt_OpenText", 0x30);
								m_FreeTracked(txt_TextBuffer);
								txt_TextBuffer = 0;
								fclose(fp);
								return 0;
							}
							column_or_offset = column_or_offset + (label_end - scan_index) - 2;
							break;
						}
					}
					scan_index = label_end - 2;
					column_or_offset = column_or_offset + (label_end - scan_index) - 2;
					break;
				case '"':
					scan_index++;
					column_or_offset++;
					k = strchr(line + scan_index, '"') - (line + scan_index);
					if (k < 0) {
						sprintf(msg, "Syntax error in file %s in line %i", fileName, lineNo);
						MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
						break;
					}
					memset(msg, 0, sizeof(msg));
					if (k > 0xff) {
						sprintf(msg, "Line too long in file %s in line %i", fileName, lineNo);
						MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
						break;
					}
					strncpy(msg, line + scan_index, k);
					p = strstr(msg, "/*");
					if (p != 0) {
						scan_index += k + 1;
						column_or_offset += k + 1;
						do {
							q = strstr(msg, "*/");
							if (q < p) {
								sprintf(msg, "Syntax error in file %s in line %i: Missing '/*'", fileName, lineNo);
								MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
								break;
							}
							if (q == 0) {
								sprintf(msg, "Syntax error in file %s in line %i: Missing '*/'", fileName, lineNo);
								MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
								break;
							}
							q += 2;
							memmove(p, q, strlen(q) + 1);
							p = strstr(msg, "/*");
						} while (p != 0);
						k = strlen(msg);
						text = (*TEXT_TABLE)[txt_EntryCount];
						if (strlen(text) + k > 0xfff) {
							sprintf(
								msg,
								"String too long in file %s in line %i",
								included_source_paths[source_file_index],
								lineNo
							);
							m_FreeTracked(txt_TextBuffer);
							txt_TextBuffer = 0;
							return 0;
						}
						strncat(text, msg, k);
					}
					else {
						text = (*TEXT_TABLE)[txt_EntryCount];
						if (strlen(text) + k > 0xfff) {
							sprintf(
								msg,
								"String too long in file %s in line %i",
								included_source_paths[source_file_index],
								lineNo
							);
							m_FreeTracked(txt_TextBuffer);
							txt_TextBuffer = 0;
							return 0;
						}
						strncat(text, line + scan_index, k);
						scan_index += k + 1;
						column_or_offset += k + 1;
					}
					txt_TextBufferSize += k;
					pending_text = 1;
					{
						while (line[scan_index] == ',') {
							scan_index += 2;
							k = strchr(line + scan_index, '"') - (line + scan_index);
							if (k < 0) {
								sprintf(msg, "Syntax error in file %s in line %i", fileName, lineNo);
								MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
								scan_index = strlen(line);
								break;
							}
							msg[0] = '|';
							strcpy(msg + 1, line + scan_index);
							if (strlen((char*) TEXT_TABLE[txt_EntryCount]) + strlen(msg) > 0xfff) {
								sprintf(
									msg,
									"String too long in file %s in line %i",
									included_source_paths[source_file_index],
									lineNo
								);
								m_FreeTracked(txt_TextBuffer);
								txt_TextBuffer = 0;
								return 0;
							}
							strncat((*TEXT_TABLE)[txt_EntryCount], msg, strlen(msg));
							scan_index += k + 1;
							column_or_offset += k + 1;
							txt_TextBufferSize += strlen(msg);
						}
					}
					scan_index--;
					column_or_offset--;
					break;
				case ';':
					strcpy(
						text_RecordTables.txt_TextRecords[txt_EntryCount],
						text_FullTables.txt_FullLabelNames[label_count - 1]
					);
					strcat(text_RecordTables.txt_TextRecords[txt_EntryCount], "+");
					itoa(txt_EntryCount - txt_TextTable.txt_LabelEntryIndices[label_count - 1], decimal_index_text, 10);
					strcat(text_RecordTables.txt_TextRecords[txt_EntryCount], decimal_index_text);
					txt_TextBufferSize++;
					if (++txt_EntryCount > 0x4800) {
						MessageBoxA((HWND) 0, "Zuviele Textenums!", "txt_OpenText", 0x30);
						m_FreeTracked(txt_TextBuffer);
						txt_TextBuffer = 0;
						fclose(fp);
						return 0;
					}
					column_or_offset++;
					pending_text = 0;
					continue;
				}
			}
		} while (!feof(fp));
		fclose(fp);
		p = m_alloc(txt_TextBufferSize, "txt_txt:txt_textbuffer");
		BANK(source_file_index).text = p;
		if (p == 0) {
			MessageBoxA((HWND) 0, "Memory could not be allocated!", "txt_openText", 0x30);
			if (txt_TextBuffer != 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
			}
			return 0;
		}
		memset(p, 0, txt_TextBufferSize);
		text_offset = 0;
		for (scan_index = first_source_entry; scan_index < txt_EntryCount; scan_index++) {
			memcpy(
				BANK(source_file_index).text + text_offset,
				(*TEXT_TABLE)[scan_index],
				strlen((*TEXT_TABLE)[scan_index]) + 1
			);
			txt_TextTable.txt_TextEntries[scan_index] = BANK(source_file_index).text + text_offset;
			text_offset += strlen((*TEXT_TABLE)[scan_index]) + 1;
			if (text_offset > txt_TextBufferSize) {
				ReportMessage("txt_OpenText():Zugriffsverletzung!");
			}
			text_length = strlen((*TEXT_TABLE)[scan_index]);
			for (k = 0; k < text_length; k++) {
				if (txt_TextTable.txt_TextEntries[scan_index][k] == '|') {
					txt_TextTable.txt_TextEntries[scan_index][k] = 0;
				}
			}
		}
		strcpy(line, txt_OutputRootDir);
		strcat(line, fileName);
		q = strrchr(line, '.');
		if (q != 0) {
			*q = 0;
		}
		strcpy(BANK(source_file_index).name, fileName);
		q = strrchr(BANK(source_file_index).name, '.');
		if (q != 0) {
			*q = 0;
		}
		BANK(source_file_index).first = first_source_entry;
		BANK(source_file_index).count = txt_EntryCount - 1;
		strcat(line, ".res");
		fp = (FILE*) fopen(line, "wb");
		if (fp == 0) {
			MessageBoxA((HWND) 0, "Could not write ResourceFile!", "txt_OpenText", 0x30);
			m_FreeTracked(txt_TextBuffer);
			txt_TextBuffer = 0;
			return 0;
		}
		fseek(fp, 0, 0);
		scan_index = txt_EntryCount - first_source_entry;
		fwrite(&scan_index, 4, 1, fp);
		fwrite(&BANK(source_file_index).first, 4, 1, fp);
		fwrite(&BANK(source_file_index).count, 4, 1, fp);
		for (scan_index = first_source_entry; scan_index < txt_EntryCount; scan_index++) {
			text_offset = txt_TextTable.txt_TextEntries[scan_index] - BANK(source_file_index).text;
			fwrite(&text_offset, 4, 1, fp);
		}
		for (scan_index = first_source_entry; scan_index < txt_EntryCount; scan_index++) {
			fwrite(text_RecordTables.txt_TextRecords[scan_index], 0x50, 1, fp);
		}
		for (scan_index = first_source_entry; scan_index < txt_EntryCount; scan_index++) {
			fwrite(&text_RecordTables.txt_EntryVariantKinds[scan_index], 1, 1, fp);
		}
		fwrite(&txt_TextBufferSize, 4, 1, fp);
		fwrite(BANK(source_file_index).text, txt_TextBufferSize, 1, fp);
		fclose(fp);
		first_source_entry = txt_EntryCount;
		txt_TextBufferSize = 0;
		sprintf(msg, "txt_OpenText(): %s compiled!", fileName);
	}

	/* Pass 3: write the C header for the compiled resources. */
	if (writeHeader != 0) {
		strcpy(line, txt_InputPath);
		strcat(line, text_RecordTables.txt_HeaderFileName);
		fp = (FILE*) fopen(line, "wt");
		if (fp == 0) {
			MessageBoxA((HWND) 0, "Could not write HeaderFile!", "txt_OpenText", 0x30);
			m_FreeTracked(txt_TextBuffer);
			txt_TextBuffer = 0;
			return 0;
		}
		fseek(fp, 0, 0);
		{
			for (scan_index = 0; scan_index < label_count; scan_index++) {
				memset(line, 0, 0xc8);
				strcpy(line, "#define ");
				strcat(line, text_FullTables.txt_FullLabelNames[scan_index]);
				strcat(line, "  ");
				itoa(txt_TextTable.txt_LabelEntryIndices[scan_index], decimal_index_text, 10);
				strcat(line, decimal_index_text);
				strcat(line, "\n");
				fputs(line, fp);
			}
		}
		for (scan_index = 0; scan_index < header_directive_count; scan_index++) {
			fputs(header_directive_lines[scan_index], fp);
		}
		fclose(fp);
	}

	if (txt_TextBuffer != 0) {
		m_FreeTracked(txt_TextBuffer);
		txt_TextBuffer = 0;
	}
	txt_LabelCount = label_count;
	hst_CommandlineErrorFlag = 1;
	return 1;
}

#else

/* --- txt_LoadTextFileDefinition.c --- */

/* ADDRESS: GOLDTL 0x0042bd20 */
/* ADDRESS: GOLDDETL 0x00425cb0 */
int txt_LoadTextFileDefinition(char* path)
{
	char* p;
	char* inc;
	char line[0xc8];
	char names[0x80][0x200];
	char* f;
	char* q;
	char* r;
	int n;
	int i;
	int len;

	txt_EntryCount = 0;
	p = strrchr(path, '\\');
	if (p) {
		len = (p - path);
		memcpy(txt_InputPath, path, len + 1);
		txt_InputPath[len + 1] = 0;
	}
	else {
		txt_InputPath[0] = ""[0];
	}
	f = (char*) fopen(path, "rt");
	n = 0;
	if (!f) {
		MessageBoxA(0, "Could not open Textfiledefinition!", "Error", 0x30);
		m_FreeTracked(txt_TextBuffer);
		txt_TextBuffer = 0;
		return 0;
	}
	do {
		memset(line, 0, 0xc8);
		fgets(line, 0xc8, (FILE*) f);
		if (!strstr(line, "//")) {
			inc = strstr(line, "#include");
			if (inc) {
				p = strchr(inc, '"');
				if (!p) {
					m_FreeTracked(txt_TextBuffer);
					txt_TextBuffer = 0;
					return 0;
				}
				p++;
				q = strchr(p, '"');
				if (!q) {
					m_FreeTracked(txt_TextBuffer);
					txt_TextBuffer = 0;
					return 0;
				}
				*q = 0;
				r = strrchr(p, '.');
				*r = 0;
				strcpy(names[n++], p);
				if (n > 0x80) {
					m_FreeTracked(txt_TextBuffer);
					txt_TextBuffer = 0;
					return 0;
				}
			}
		}
	} while (!(f[0xc] & 0x10));
	fclose((FILE*) f);
	for (i = 0; i < n; i++) {
		if (!txt_loadTextFile(names[i])) {
			return 0;
		}
	}
	hst_CommandlineErrorFlag = 1;
	return 1;
}
#endif

/* --- txt_OpenText.c --- */
#if !defined(REBREW_GOLD)

typedef struct {
	char name[0x60];
	int first;
	int count;
	char* text;
	char pad6c[8];
} TextBank_42bf20;

extern int txt_LabelCount;

void m_FreeTracked(void* p);

/* Reads the stdio EOF flag at FILE+0xc. */
#define STREAM_FLAG(f) (*(int*) ((char*) (f) + 0xc))

#define BANK(i) ((TextBank_42bf20*) text_FullTables.txt_TextBanks)[i]

/* The text buffer holds 0x4800 rows of 0x1000 bytes. */
#define TEXT_ROWS ((char (*)[0x4800][0x1000]) txt_TextBuffer)

/* ADDRESS: GOLDTL 0x0042bf20 */
/* ADDRESS: GOLDDETL 0x00425eb0 */
int txt_OpenText(char* definitionPath, char* writeHeader)
{
	int name_laenge;
	int zeilen_pos;
	int spalten_pos;
	int label_count;
	int zeilen_nr;
	int block_comment_depth;
	char* cursor;
	char* cursor_b;
	char* cursor_c;
	char* directive;
	char* name_start;
	char* name_end;
	char* datei_name;
	FILE* fp;
	int datei_index;
	int ende_pos;
	int k;
	int j;
	int len;
	int offset;
	int datei_zahl;
	int start_eintrag;
	int define_zahl;
	int entry_needs_semicolon;
	int indentation_limits[10] = {0, 0x14, 0x28, 0x3c, 0x50, 0x64, 0x78, 0x8c, 0xa0, 0xb4};
	char line[0xc8];
	char msg[0x100];
	char label_pfad[0x80];
	char path[0x104];
	char label_paths_by_depth[10][0xc4];
	char decimal_index_text[0x14];
	char header_define_lines[0x60][0x100];
	char included_source_paths[0x80][0x100];

	label_count = 0;
	start_eintrag = 0;
	block_comment_depth = 0;
	define_zahl = 0;
	entry_needs_semicolon = 0;
	datei_zahl = 0;
	txt_EntryCount = 0;
	for (zeilen_pos = 0; zeilen_pos < 0x80; zeilen_pos++) {
		BANK(zeilen_pos).text = 0;
	}

	cursor = m_alloc(0x4800000, "txt_txt_t:TextArray");
	txt_TextBuffer = cursor;
	if (cursor == 0) {
		MessageBoxA((HWND) 0, "Konnte speicher nicht reservieren!", "txt_OpenText", 0x30);
		return 0;
	}
	memset(text_FullTables.txt_FullLabelNames, 0, 0x168000);
	for (j = 0; j < 0x1200000; j++) {
		((int*) cursor)[j] = 0;
	}
	memset(text_RecordTables.txt_TextRecords, 0, 0x168000);
	memset(text_RecordTables.txt_LabelNames, 0, 0x168000);
	for (j = 0; j < 0x4800; j++) {
		txt_TextTable.txt_TextEntries[j] = 0;
	}
	for (j = 0; j < 0xe80; j++) {
		((int*) text_FullTables.txt_TextBanks)[j] = 0;
	}
#if defined(REBREW_GOLDDETL)
	for (j = 0; j < 0x4800; j++) {
		text_RecordTables.txt_EntryVariantKinds[j] = 0;
	}
#endif
	txt_EntryCount = 0;
	txt_TextBufferSize = 0;
	for (zeilen_pos = 0; zeilen_pos < 0x4800; zeilen_pos++) {
		text_RecordTables.txt_EntryVariantKinds[zeilen_pos] = 0xff;
	}

	cursor = strrchr(definitionPath, '\\');
	if (cursor != 0) {
		memset(txt_OutputRootDir, 0, 0x100);
		memset(path, 0, 0x104);
		memcpy(path, definitionPath, cursor - definitionPath + 1);
		strcpy(txt_InputPath, path);
		strcat(txt_InputPath, "text\\");
#if defined(REBREW_GOLDDETL)
		{
			char* src;
			int off;
			char c;
			src = definitionPath;
			off = txt_OutputRootDir - definitionPath;
			do {
				c = *src;
				*(off + src) = c;
				src++;
			} while (c != 0);
		}
#else
		strcpy(txt_OutputRootDir, definitionPath);
#endif
		cursor = strrchr(txt_OutputRootDir, '\\');
		if (cursor != 0) {
			*cursor = 0;
		}
		cursor = strrchr(txt_OutputRootDir, '\\');
		if (cursor != 0) {
			*cursor = 0;
		}
		sprintf(path, "%s\\resources\\textbin_%s\\", main_IniLanguage);
		strcpy(txt_OutputRootDir, path);
	}
	else {
		strcpy(txt_InputPath, "text\\");
		strcpy(txt_OutputRootDir, "\\project\\DieGilde\\gfx\\textbin\\");
	}

	fp = (FILE*) fopen(definitionPath, "rt");
	if (fp == 0) {
		MessageBoxA((HWND) 0, "Could not open Textfiledefinition!", "Error", 0x30);
		m_FreeTracked(txt_TextBuffer);
		txt_TextBuffer = 0;
		return 0;
	}

	/* Pass 1: collect output path, header path and the include list. */
	do {
		memset(line, 0, 0xc8);
		fgets(line, 0xc8, fp);
		if (strstr(line, "//") != 0) {
			goto pass1_done;
		}
		directive = strstr(line, "#outputpath");
		if (directive != 0) {
			name_start = strchr(directive, '"');
			if (name_start == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			name_start++;
			name_end = strchr(name_start, '"');
			if (name_end == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			*name_end = 0;
			strcpy(txt_OutputRootDir, name_start);
		}
		directive = strstr(line, "#headerfile");
		if (directive != 0) {
			name_start = strchr(directive, '"');
			if (name_start == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			name_start++;
			name_end = strchr(name_start, '"');
			if (name_end == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			*name_end = 0;
			strcpy(text_RecordTables.txt_HeaderFileName, name_start);
		}
		directive = strstr(line, "#include");
		if (directive != 0) {
			name_start = strchr(directive, '"');
			if (name_start == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			name_start++;
			name_end = strchr(name_start, '"');
			if (name_end == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			*name_end = 0;
			strcpy(included_source_paths[datei_zahl++], name_start);
			if (datei_zahl > 0x80) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
		}
	pass1_done:;
	} while ((STREAM_FLAG(fp) & 0x10) == 0);
	fclose(fp);

	/* Pass 2: compile every listed text file into its binary resource. */
	for (datei_index = 0; datei_index < datei_zahl; datei_index++) {
		strcpy(line, txt_InputPath);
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
			if (strcmp(line, "") == 0) {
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
					zeilen_pos += 4;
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
					txt_TextTable.txt_LabelEntryIndices[label_count] = txt_EntryCount;
					ende_pos = zeilen_pos;
					if (txt_EntryCount == 0x71b) {
						ende_pos = zeilen_pos;
					}
					while ((unsigned int) ende_pos < strlen(line) && line[ende_pos] != 0xa && line[ende_pos] != 0x20 &&
						   line[ende_pos] != 9) {
						ende_pos++;
					}
					memset(text_RecordTables.txt_LabelNames[label_count], 0, 0x50);
					name_laenge = ende_pos - zeilen_pos;
					strncpy(text_RecordTables.txt_LabelNames[label_count], line + zeilen_pos, name_laenge);
					for (k = 0; k < 8; k++) {
						if (spalten_pos <= indentation_limits[k]) {
							text_FullTables.txt_LabelDepths[label_count] = k;
							memset(label_paths_by_depth[k], 0, 0x80);
							indentation_limits[k] = spalten_pos;
							memset(text_FullTables.txt_FullLabelNames[label_count], 0, 0x50);
							indentation_limits[k + 1] = spalten_pos + 0xa;
							if (k == 0) {
								strncpy(label_paths_by_depth[0], line + zeilen_pos, ende_pos - zeilen_pos);
								strcpy(label_pfad, label_paths_by_depth[0]);
								for (j = 1; j < 8; j++) {
									indentation_limits[j] = spalten_pos + j * 0xa;
								}
							}
							else {
								strcpy(label_paths_by_depth[k], label_paths_by_depth[k - 1]);
								strncat(label_paths_by_depth[k], line + zeilen_pos, ende_pos - zeilen_pos);
								strcpy(label_pfad, label_paths_by_depth[k - 1]);
								strcat(label_pfad, label_paths_by_depth[k]);
							}
							strcpy(text_FullTables.txt_FullLabelNames[label_count], label_paths_by_depth[k]);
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
					k = strchr(line + zeilen_pos, '"') - (line + zeilen_pos);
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
							cursor_c += 2;
							memmove(cursor, cursor_c, strlen(cursor_c) + 1);
							cursor = strstr(msg, "/*");
						}
						k = strlen(msg);
						cursor_b = TEXT_ROWS[0][txt_EntryCount];
						if (strlen(cursor_b) + k > 0xfff) {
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
						strncat(cursor_b, msg, k);
					}
					else {
						cursor_b = TEXT_ROWS[0][txt_EntryCount];
						if (strlen(cursor_b) + k > 0xfff) {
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
						strncat(cursor_b, line + zeilen_pos, k);
						zeilen_pos += k + 1;
						spalten_pos += k + 1;
					}
					txt_TextBufferSize += k;
					entry_needs_semicolon = 1;
					if (line[zeilen_pos] == ',') {
						do {
							zeilen_pos += 2;
							k = strchr(line + zeilen_pos, '"') - (line + zeilen_pos);
							if (k < 0) {
								sprintf(msg, "Syntax error in file %s in line %i", datei_name, zeilen_nr);
								MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
								zeilen_pos = strlen(line);
								break;
							}
							msg[0] = '|';
							strcpy(msg + 1, line + zeilen_pos);
							if (strlen((char*) TEXT_ROWS[txt_EntryCount]) + strlen(msg) > 0xfff) {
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
							strncat(TEXT_ROWS[0][txt_EntryCount], msg, strlen(msg));
							zeilen_pos += k + 1;
							spalten_pos += k + 1;
							txt_TextBufferSize += (int) strlen(msg);
						} while (line[zeilen_pos] == ',');
					}
					zeilen_pos--;
					spalten_pos--;
					break;
				case ';':
					strcpy(
						text_RecordTables.txt_TextRecords[txt_EntryCount],
						text_FullTables.txt_FullLabelNames[label_count - 1]
					);
					strcat(text_RecordTables.txt_TextRecords[txt_EntryCount], "+");
					itoa(txt_EntryCount - txt_TextTable.txt_LabelEntryIndices[label_count - 1], decimal_index_text, 10);
					strcat(text_RecordTables.txt_TextRecords[txt_EntryCount], decimal_index_text);
					txt_TextBufferSize = txt_TextBufferSize + 1;
					txt_EntryCount = txt_EntryCount + 1;
					if (txt_EntryCount > 0x4800) {
						MessageBoxA((HWND) 0, "Zuviele Textenums!", "txt_OpenText", 0x30);
						m_FreeTracked(txt_TextBuffer);
						txt_TextBuffer = 0;
						fclose(fp);
						return 0;
					}
					spalten_pos++;
					entry_needs_semicolon = 0;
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
			memcpy(BANK(datei_index).text + offset, TEXT_ROWS[0][zeilen_pos], strlen(TEXT_ROWS[0][zeilen_pos]) + 1);
			txt_TextTable.txt_TextEntries[zeilen_pos] = BANK(datei_index).text + offset;
			offset += strlen(TEXT_ROWS[0][zeilen_pos]) + 1;
			if (offset > txt_TextBufferSize) {
				ReportMessage("txt_OpenText():Zugriffsverletzung!");
			}
			len = (int) strlen(TEXT_ROWS[0][zeilen_pos]);
			for (k = 0; k < len; k++) {
				if (txt_TextTable.txt_TextEntries[zeilen_pos][k] == '|') {
					txt_TextTable.txt_TextEntries[zeilen_pos][k] = 0;
				}
			}
		}
		strcpy(line, txt_OutputRootDir);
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
			offset = (txt_TextTable.txt_TextEntries[zeilen_pos] - BANK(datei_index).text);
			fwrite(&offset, 4, 1, fp);
		}
		for (zeilen_pos = start_eintrag; zeilen_pos < txt_EntryCount; zeilen_pos++) {
			fwrite(text_RecordTables.txt_TextRecords[zeilen_pos], 0x50, 1, fp);
		}
		for (zeilen_pos = start_eintrag; zeilen_pos < txt_EntryCount; zeilen_pos++) {
			fwrite(&text_RecordTables.txt_EntryVariantKinds[zeilen_pos], 1, 1, fp);
		}
		fwrite(&txt_TextBufferSize, 4, 1, fp);
		fwrite(BANK(datei_index).text, txt_TextBufferSize, 1, fp);
		fclose(fp);
		start_eintrag = txt_EntryCount;
		txt_TextBufferSize = 0;
		sprintf(msg, "txt_OpenText(): %s compiled!", datei_name);
	}

	/* Pass 3: write the C header for the compiled resources. */
	if (writeHeader == 0) {
		goto success;
	}
	strcpy(line, txt_InputPath);
	strcat(line, text_RecordTables.txt_HeaderFileName);
	fp = (FILE*) fopen(line, "wt");
	if (fp == 0) {
		MessageBoxA((HWND) 0, "Could not write HeaderFile!", "txt_OpenText", 0x30);
		m_FreeTracked(txt_TextBuffer);
		txt_TextBuffer = 0;
		return 0;
	}
	fseek(fp, 0, 0);
	for (zeilen_pos = 0; zeilen_pos < label_count; zeilen_pos++) {
		memset(line, 0, 0xc8);
		strcpy(line, "#define ");
		strcat(line, text_FullTables.txt_FullLabelNames[zeilen_pos]);
		strcat(line, "  ");
		itoa(txt_TextTable.txt_LabelEntryIndices[zeilen_pos], decimal_index_text, 10);
		strcat(line, decimal_index_text);
		strcat(line, "\n");
		fputs(line, fp);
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
#endif

/* --- txt_ReleaseTextBanks.c --- */

/* ADDRESS: GOLD 0x0042e2a0 */
/* ADDRESS: GOLDTL 0x0042d5f0 */
/* ADDRESS: GOLDDETL 0x00427590 */
/* ADDRESS: GOLDDE 0x0042e2a0 */
void txt_ReleaseTextBanks(void)
{
	int i;

	for (i = 0; i < 128; i++) {
		if (*(void**) (text_FullTables.txt_TextBanks[i] + 0x68) != 0) {
			m_FreeTracked(*(void**) (text_FullTables.txt_TextBanks[i] + 0x68));
			*(void**) (text_FullTables.txt_TextBanks[i] + 0x68) = 0;
			memset(text_FullTables.txt_TextBanks[i], 0, 0x74);
		}
	}
}

/* --- vfs_text.c --- */

typedef struct {
	char name[0x60];
	int first;
	int count;
	char* text;
	char pad6c[8];
} TEXT_BANK_ENTRY;

extern int txt_FindTextBank(const char* name);
void vfs_fseek(void* f, int off, int whence);
int vfs_ReadData(char* buf, int size, int count, char* f);

/* ADDRESS: GOLD 0x0042e2e0 */
/* ADDRESS: GOLDTL 0x0042d630 */
/* ADDRESS: GOLDDETL 0x004275d0 */
/* ADDRESS: GOLDDE 0x0042e2e0 */
int txt_FindTextBank(const char* name)
{
	int i;

	for (i = 0; i < 128; i++) {
		if (strcmpi(text_FullTables.txt_TextBanks[i], name) == 0 && text_FullTables.txt_TextBanks[i][0] != 0) {
			return i;
		}
	}
	return -1;
}

/* --- txt_ReleaseTextBank.c --- */

/* ADDRESS: GOLDDETL 0x00427610 */
/* ADDRESS: GOLDDE 0x0042e320 */
void txt_ReleaseTextBank(int bankName)
{
	int i;
	int x;
	i = txt_FindTextBank((const char*) bankName);
	if (i == -1) {
		return;
	}
	x = ((int*) ((char*) &text_FullTables.txt_TextBanks + 0x68))[i * 29];
	m_FreeTracked((void*) x);
	((int*) ((char*) &text_FullTables.txt_TextBanks + 0x68))[i * 29] = 0;
}

/* Reloads a text bank from its language resource file. */
/* ADDRESS: GOLD 0x0042e360 */
/* ADDRESS: GOLDTL 0x0042d6b0 */
/* ADDRESS: GOLDDETL 0x00427650 */
/* ADDRESS: GOLDDE 0x0042e360 */
int txt_ReloadTextFile(const char* name)
{
	int idx;
	void* f;
	int i;
	int n;
	int size;
	int* ofs;
	char path[0x100];

	idx = txt_FindTextBank(name);
	if (idx == -1) {
		return 0;
	}
	sprintf(path, "textbin_%s\\%s.res", main_IniLanguage, ((TEXT_BANK_ENTRY*) text_FullTables.txt_TextBanks)[idx].name);
	f = vfs_Tfopen(path, "rb", vfs_RootDir);
	if (f == 0) {
		return 0;
	}
	vfs_fseek(f, 0, 0);
	vfs_ReadData((char*) &n, 4, 1, f);
	vfs_ReadData((char*) &((TEXT_BANK_ENTRY*) text_FullTables.txt_TextBanks)[idx].first, 4, 1, f);
	vfs_ReadData((char*) &((TEXT_BANK_ENTRY*) text_FullTables.txt_TextBanks)[idx].count, 4, 1, f);
	ofs = m_alloc(n * 4, "txt_txt:txt_ReloadTextFile:PointerTable");
	vfs_ReadData((char*) ofs, n * 4, 1, f);
	for (i = 0; i < n; i++) {
		vfs_ReadData(
			text_RecordTables.txt_TextRecords[((TEXT_BANK_ENTRY*) text_FullTables.txt_TextBanks)[idx].first + i],
			0x50,
			1,
			f
		);
	}
	for (i = 0; i < n; i++) {
		vfs_ReadData(
			(char*) &text_RecordTables
				.txt_EntryVariantKinds[((TEXT_BANK_ENTRY*) text_FullTables.txt_TextBanks)[idx].first + i],
			1,
			1,
			f
		);
	}
	vfs_ReadData((char*) &size, 4, 1, f);
	((TEXT_BANK_ENTRY*) text_FullTables.txt_TextBanks)[idx].text =
		(char*) m_alloc(size, "txt_txt:txt_ReloadTextFile:Pointer");
	vfs_ReadData(((TEXT_BANK_ENTRY*) text_FullTables.txt_TextBanks)[idx].text, size, 1, f);
	i = 0;
	if (n > 0) {
		char** dst;
		char* textBase;

		dst = &txt_TextTable.txt_TextEntries[((TEXT_BANK_ENTRY*) text_FullTables.txt_TextBanks)[idx].first];
		textBase = ((TEXT_BANK_ENTRY*) text_FullTables.txt_TextBanks)[idx].text;
		do {
			*dst++ = textBase + ofs[i];
			i++;
		} while (i < n);
	}
	CloseVfsStream(f);
	m_FreeTracked(ofs);
	return 1;
}

/* --- txt_loadTextFile.c --- */
#if !defined(REBREW_GOLD)

struct VFS_DIR;

extern int vfs_ReadData(char* buf, int size, int count, char* stream);

/* Loader of one text table set: finds the next free name slot, opens the
 * record file for it, then reads counts, pointer tables and record payloads
 * into the slot. Native body ends at 0x42dabe (extent 0x240). */
#define TEXT_FILE_SLOTS ((int) text_FullTables.txt_TextBanks)

/* ADDRESS: GOLDTL 0x0042d880 */
/* ADDRESS: GOLDDETL 0x00427820 */
unsigned int txt_loadTextFile(char* name)
{
	register int i;
	int a;
	int b;
	void* table;
	int* pcount;
	char path[0x104];
	char msg[0x100];
	char* rec;
	void* stream;
	int count;
	char* q;
	char ch;
	int* dst;
	int base;
	int limit;

	i = 0;
	count = 0;
	a = count;
	b = count;
	rec = (char*) TEXT_FILE_SLOTS;
	while (1) {
		if (*rec == 0) {
			break;
		}
		rec += 0x74;
		i++;
		if ((int) rec >= (int) text_FullTables.txt_TextBanks + 0x3a00) {
			return 0;
		}
	}
	if (i >= 0x80) {
		return 0;
	}
	{
		sprintf(path, "textbin_%s\\%s.res", main_IniLanguage, name);
		stream = vfs_Tfopen(path, "rb", vfs_RootDir);
		if (!stream) {
			sprintf(msg, "Could not open textfile:%s", path);
			ReportMessage(msg);
			return 0;
		}
		vfs_fseek(stream, 0, 0);
		q = name;
		i *= 0x74;
		rec = (char*) (TEXT_FILE_SLOTS + i);
		do {
			ch = *q;
			rec[q - name] = ch;
			q++;
		} while (ch);
		vfs_ReadData((char*) &a, 4, 1, stream);
		rec = (char*) (TEXT_FILE_SLOTS + i + 0x60);
		vfs_ReadData((char*) rec, 4, 1, stream);
		pcount = (int*) (TEXT_FILE_SLOTS + i + 0x64);
		vfs_ReadData((char*) pcount, 4, 1, stream);
		table = m_alloc(a * 4, "txt_txt:txt_loadTextFile:PointerTable");
		vfs_ReadData(table, 4, a, stream);
		for (count = 0; count < a; count++) {
			vfs_ReadData((char*) &text_RecordTables.txt_TextRecords[*(volatile int*) rec + count], 0x50, 1, stream);
		}
		for (count = 0; count < a; count++) {
			vfs_ReadData((char*) &text_RecordTables.txt_EntryVariantKinds[*(volatile int*) rec + count], 1, 1, stream);
		}
		vfs_ReadData((char*) &b, 4, 1, stream);
		*(int*) (TEXT_FILE_SLOTS + i + 0x68) = (int) m_alloc(b, "txt_txt:txt_loadTextFile:Pointer");
		vfs_ReadData((char*) *(int*) (TEXT_FILE_SLOTS + i + 0x68), b, 1, stream);
		limit = a;
		count = 0;
		if (limit > 0) {
			dst = (int*) (txt_TextTable.txt_TextEntries + *(volatile int*) rec);
			base = *(volatile int*) (TEXT_FILE_SLOTS + i + 0x68);
			for (; limit > count; count++) {
				*dst = ((int*) table)[count] + base;
				dst++;
			}
		}
		if (*pcount > txt_EntryCount + 1) {
			txt_EntryCount = *pcount + 1;
		}
		CloseVfsStream(stream);
		m_FreeTracked(table);
		return 1;
	}
	return 0;
}

/* --- txt_SaveTextFile.c --- */

/* ADDRESS: GOLDTL 0x0042dac0 */
int txt_SaveTextFile(int a)
{
	char buf[0x104];
	void* f;
	int n, v;
	int *first, *last;

	sprintf(
		buf,
		"%s\\german\\textbin_%s\\%s.res",
		(unsigned long) txt_InputPath,
		(unsigned long) main_IniLanguage,
		text_FullTables.txt_TextBanks[a]
	);
	f = fopen(buf, "wb");
	if (f == 0) {
		MessageBoxA(0, "Could not write ResourceFile!", "txt_SaveTextFile", 0x30);
		m_FreeTracked((void*) txt_TextBuffer);
		txt_TextBuffer = 0;
		return 0;
	}
	fseek(f, 0, 0);
	first = (int*) (text_FullTables.txt_TextBanks[a] + 0x60);
	last = (int*) (text_FullTables.txt_TextBanks[a] + 0x64);
	n = *last - *first + 1;
	fwrite(&n, 4, 1, f);
	fwrite(first, 4, 1, f);
	fwrite(last, 4, 1, f);
	for (n = *first; n < *last + 1; n++) {
		v = (int) txt_TextTable.txt_TextEntries[n] - *(int*) (text_FullTables.txt_TextBanks[a] + 0x68);
		fwrite(&v, 4, 1, f);
	}
	for (n = *first; n < *last + 1; n++) {
		fwrite(text_RecordTables.txt_TextRecords[n], 0x50, 1, f);
	}
	for (n = *first; n < *last + 1; n++) {
		fwrite(text_RecordTables.txt_EntryVariantKinds + n, 1, 1, f);
	}

	fwrite(text_FullTables.txt_TextBanks[a] + 0x6c, 4, 1, f);
	fwrite(
		*(void**) (text_FullTables.txt_TextBanks[a] + 0x68),
		*(int*) (text_FullTables.txt_TextBanks[a] + 0x6c),
		1,
		f
	);
	fclose((FILE*) f);
	return 1;
}
#endif

#if defined(REBREW_GOLD)
/* --- txt_LoadTextPointerTable.c --- */

int vfs_ReadData(char* buffer, int size, int count, char* file);
struct VFS_DIR;

/* Gold txt_loadTextFile (GOLDTL 0x42d880): loads one text table set into the
 * next free 0x74-byte name slot at 0x1431fc0. */
/* ADDRESS: GOLD 0x0042e530 */
/* ADDRESS: GOLDDE 0x0042e530 */
int txt_LoadTextPointerTable(const char* name)
{
	register int i;
	int a;
	int b;
	void* table;
	int* pcount;
	char path[0x104];
	char msg[0x100];
	char* rec;
	void* stream;
	int count;
	const char* q;
	char ch;
	int* dst;
	int base;
	int limit;

	i = 0;
	count = 0;
	a = count;
	b = count;
	rec = (char*) text_FullTables.txt_TextBanks;
	while (1) {
		if (*rec == 0) {
			break;
		}
		rec += 0x74;
		i++;
		if ((int) rec >= (int) text_FullTables.txt_TextBanks + 0x3a00) {
			return 0;
		}
	}
	if (i >= 0x80) {
		return 0;
	}
	{
		sprintf(path, "textbin_%s\\%s.res", main_IniLanguage, name);
		stream = vfs_Tfopen(path, "rb", vfs_RootDir);
		if (!stream) {
			sprintf(msg, "Could not open textfile:%s", path);
			ReportMessage(msg);
			return 0;
		}
		vfs_fseek(stream, 0, 0);
		q = name;
		i *= 0x74;
		rec = (char*) ((int) text_FullTables.txt_TextBanks + i);
		do {
			ch = *q;
			rec[q - name] = ch;
			q++;
		} while (ch);
		vfs_ReadData((char*) &a, 4, 1, stream);
		rec = (char*) ((int) text_FullTables.txt_TextBanks + i + 0x60);
		vfs_ReadData((char*) rec, 4, 1, stream);
		pcount = (int*) ((int) text_FullTables.txt_TextBanks + i + 0x64);
		vfs_ReadData((char*) pcount, 4, 1, stream);
		table = m_alloc(a * 4, "txt_txt:txt_loadTextFile:PointerTable");
		vfs_ReadData(table, 4, a, stream);
		for (count = 0; count < a; count++) {
			vfs_ReadData((char*) &text_RecordTables.txt_TextRecords[*(volatile int*) rec + count], 0x50, 1, stream);
		}
		for (count = 0; count < a; count++) {
			vfs_ReadData((char*) &text_RecordTables.txt_EntryVariantKinds[*(volatile int*) rec + count], 1, 1, stream);
		}
		vfs_ReadData((char*) &b, 4, 1, stream);
		*(int*) ((int) text_FullTables.txt_TextBanks + i + 0x68) = (int) m_alloc(b, "txt_txt:txt_loadTextFile:Pointer");
		vfs_ReadData((char*) *(int*) ((int) text_FullTables.txt_TextBanks + i + 0x68), b, 1, stream);
		limit = a;
		count = 0;
		if (limit > 0) {
			dst = (int*) (txt_TextTable.txt_TextEntries + *(volatile int*) rec);
			base = *(volatile int*) ((int) text_FullTables.txt_TextBanks + i + 0x68);
			for (; limit > count; count++) {
				*dst = ((int*) table)[count] + base;
				dst++;
			}
		}
		if (*pcount > txt_EntryCount + 1) {
			txt_EntryCount = *pcount + 1;
		}
		CloseVfsStream(stream);
		m_FreeTracked(table);
		return 1;
	}
	return 0;
}

#endif
/* --- txt_FindEntryIndex.c --- */
#if defined(REBREW_GOLD)
#include <string.h>

/* ADDRESS: GOLD 0x0042e770 */
/* ADDRESS: GOLDDE 0x0042e770 */
int txt_FindEntryIndex(char* name)
{
	char* e;
	int i;

	i = 0;
	e = (char*) text_RecordTables.txt_TextRecords;
	do {
		if (strcmpi(name, e) == 0) {
			return i;
		}
		e += 0x50;
		i++;
	} while ((int) e < ((int) text_RecordTables.txt_TextRecords + 0x168000));
	return -1;
}
#else

/* ADDRESS: GOLDTL 0x0042dc90 */
/* ADDRESS: GOLDDETL 0x00427a60 */
int txt_FindEntryIndex(const char* name)
{
	int i;

	for (i = 0; i < 0x4800; i++) {
		if (strcmpi(name, text_RecordTables.txt_TextRecords[i]) == 0) {
			return i;
		}
	}
	return -1;
}
#endif

int txt_EntryCount = 0;
int txt_LabelCount = 0;
char* txt_TextBuffer = 0;
int txt_TextBufferSize = 0;
