/* clang-format off */
#include <string.h>
#include "Units/units_storage.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/Units/Error/error_message.h"
#include <windows.h>
#include "Develop/Units/m_alloc/m_alloc.h"
/* Kept beside the other initialized text scalars in link order below. */
extern char* txt_TextBuffer;
extern int txt_LabelCount;

/* Stream declarations match the definitions in vfs.c. */
int vfs_fseek(char* stream, int offset, int origin);
int vfs_fread(char* buffer, int size, int count, char* stream);
/* clang-format on */

char main_IniLanguage[64] = "german";

char txt_OutputRootDir[256];
char txt_InputPath[256];
TEXT_RECORDTABLES text_RecordTables;
TEXT_FULLTABLES text_FullTables;
/* ADDRESS: GOLDTL 0x014a5320 */
/* ADDRESS: GOLDDETL 0x0144a280 */
TEXT_ENTRY_TABLE txt_TextTable;
int hst_CommandlineErrorFlag;

/* In-memory bank descriptor. The resource file stores offsets instead of pointers. */
typedef struct {
	char name[0x60];
	int erster_eintrag;
	int letzter_eintrag;
	char* text;
	int textgroesse;
	unsigned char unbekannt_70[4];
} TEXT_BANK_ENTRY;

typedef char check_text_bank_size[sizeof(TEXT_BANK_ENTRY) == sizeof(text_FullTables.txt_TextBanks[0]) ? 1 : -1];

#define TEXT_BANK(i) (((TEXT_BANK_ENTRY*) text_FullTables.txt_TextBanks)[i])

/* One 4 KiB scratch row per text entry. The continuation-length
 * checks use the native whole-table stride before appending to a row. */
typedef char TEXT_SCRATCH_ROW[0x1000];
typedef TEXT_SCRATCH_ROW TEXT_SCRATCH_TABLE[txt_TEXT_ENTRY_COUNT];
#define SCRATCH_TABLE ((TEXT_SCRATCH_TABLE*) txt_TextBuffer)
#define SCRATCH_ROW(i) ((*SCRATCH_TABLE)[i])

/* ADDRESS: GOLDTL 0x0042b2f0 */
/* ADDRESS: GOLDDETL 0x004256a0 */
/* ADDRESS: GOLD 0x0042c3b0 */
/* ADDRESS: GOLDDE 0x0042c3b0 */
char* io_GetCase(char* variants, int case_index, char mode)
{
	char* variant;
	int variant_index;
	int byte_index;
	char* fallback;
	int last_step;

	variant = variants;
	variant_index = 0;
	if (mode == 8) {
		case_index += 4;
		fallback = variants;
	}
	last_step = case_index - 1;
	while (variant_index < last_step) {
		byte_index = 0;
		while (variant[byte_index++] != 0) {
		}
		variant = variant + byte_index - 1;
		if (variant == 0) {
			return variants;
		}
		variant++;
		variant_index++;
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		if (variant_index == 4) {
			fallback = variant;
		}
		else if (variant_index == 6 && *variant != 0) {
			fallback = variant;
		}
	}
	if (*variant == 0) {
		if (mode == 4) {
			variant = variants;
		}
		else if (mode == 8) {
			variant = fallback;
		}
	}
	return variant;
}

/* ADDRESS: GOLDTL 0x0042b370 */
int txt_FindLabelIndex(const char* name)
{
	int i;

	for (i = 0; text_RecordTables.txt_LabelNames[i] != 0 && i < txt_TEXT_ENTRY_COUNT - 1; i++) {
		if (strcmpi(text_RecordTables.txt_LabelNames[i], name) == 0) {
			return txt_TextTable.txt_LabelEntryIndices[i];
		}
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x0042b3c0 */
void txt_GenerateTextIndexHeader(void)
{
	char* enum_prefix;
	char* enum_end;
	int enum_length;
	int text_index;
	FILE* header_stream;
	FILE* enum_stream;
	int path_index;
	char path_byte;
	char label[128];
	char line[128];
	char path[256];
	char define_line[128];

	path_index = 0;
	do {
		path_byte = txt_InputPath[path_index];
		path[path_index] = path_byte;
		path_index++;
	} while (path_byte != 0);
	strcat(path, "f3_textindex.h");
	header_stream = fopen(path, "wt");
	path_index = 0;
	do {
		path_byte = txt_InputPath[path_index];
		path[path_index] = path_byte;
		path_index++;
	} while (path_byte != 0);
	strcat(path, "a_obj.h");
	enum_stream = fopen(path, "rt");
	if (enum_stream == 0) {
		return;
	}
	while (!feof(enum_stream)) {
		memset(line, 0, sizeof(line));
		memset(label, 0, sizeof(label));
		fgets(line, 127, enum_stream);
		line[strlen(line) - 1] = 0;
		enum_prefix = strstr(line, "ob_");
		if (enum_prefix != 0) {
			enum_end = strchr(line, ',');
			if (enum_end == 0) {
				enum_end = line + strlen(line);
			}
			enum_length = enum_end - enum_prefix;
			memcpy(label, enum_prefix + 2, enum_length - 2);
			label[enum_length] = 0;
			if (strcmp(label, "_NULL") == 0) {
				strcpy(label, "_OB_NULL");
			}
			text_index = txt_FindLabelIndex(label);
			if (text_index == -1) {
				printf("Textlabel nicht gefunden: %s\n", label);
			}
			sprintf(define_line, "#define %s %i\n", label, text_index);
			fputs(define_line, header_stream);
		}
	}
	fclose(enum_stream);
	path_index = 0;
	do {
		path_byte = txt_InputPath[path_index];
		path[path_index] = path_byte;
		path_index++;
	} while (path_byte != 0);
	strcat(path, "a_geb.h");
	enum_stream = fopen(path, "rt");
	if (enum_stream == 0) {
		return;
	}
	while (!feof(enum_stream)) {
		memset(line, 0, sizeof(line));
		memset(label, 0, sizeof(label));
		fgets(line, 127, enum_stream);
		line[strlen(line) - 1] = 0;
		enum_prefix = strstr(line, "gb_");
		if (enum_prefix != 0) {
			enum_end = strchr(line, ',');
			if (enum_end == 0) {
				enum_end = line + strlen(line);
			}
			enum_length = enum_end - enum_prefix;
			memcpy(label, enum_prefix + 2, enum_length - 2);
			label[enum_length] = 0;
			if (strcmp(label, "_NULL") == 0) {
				strcpy(label, "_GB_NULL");
			}
			text_index = txt_FindLabelIndex(label);
			if (text_index == -1) {
				printf("Textlabel nicht gefunden: %s\n", label);
			}
			sprintf(define_line, "#define %s %i\n", label, text_index);
			fputs(define_line, header_stream);
		}
	}
	fclose(enum_stream);
	fclose(header_stream);
}

/* ADDRESS: GOLDTL 0x0042b790 */
/* ADDRESS: GOLDDETL 0x00425720 */
/* ADDRESS: GOLDDE 0x0042c430 */
char* io_Ltrim(char* text)
{
	unsigned int i;

	for (i = 0; i < strlen(text);) {
		if (text[i++] != ' ') {
			break;
		}
	}
	if (i == strlen(text)) {
		return 0;
	}
	return text + i - 1;
}

#pragma intrinsic(strlen)

/* ADDRESS: GOLDDETL 0x00425770 */
/* ADDRESS: GOLDDE 0x0042c480 */
void io_Rtrim(char* text)
{
	int end;

	end = (int) strlen(text) - 1;
	if (text[end] == ' ' && end > 0) {
		do {
			if (text[end] != ' ') {
				text[end + 1] = 0;
				return;
			}
			end--;
		} while (end > 0);
	}
}

#pragma intrinsic(memset, strlen, strcpy, strcat)

/* ADDRESS: GOLD 0x0042c4b0 */
/* ADDRESS: GOLDTL 0x0042b810 */
/* ADDRESS: GOLDDETL 0x004257a0 */
/* ADDRESS: GOLDDE 0x0042c4b0 */
int io_ParseSubstitution(char* text, int index)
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
			trimmedToken = io_Ltrim(tokenCopy);
			io_Rtrim(trimmedToken);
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
			trimmedToken = io_Ltrim(currentToken);
			if (trimmedToken != 0) {
				io_Rtrim(trimmedToken);
				openBracket = strchr(trimmedToken, '[');
				if (openBracket == 0) {
					strcpy(commonText, trimmedToken);
				}
				else {
					if (openBracket != trimmedToken) {
						memset(commonText, 0, sizeof(commonText));
						strncpy(commonText, trimmedToken, openBracket - trimmedToken);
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
		strcat(SCRATCH_ROW(txt_EntryCount), firstVariantEntries[i]);
		txt_TextBufferSize += strlen(firstVariantEntries[i]);
	}
	for (i = 0; i < 4; i++) {
		strcat(secondVariantEntries[i], "|");
		strcat(SCRATCH_ROW(txt_EntryCount), secondVariantEntries[i]);
		txt_TextBufferSize += strlen(secondVariantEntries[i]);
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

/* ADDRESS: GOLDDETL 0x00425c40 */
/* ADDRESS: GOLDDE 0x0042c950 */
void txt_ParseRandomText(char* text)
{
	int kind;

	if (strncmp(text, "{r", 2) == 0) {
		int variant_index = text[2] - '1';
		if (variant_index >= 0 && variant_index <= 9) {
			kind = variant_index + 9;
		}
		else {
			err_Inform("txt_ParseRandomText(): Syntax error...");
		}
	}
	text_RecordTables.txt_EntryVariantKinds[txt_EntryCount] = kind;
}

#if defined(REBREW_GOLD)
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
		memcpy(txt_InputPath, path, slash - path + 1);
		txt_InputPath[slash - path + 1] = 0;
	}
	else {
		txt_InputPath[0] = ""[0];
	}
	stream = fopen(path, "rt");
	if (stream == 0) {
		MessageBoxA(0, "Could not open Textfiledefinition!", "Error", 0x30);
		m_free_debug(txt_TextBuffer);
		txt_TextBuffer = 0;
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
					m_free_debug(txt_TextBuffer);
					txt_TextBuffer = 0;
					return 0;
				}
				start++;
				finish = strchr(start, '"');
				if (finish == 0) {
					m_free_debug(txt_TextBuffer);
					txt_TextBuffer = 0;
					return 0;
				}
				*finish = 0;
				*strrchr(start, '.') = 0;
				strcpy(files[count++], start);
				if (count > 128) {
					m_free_debug(txt_TextBuffer);
					txt_TextBuffer = 0;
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
		TEXT_BANK(scan_index).text = 0;
	}

	txt_TextBuffer = m_alloc(sizeof(TEXT_SCRATCH_TABLE), "txt_txt_t:TextArray");
	if (txt_TextBuffer == 0) {
		MessageBoxA(0, "Konnte speicher nicht reservieren!", "txt_OpenText", 0x30);
		return 0;
	}
	memset(text_FullTables.txt_FullLabelNames, 0, sizeof(text_FullTables.txt_FullLabelNames));
	memset(txt_TextBuffer, 0, 0x4800000);
	memset(text_RecordTables.txt_TextRecords, 0, sizeof(text_RecordTables.txt_TextRecords));
	memset(text_RecordTables.txt_LabelNames, 0, sizeof(text_RecordTables.txt_LabelNames));
	memset(txt_TextTable.txt_TextEntries, 0, 0x12000);
	memset(text_FullTables.txt_TextBanks, 0, 0x3a00);
	memset(text_RecordTables.txt_EntryVariantKinds, 0, 0x12000);
	txt_EntryCount = 0;
	txt_TextBufferSize = 0;
	for (scan_index = 0; scan_index < txt_TEXT_ENTRY_COUNT; scan_index++) {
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

	fp = fopen(definitionPath, "rt");
	if (fp == 0) {
		MessageBoxA(0, "Could not open Textfiledefinition!", "Error", 0x30);
		m_free_debug(txt_TextBuffer);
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
				m_free_debug(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			finish = strchr(++start, '"');
			if (finish == 0) {
				m_free_debug(txt_TextBuffer);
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
				m_free_debug(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			finish = strchr(++start, '"');
			if (finish == 0) {
				m_free_debug(txt_TextBuffer);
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
				m_free_debug(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			finish = strchr(++start, '"');
			if (finish == 0) {
				m_free_debug(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			*finish = 0;
			strcpy(included_source_paths[source_file_count++], start);
			if (source_file_count > 0x80) {
				m_free_debug(txt_TextBuffer);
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
		fp = fopen(line, "rt");
		if (fp == 0) {
			sprintf(msg, "Could not open TextFile: '%s' !", line);
			MessageBoxA(0, msg, "Error", 0x30);
			m_free_debug(txt_TextBuffer);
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
					MessageBoxA(0, "To many defines!", "Error", 0x30);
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
					if (io_ParseSubstitution(line + scan_index, label_count) == 0) {
						sprintf(msg, "Syntax error in file %s in line %i", fileName, lineNo);
						MessageBoxA(0, msg, "Error in textfile", 0x30);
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
						MessageBoxA(0, msg, "txt_OpenText", 0x30);
						m_free_debug(txt_TextBuffer);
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
							if (label_count > txt_TEXT_ENTRY_COUNT) {
								sprintf(msg, "Zuviele Label! Zeile:%i", lineNo);
								MessageBoxA(0, msg, "txt_OpenText", 0x30);
								m_free_debug(txt_TextBuffer);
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
						MessageBoxA(0, msg, "Error in textfile", 0x30);
						break;
					}
					memset(msg, 0, sizeof(msg));
					if (k > 0xff) {
						sprintf(msg, "Line too long in file %s in line %i", fileName, lineNo);
						MessageBoxA(0, msg, "Error in textfile", 0x30);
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
								MessageBoxA(0, msg, "Error in textfile", 0x30);
								break;
							}
							if (q == 0) {
								sprintf(msg, "Syntax error in file %s in line %i: Missing '*/'", fileName, lineNo);
								MessageBoxA(0, msg, "Error in textfile", 0x30);
								break;
							}
							q += 2;
							memmove(p, q, strlen(q) + 1);
							p = strstr(msg, "/*");
						} while (p != 0);
						k = strlen(msg);
						text = SCRATCH_ROW(txt_EntryCount);
						if (strlen(text) + k > 0xfff) {
							sprintf(
								msg,
								"String too long in file %s in line %i",
								included_source_paths[source_file_index],
								lineNo
							);
							m_free_debug(txt_TextBuffer);
							txt_TextBuffer = 0;
							return 0;
						}
						strncat(text, msg, k);
					}
					else {
						text = SCRATCH_ROW(txt_EntryCount);
						if (strlen(text) + k > 0xfff) {
							sprintf(
								msg,
								"String too long in file %s in line %i",
								included_source_paths[source_file_index],
								lineNo
							);
							m_free_debug(txt_TextBuffer);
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
								MessageBoxA(0, msg, "Error in textfile", 0x30);
								scan_index = strlen(line);
								break;
							}
							msg[0] = '|';
							strcpy(msg + 1, line + scan_index);
							if (strlen((char*) SCRATCH_TABLE[txt_EntryCount]) + strlen(msg) > 0xfff) {
								sprintf(
									msg,
									"String too long in file %s in line %i",
									included_source_paths[source_file_index],
									lineNo
								);
								m_free_debug(txt_TextBuffer);
								txt_TextBuffer = 0;
								return 0;
							}
							strncat(SCRATCH_ROW(txt_EntryCount), msg, strlen(msg));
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
					if (++txt_EntryCount > txt_TEXT_ENTRY_COUNT) {
						MessageBoxA(0, "Zuviele Textenums!", "txt_OpenText", 0x30);
						m_free_debug(txt_TextBuffer);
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
		TEXT_BANK(source_file_index).text = p;
		if (p == 0) {
			MessageBoxA(0, "Memory could not be allocated!", "txt_openText", 0x30);
			if (txt_TextBuffer != 0) {
				m_free_debug(txt_TextBuffer);
				txt_TextBuffer = 0;
			}
			return 0;
		}
		memset(p, 0, txt_TextBufferSize);
		text_offset = 0;
		for (scan_index = first_source_entry; scan_index < txt_EntryCount; scan_index++) {
			memcpy(
				TEXT_BANK(source_file_index).text + text_offset,
				SCRATCH_ROW(scan_index),
				strlen(SCRATCH_ROW(scan_index)) + 1
			);
			txt_TextTable.txt_TextEntries[scan_index] = TEXT_BANK(source_file_index).text + text_offset;
			text_offset += strlen(SCRATCH_ROW(scan_index)) + 1;
			if (text_offset > txt_TextBufferSize) {
				err_Inform("txt_OpenText():Zugriffsverletzung!");
			}
			text_length = strlen(SCRATCH_ROW(scan_index));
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
		strcpy(TEXT_BANK(source_file_index).name, fileName);
		q = strrchr(TEXT_BANK(source_file_index).name, '.');
		if (q != 0) {
			*q = 0;
		}
		TEXT_BANK(source_file_index).erster_eintrag = first_source_entry;
		TEXT_BANK(source_file_index).letzter_eintrag = txt_EntryCount - 1;
		strcat(line, ".res");
		fp = fopen(line, "wb");
		if (fp == 0) {
			MessageBoxA(0, "Could not write ResourceFile!", "txt_OpenText", 0x30);
			m_free_debug(txt_TextBuffer);
			txt_TextBuffer = 0;
			return 0;
		}
		fseek(fp, 0, 0);
		scan_index = txt_EntryCount - first_source_entry;
		fwrite(&scan_index, 4, 1, fp);
		fwrite(&TEXT_BANK(source_file_index).erster_eintrag, 4, 1, fp);
		fwrite(&TEXT_BANK(source_file_index).letzter_eintrag, 4, 1, fp);
		for (scan_index = first_source_entry; scan_index < txt_EntryCount; scan_index++) {
			text_offset = txt_TextTable.txt_TextEntries[scan_index] - TEXT_BANK(source_file_index).text;
			fwrite(&text_offset, 4, 1, fp);
		}
		for (scan_index = first_source_entry; scan_index < txt_EntryCount; scan_index++) {
			fwrite(text_RecordTables.txt_TextRecords[scan_index], 0x50, 1, fp);
		}
		for (scan_index = first_source_entry; scan_index < txt_EntryCount; scan_index++) {
			fwrite(&text_RecordTables.txt_EntryVariantKinds[scan_index], 1, 1, fp);
		}
		fwrite(&txt_TextBufferSize, 4, 1, fp);
		fwrite(TEXT_BANK(source_file_index).text, txt_TextBufferSize, 1, fp);
		fclose(fp);
		first_source_entry = txt_EntryCount;
		txt_TextBufferSize = 0;
		sprintf(msg, "txt_OpenText(): %s compiled!", fileName);
	}

	/* Pass 3: write the C header for the compiled resources. */
	if (writeHeader != 0) {
		strcpy(line, txt_InputPath);
		strcat(line, text_RecordTables.txt_HeaderFileName);
		fp = fopen(line, "wt");
		if (fp == 0) {
			MessageBoxA(0, "Could not write HeaderFile!", "txt_OpenText", 0x30);
			m_free_debug(txt_TextBuffer);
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
		m_free_debug(txt_TextBuffer);
		txt_TextBuffer = 0;
	}
	txt_LabelCount = label_count;
	hst_CommandlineErrorFlag = 1;
	return 1;
}

#else

/* ADDRESS: GOLDTL 0x0042bd20 */
/* ADDRESS: GOLDDETL 0x00425cb0 */
int txt_LoadTextFileDefinition(char* path)
{
	char* path_cursor;
	char* include_directive;
	char line[0xc8];
	char include_names[0x80][0x200];
	FILE* stream;
	char* closing_quote;
	char* extension;
	int include_count;
	int i;
	int directory_length;

	txt_EntryCount = 0;
	path_cursor = strrchr(path, '\\');
	if (path_cursor) {
		directory_length = path_cursor - path;
		memcpy(txt_InputPath, path, directory_length + 1);
		txt_InputPath[directory_length + 1] = 0;
	}
	else {
		txt_InputPath[0] = ""[0];
	}
	stream = fopen(path, "rt");
	include_count = 0;
	if (!stream) {
		MessageBoxA(0, "Could not open Textfiledefinition!", "Error", 0x30);
		m_free_debug(txt_TextBuffer);
		txt_TextBuffer = 0;
		return 0;
	}
	do {
		memset(line, 0, 0xc8);
		fgets(line, 0xc8, stream);
		if (!strstr(line, "//")) {
			include_directive = strstr(line, "#include");
			if (include_directive) {
				path_cursor = strchr(include_directive, '"');
				if (!path_cursor) {
					m_free_debug(txt_TextBuffer);
					txt_TextBuffer = 0;
					return 0;
				}
				path_cursor++;
				closing_quote = strchr(path_cursor, '"');
				if (!closing_quote) {
					m_free_debug(txt_TextBuffer);
					txt_TextBuffer = 0;
					return 0;
				}
				*closing_quote = 0;
				extension = strrchr(path_cursor, '.');
				*extension = 0;
				strcpy(include_names[include_count++], path_cursor);
				if (include_count > 0x80) {
					m_free_debug(txt_TextBuffer);
					txt_TextBuffer = 0;
					return 0;
				}
			}
		}
	} while (!feof(stream));
	fclose(stream);
	for (i = 0; i < include_count; i++) {
		if (!txt_loadTextFile(include_names[i])) {
			return 0;
		}
	}
	hst_CommandlineErrorFlag = 1;
	return 1;
}

/* ADDRESS: GOLDTL 0x0042bf20 */
/* ADDRESS: GOLDDETL 0x00425eb0 */
int txt_OpenText(char* definitionPath, char* writeHeader)
{
	int label_length;
	int scan_index;
	int column;
	int label_count;
	int line_number;
	int block_comment_depth;
	char* cursor;
	char* cursor_b;
	char* comment_end;
	char* directive;
	char* name_start;
	char* name_end;
	char* source_name;
	FILE* fp;
	int source_index;
	int label_end;
	int k;
	int j;
	int len;
	int offset;
	int source_count;
	int first_source_entry;
	int header_define_count;
	int entry_needs_semicolon;
	int indentation_limits[10] = {0, 0x14, 0x28, 0x3c, 0x50, 0x64, 0x78, 0x8c, 0xa0, 0xb4};
	char line[0xc8];
	char msg[0x100];
	char label_path_scratch[0x80];
	char path[0x104];
	char label_paths_by_depth[10][0xc4];
	char decimal_index_text[0x14];
	char header_define_lines[0x60][0x100];
	char included_source_paths[0x80][0x100];

	label_count = 0;
	first_source_entry = 0;
	block_comment_depth = 0;
	header_define_count = 0;
	entry_needs_semicolon = 0;
	source_count = 0;
	txt_EntryCount = 0;
	for (scan_index = 0; scan_index < 0x80; scan_index++) {
		TEXT_BANK(scan_index).text = 0;
	}

	cursor = m_alloc(sizeof(TEXT_SCRATCH_TABLE), "txt_txt_t:TextArray");
	txt_TextBuffer = cursor;
	if (cursor == 0) {
		MessageBoxA(0, "Konnte speicher nicht reservieren!", "txt_OpenText", 0x30);
		return 0;
	}
	memset(text_FullTables.txt_FullLabelNames, 0, sizeof(text_FullTables.txt_FullLabelNames));
	for (j = 0; j < (int) (sizeof(TEXT_SCRATCH_TABLE) / sizeof(int)); j++) {
		((int*) cursor)[j] = 0;
	}
	memset(text_RecordTables.txt_TextRecords, 0, sizeof(text_RecordTables.txt_TextRecords));
	memset(text_RecordTables.txt_LabelNames, 0, sizeof(text_RecordTables.txt_LabelNames));
	for (j = 0; j < txt_TEXT_ENTRY_COUNT; j++) {
		txt_TextTable.txt_TextEntries[j] = 0;
	}
	for (j = 0; j < (int) (sizeof(text_FullTables.txt_TextBanks) / sizeof(int)); j++) {
		((int*) text_FullTables.txt_TextBanks)[j] = 0;
	}
#if defined(REBREW_GOLDDETL)
	for (j = 0; j < txt_TEXT_ENTRY_COUNT; j++) {
		text_RecordTables.txt_EntryVariantKinds[j] = 0;
	}
#endif
	txt_EntryCount = 0;
	txt_TextBufferSize = 0;
	for (scan_index = 0; scan_index < txt_TEXT_ENTRY_COUNT; scan_index++) {
		text_RecordTables.txt_EntryVariantKinds[scan_index] = 0xff;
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

	fp = fopen(definitionPath, "rt");
	if (fp == 0) {
		MessageBoxA(0, "Could not open Textfiledefinition!", "Error", 0x30);
		m_free_debug(txt_TextBuffer);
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
				m_free_debug(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			name_start++;
			name_end = strchr(name_start, '"');
			if (name_end == 0) {
				m_free_debug(txt_TextBuffer);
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
				m_free_debug(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			name_start++;
			name_end = strchr(name_start, '"');
			if (name_end == 0) {
				m_free_debug(txt_TextBuffer);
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
				m_free_debug(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			name_start++;
			name_end = strchr(name_start, '"');
			if (name_end == 0) {
				m_free_debug(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			*name_end = 0;
			strcpy(included_source_paths[source_count++], name_start);
			if (source_count > 0x80) {
				m_free_debug(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
		}
	pass1_done:;
	} while (!feof(fp));
	fclose(fp);

	/* Pass 2: compile every listed text file into its binary resource. */
	for (source_index = 0; source_index < source_count; source_index++) {
		strcpy(line, txt_InputPath);
		source_name = included_source_paths[source_index];
		strcat(line, source_name);
		fp = fopen(line, "rt");
		if (fp == 0) {
			sprintf(msg, "Could not open TextFile: '%s' !", line);
			MessageBoxA(0, msg, "Error", 0x30);
			m_free_debug(txt_TextBuffer);
			txt_TextBuffer = 0;
			return 0;
		}
		line_number = 0;
		do {
			memset(line, 0, 0xc8);
			fgets(line, 0xc8, fp);
			if (strcmp(line, "") == 0) {
				break;
			}
			line_number++;
			scan_index = 0;
			if (strstr(line, "#define") != 0) {
				line[strlen(line) - 1] = 0;
				sprintf(header_define_lines[header_define_count++], "%s\n", line);
				if (header_define_count > 0x60) {
					MessageBoxA(0, "To many defines!", "Error", 0x30);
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
			for (column = scan_index; (unsigned int) scan_index < strlen(line); scan_index++, column++) {
				cursor = line + scan_index;
				switch (line[scan_index]) {
				case '\t':
					column += 4;
					continue;
				case '(':
					if (io_ParseSubstitution(cursor, label_count) == 0) {
						sprintf(msg, "Syntax error in file %s in line %i", source_name, line_number);
						MessageBoxA(0, msg, "Error in textfile", 0x30);
					}
					scan_index = strlen(line);
					break;
				case '{':
					txt_ParseRandomText(cursor);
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
						sprintf(
							msg,
							"txt_TextOpen(): nested comments found. in file %s in line %i",
							source_name,
							line_number
						);
					}
					break;
				case '_':
					if (entry_needs_semicolon != 0) {
						sprintf(
							msg,
							"Syntax error in file %s in line %i: missing ';'",
							included_source_paths[source_index],
							line_number
						);
						MessageBoxA(0, msg, "txt_OpenText", 0x30);
						m_free_debug(txt_TextBuffer);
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
					label_length = label_end - scan_index;
					strncpy(text_RecordTables.txt_LabelNames[label_count], line + scan_index, label_length);
					for (k = 0; k < 8; k++) {
						if (column <= indentation_limits[k]) {
							text_FullTables.txt_LabelDepths[label_count] = k;
							memset(label_paths_by_depth[k], 0, 0x80);
							indentation_limits[k] = column;
							memset(text_FullTables.txt_FullLabelNames[label_count], 0, 0x50);
							indentation_limits[k + 1] = column + 0xa;
							if (k == 0) {
								strncpy(label_paths_by_depth[0], line + scan_index, label_end - scan_index);
								strcpy(label_path_scratch, label_paths_by_depth[0]);
								for (j = 1; j < 8; j++) {
									indentation_limits[j] = column + j * 0xa;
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
							if (label_count > txt_TEXT_ENTRY_COUNT) {
								sprintf(msg, "Zuviele Label! Zeile:%i", line_number);
								MessageBoxA(0, msg, "txt_OpenText", 0x30);
								m_free_debug(txt_TextBuffer);
								txt_TextBuffer = 0;
								fclose(fp);
								return 0;
							}
							column = column + (label_end - scan_index) - 2;
							break;
						}
					}
					scan_index = label_end - 2;
					column = column + (label_end - scan_index) - 2;
					break;
				case '"':
					scan_index++;
					column++;
					k = strchr(line + scan_index, '"') - (line + scan_index);
					if (k < 0) {
						sprintf(msg, "Syntax error in file %s in line %i", source_name, line_number);
						MessageBoxA(0, msg, "Error in textfile", 0x30);
						break;
					}
					memset(msg, 0, sizeof(msg));
					if (k > 0xff) {
						sprintf(msg, "Line too long in file %s in line %i", source_name, line_number);
						MessageBoxA(0, msg, "Error in textfile", 0x30);
						break;
					}
					strncpy(msg, line + scan_index, k);
					cursor = strstr(msg, "/*");
					if (cursor != 0) {
						scan_index += k + 1;
						column += k + 1;
						while (cursor != 0) {
							comment_end = strstr(msg, "*/");
							if (comment_end < cursor) {
								sprintf(
									msg,
									"Syntax error in file %s in line %i: Missing '/*'",
									source_name,
									line_number
								);
								MessageBoxA(0, msg, "Error in textfile", 0x30);
								break;
							}
							if (comment_end == 0) {
								sprintf(
									msg,
									"Syntax error in file %s in line %i: Missing '*/'",
									source_name,
									line_number
								);
								MessageBoxA(0, msg, "Error in textfile", 0x30);
								break;
							}
							comment_end += 2;
							memmove(cursor, comment_end, strlen(comment_end) + 1);
							cursor = strstr(msg, "/*");
						}
						k = strlen(msg);
						cursor_b = SCRATCH_ROW(txt_EntryCount);
						if (strlen(cursor_b) + k > 0xfff) {
							sprintf(
								msg,
								"String too long in file %s in line %i",
								included_source_paths[source_index],
								line_number
							);
							m_free_debug(txt_TextBuffer);
							txt_TextBuffer = 0;
							return 0;
						}
						strncat(cursor_b, msg, k);
					}
					else {
						cursor_b = SCRATCH_ROW(txt_EntryCount);
						if (strlen(cursor_b) + k > 0xfff) {
							sprintf(
								msg,
								"String too long in file %s in line %i",
								included_source_paths[source_index],
								line_number
							);
							m_free_debug(txt_TextBuffer);
							txt_TextBuffer = 0;
							return 0;
						}
						strncat(cursor_b, line + scan_index, k);
						scan_index += k + 1;
						column += k + 1;
					}
					txt_TextBufferSize += k;
					entry_needs_semicolon = 1;
					if (line[scan_index] == ',') {
						do {
							scan_index += 2;
							k = strchr(line + scan_index, '"') - (line + scan_index);
							if (k < 0) {
								sprintf(msg, "Syntax error in file %s in line %i", source_name, line_number);
								MessageBoxA(0, msg, "Error in textfile", 0x30);
								scan_index = strlen(line);
								break;
							}
							msg[0] = '|';
							strcpy(msg + 1, line + scan_index);
							if (strlen((char*) SCRATCH_TABLE[txt_EntryCount]) + strlen(msg) > 0xfff) {
								sprintf(
									msg,
									"String too long in file %s in line %i",
									included_source_paths[source_index],
									line_number
								);
								m_free_debug(txt_TextBuffer);
								txt_TextBuffer = 0;
								return 0;
							}
							strncat(SCRATCH_ROW(txt_EntryCount), msg, strlen(msg));
							scan_index += k + 1;
							column += k + 1;
							txt_TextBufferSize += (int) strlen(msg);
						} while (line[scan_index] == ',');
					}
					scan_index--;
					column--;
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
					if (txt_EntryCount > txt_TEXT_ENTRY_COUNT) {
						MessageBoxA(0, "Zuviele Textenums!", "txt_OpenText", 0x30);
						m_free_debug(txt_TextBuffer);
						txt_TextBuffer = 0;
						fclose(fp);
						return 0;
					}
					column++;
					entry_needs_semicolon = 0;
					continue;
				default:
					break;
				}
			}
		} while (!feof(fp));
		fclose(fp);
		cursor = m_alloc(txt_TextBufferSize, "txt_txt:txt_textbuffer");
		TEXT_BANK(source_index).text = cursor;
		if (cursor == 0) {
			MessageBoxA(0, "Memory could not be allocated!", "txt_openText", 0x30);
			if (txt_TextBuffer != 0) {
				m_free_debug(txt_TextBuffer);
				txt_TextBuffer = 0;
			}
			return 0;
		}
		memset(cursor, 0, txt_TextBufferSize);
		offset = 0;
		for (scan_index = first_source_entry; scan_index < txt_EntryCount; scan_index++) {
			memcpy(TEXT_BANK(source_index).text + offset, SCRATCH_ROW(scan_index), strlen(SCRATCH_ROW(scan_index)) + 1);
			txt_TextTable.txt_TextEntries[scan_index] = TEXT_BANK(source_index).text + offset;
			offset += strlen(SCRATCH_ROW(scan_index)) + 1;
			if (offset > txt_TextBufferSize) {
				err_Inform("txt_OpenText():Zugriffsverletzung!");
			}
			len = strlen(SCRATCH_ROW(scan_index));
			for (k = 0; k < len; k++) {
				if (txt_TextTable.txt_TextEntries[scan_index][k] == '|') {
					txt_TextTable.txt_TextEntries[scan_index][k] = 0;
				}
			}
		}
		strcpy(line, txt_OutputRootDir);
		strcat(line, source_name);
		cursor_b = strrchr(line, '.');
		if (cursor_b != 0) {
			*cursor_b = 0;
		}
		strcpy(TEXT_BANK(source_index).name, source_name);
		cursor_b = strrchr(TEXT_BANK(source_index).name, '.');
		if (cursor_b != 0) {
			*cursor_b = 0;
		}
		TEXT_BANK(source_index).erster_eintrag = first_source_entry;
		TEXT_BANK(source_index).letzter_eintrag = txt_EntryCount - 1;
		strcat(line, ".res");
		fp = fopen(line, "wb");
		if (fp == 0) {
			MessageBoxA(0, "Could not write ResourceFile!", "txt_OpenText", 0x30);
			m_free_debug(txt_TextBuffer);
			txt_TextBuffer = 0;
			return 0;
		}
		fseek(fp, 0, 0);
		scan_index = txt_EntryCount - first_source_entry;
		fwrite(&scan_index, 4, 1, fp);
		fwrite(&TEXT_BANK(source_index).erster_eintrag, 4, 1, fp);
		fwrite(&TEXT_BANK(source_index).letzter_eintrag, 4, 1, fp);
		for (scan_index = first_source_entry; scan_index < txt_EntryCount; scan_index++) {
			offset = (txt_TextTable.txt_TextEntries[scan_index] - TEXT_BANK(source_index).text);
			fwrite(&offset, 4, 1, fp);
		}
		for (scan_index = first_source_entry; scan_index < txt_EntryCount; scan_index++) {
			fwrite(text_RecordTables.txt_TextRecords[scan_index], 0x50, 1, fp);
		}
		for (scan_index = first_source_entry; scan_index < txt_EntryCount; scan_index++) {
			fwrite(&text_RecordTables.txt_EntryVariantKinds[scan_index], 1, 1, fp);
		}
		fwrite(&txt_TextBufferSize, 4, 1, fp);
		fwrite(TEXT_BANK(source_index).text, txt_TextBufferSize, 1, fp);
		fclose(fp);
		first_source_entry = txt_EntryCount;
		txt_TextBufferSize = 0;
		sprintf(msg, "txt_OpenText(): %s compiled!", source_name);
	}

	/* Pass 3: write the C header for the compiled resources. */
	if (writeHeader == 0) {
		goto success;
	}
	strcpy(line, txt_InputPath);
	strcat(line, text_RecordTables.txt_HeaderFileName);
	fp = fopen(line, "wt");
	if (fp == 0) {
		MessageBoxA(0, "Could not write HeaderFile!", "txt_OpenText", 0x30);
		m_free_debug(txt_TextBuffer);
		txt_TextBuffer = 0;
		return 0;
	}
	fseek(fp, 0, 0);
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
	for (scan_index = 0; scan_index < header_define_count; scan_index++) {
		fputs(header_define_lines[scan_index], fp);
	}
	fclose(fp);

success:
	if (txt_TextBuffer != 0) {
		m_free_debug(txt_TextBuffer);
		txt_TextBuffer = 0;
	}
	txt_LabelCount = label_count;
	hst_CommandlineErrorFlag = 1;
	return 1;
}
#endif

/* ADDRESS: GOLD 0x0042e2a0 */
/* ADDRESS: GOLDTL 0x0042d5f0 */
/* ADDRESS: GOLDDETL 0x00427590 */
/* ADDRESS: GOLDDE 0x0042e2a0 */
void io_CloseText(void)
{
	int i;

	for (i = 0; i < 128; i++) {
		if (TEXT_BANK(i).text != 0) {
			m_free_debug(TEXT_BANK(i).text);
			TEXT_BANK(i).text = 0;
			memset(&TEXT_BANK(i), 0, sizeof(TEXT_BANK(i)));
		}
	}
}

/* ADDRESS: GOLD 0x0042e2e0 */
/* ADDRESS: GOLDTL 0x0042d630 */
/* ADDRESS: GOLDDETL 0x004275d0 */
/* ADDRESS: GOLDDE 0x0042e2e0 */
int io_GetTextFile(const char* name)
{
	int i;

	for (i = 0; i < 128; i++) {
		if (strcmpi(text_FullTables.txt_TextBanks[i], name) == 0 && text_FullTables.txt_TextBanks[i][0] != 0) {
			return i;
		}
	}
	return -1;
}

/* ADDRESS: GOLDDETL 0x00427610 */
/* ADDRESS: GOLDDE 0x0042e320 */
void io_FreeTextFile(int bankName)
{
	int i;
	char* text;

	i = io_GetTextFile((const char*) bankName);
	if (i == -1) {
		return;
	}
	text = TEXT_BANK(i).text;
	m_free_debug(text);
	TEXT_BANK(i).text = 0;
}

/* Reloads a text bank from its language resource file. */
/* ADDRESS: GOLD 0x0042e360 */
/* ADDRESS: GOLDTL 0x0042d6b0 */
/* ADDRESS: GOLDDETL 0x00427650 */
/* ADDRESS: GOLDDE 0x0042e360 */
int txt_ReloadTextFile(const char* name)
{
	int bank_index;
	void* stream;
	int i;
	int entry_count;
	int text_size;
	int* text_offsets;
	char path[0x100];

	bank_index = io_GetTextFile(name);
	if (bank_index == -1) {
		return 0;
	}
	sprintf(path, "textbin_%s\\%s.res", main_IniLanguage, TEXT_BANK(bank_index).name);
	stream = vfs_Tfopen(path, "rb", vfs_RootDir);
	if (stream == 0) {
		return 0;
	}
	vfs_fseek(stream, 0, 0);
	vfs_fread((char*) &entry_count, 4, 1, stream);
	vfs_fread((char*) &TEXT_BANK(bank_index).erster_eintrag, 4, 1, stream);
	vfs_fread((char*) &TEXT_BANK(bank_index).letzter_eintrag, 4, 1, stream);
	text_offsets = m_alloc(entry_count * 4, "txt_txt:txt_ReloadTextFile:PointerTable");
	vfs_fread((char*) text_offsets, entry_count * 4, 1, stream);
	for (i = 0; i < entry_count; i++) {
		vfs_fread(text_RecordTables.txt_TextRecords[TEXT_BANK(bank_index).erster_eintrag + i], 0x50, 1, stream);
	}
	for (i = 0; i < entry_count; i++) {
		vfs_fread(
			(char*) &text_RecordTables.txt_EntryVariantKinds[TEXT_BANK(bank_index).erster_eintrag + i],
			1,
			1,
			stream
		);
	}
	vfs_fread((char*) &text_size, 4, 1, stream);
	TEXT_BANK(bank_index).text = (char*) m_alloc(text_size, "txt_txt:txt_ReloadTextFile:Pointer");
	vfs_fread(TEXT_BANK(bank_index).text, text_size, 1, stream);
	i = 0;
	if (entry_count > 0) {
		char** entry_pointer;
		char* text_base;

		entry_pointer = &txt_TextTable.txt_TextEntries[TEXT_BANK(bank_index).erster_eintrag];
		text_base = TEXT_BANK(bank_index).text;
		do {
			*entry_pointer++ = text_base + text_offsets[i];
			i++;
		} while (i < entry_count);
	}
	vfs_fclose(stream);
	m_free_debug(text_offsets);
	return 1;
}

/* Load one resource into the first free bank slot. */
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0042d880 */
/* ADDRESS: GOLDDETL 0x00427820 */
unsigned int txt_loadTextFile(char* name)
{
	register int bank_index;
	int entry_count;
	int text_size;
	int* offset_table;
	int* last_entry;
	char path[0x104];
	char msg[0x100];
	char* name_slot;
	int* first_entry;
	void* stream;
	int entry_index;
	const char* name_cursor;
	char name_byte;
	char** entry_pointer;
	char* text_base;
	int offset_count;

	bank_index = 0;
	entry_index = 0;
	entry_count = entry_index;
	text_size = entry_index;
	name_slot = TEXT_BANK(0).name;
	while (1) {
		if (*name_slot == 0) {
			break;
		}
		name_slot += sizeof(TEXT_BANK_ENTRY);
		bank_index++;
		if ((int) name_slot >= (int) text_FullTables.txt_TextBanks + (int) sizeof(text_FullTables.txt_TextBanks)) {
			return 0;
		}
	}
	if (bank_index >= 0x80) {
		return 0;
	}
	{
		sprintf(path, "textbin_%s\\%s.res", main_IniLanguage, name);
		stream = vfs_Tfopen(path, "rb", vfs_RootDir);
		if (!stream) {
			sprintf(msg, "Could not open textfile:%s", path);
			err_Inform(msg);
			return 0;
		}
		vfs_fseek(stream, 0, 0);
		name_cursor = name;
		name_slot = TEXT_BANK(bank_index).name;
		do {
			name_byte = *name_cursor;
			name_slot[name_cursor - name] = name_byte;
			name_cursor++;
		} while (name_byte);
		vfs_fread((char*) &entry_count, 4, 1, stream);
		first_entry = &TEXT_BANK(bank_index).erster_eintrag;
		vfs_fread((char*) first_entry, 4, 1, stream);
		last_entry = &TEXT_BANK(bank_index).letzter_eintrag;
		vfs_fread((char*) last_entry, 4, 1, stream);
		offset_table = m_alloc(entry_count * 4, "txt_txt:txt_loadTextFile:PointerTable");
		vfs_fread((char*) offset_table, 4, entry_count, stream);
		for (entry_index = 0; entry_index < entry_count; entry_index++) {
			vfs_fread((char*) &text_RecordTables.txt_TextRecords[*first_entry + entry_index], 0x50, 1, stream);
		}
		for (entry_index = 0; entry_index < entry_count; entry_index++) {
			vfs_fread((char*) &text_RecordTables.txt_EntryVariantKinds[*first_entry + entry_index], 1, 1, stream);
		}
		vfs_fread((char*) &text_size, 4, 1, stream);
		TEXT_BANK(bank_index).text = m_alloc(text_size, "txt_txt:txt_loadTextFile:Pointer");
		vfs_fread(TEXT_BANK(bank_index).text, text_size, 1, stream);
		offset_count = entry_count;
		entry_index = 0;
		if (offset_count > 0) {
			entry_pointer = txt_TextTable.txt_TextEntries + *first_entry;
			text_base = TEXT_BANK(bank_index).text;
			for (; offset_count > entry_index; entry_index++) {
				*entry_pointer = offset_table[entry_index] + text_base;
				entry_pointer++;
			}
		}
		if (*last_entry > txt_EntryCount + 1) {
			txt_EntryCount = *last_entry + 1;
		}
		vfs_fclose(stream);
		m_free_debug(offset_table);
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0042dac0 */
int txt_SaveTextFile(int bank_index)
{
	char path[0x104];
	FILE* stream;
	int entry_index;
	int text_offset;
	int* first_entry;
	int* last_entry;

	sprintf(
		path,
		"%s\\german\\textbin_%s\\%s.res",
		txt_InputPath,
		main_IniLanguage,
		text_FullTables.txt_TextBanks[bank_index]
	);
	stream = fopen(path, "wb");
	if (stream == 0) {
		MessageBoxA(0, "Could not write ResourceFile!", "txt_SaveTextFile", 0x30);
		m_free_debug(txt_TextBuffer);
		txt_TextBuffer = 0;
		return 0;
	}
	fseek(stream, 0, 0);
	first_entry = &TEXT_BANK(bank_index).erster_eintrag;
	last_entry = &TEXT_BANK(bank_index).letzter_eintrag;
	entry_index = *last_entry - *first_entry + 1;
	fwrite(&entry_index, 4, 1, stream);
	fwrite(first_entry, 4, 1, stream);
	fwrite(last_entry, 4, 1, stream);
	for (entry_index = *first_entry; entry_index < *last_entry + 1; entry_index++) {
		text_offset = txt_TextTable.txt_TextEntries[entry_index] - TEXT_BANK(bank_index).text;
		fwrite(&text_offset, 4, 1, stream);
	}
	for (entry_index = *first_entry; entry_index < *last_entry + 1; entry_index++) {
		fwrite(text_RecordTables.txt_TextRecords[entry_index], 0x50, 1, stream);
	}
	for (entry_index = *first_entry; entry_index < *last_entry + 1; entry_index++) {
		fwrite(text_RecordTables.txt_EntryVariantKinds + entry_index, 1, 1, stream);
	}

	fwrite(&TEXT_BANK(bank_index).textgroesse, 4, 1, stream);
	fwrite(TEXT_BANK(bank_index).text, TEXT_BANK(bank_index).textgroesse, 1, stream);
	fclose(stream);
	return 1;
}
#else

/* ADDRESS: GOLD 0x0042e530 */
/* ADDRESS: GOLDDE 0x0042e530 */
int txt_LoadTextPointerTable(const char* name)
{
	register int bank_index;
	int entry_count;
	int text_size;
	int* offset_table;
	int* last_entry;
	char path[0x104];
	char msg[0x100];
	char* name_slot;
	int* first_entry;
	void* stream;
	int entry_index;
	const char* name_cursor;
	char name_byte;
	char** entry_pointer;
	char* text_base;
	int offset_count;

	bank_index = 0;
	entry_index = 0;
	entry_count = entry_index;
	text_size = entry_index;
	name_slot = TEXT_BANK(0).name;
	while (1) {
		if (*name_slot == 0) {
			break;
		}
		name_slot += sizeof(TEXT_BANK_ENTRY);
		bank_index++;
		if ((int) name_slot >= (int) text_FullTables.txt_TextBanks + (int) sizeof(text_FullTables.txt_TextBanks)) {
			return 0;
		}
	}
	if (bank_index >= 0x80) {
		return 0;
	}
	{
		sprintf(path, "textbin_%s\\%s.res", main_IniLanguage, name);
		stream = vfs_Tfopen(path, "rb", vfs_RootDir);
		if (!stream) {
			sprintf(msg, "Could not open textfile:%s", path);
			err_Inform(msg);
			return 0;
		}
		vfs_fseek(stream, 0, 0);
		name_cursor = name;
		name_slot = TEXT_BANK(bank_index).name;
		do {
			name_byte = *name_cursor;
			name_slot[name_cursor - name] = name_byte;
			name_cursor++;
		} while (name_byte);
		vfs_fread((char*) &entry_count, 4, 1, stream);
		first_entry = &TEXT_BANK(bank_index).erster_eintrag;
		vfs_fread((char*) first_entry, 4, 1, stream);
		last_entry = &TEXT_BANK(bank_index).letzter_eintrag;
		vfs_fread((char*) last_entry, 4, 1, stream);
		offset_table = m_alloc(entry_count * 4, "txt_txt:txt_loadTextFile:PointerTable");
		vfs_fread((char*) offset_table, 4, entry_count, stream);
		for (entry_index = 0; entry_index < entry_count; entry_index++) {
			vfs_fread((char*) &text_RecordTables.txt_TextRecords[*first_entry + entry_index], 0x50, 1, stream);
		}
		for (entry_index = 0; entry_index < entry_count; entry_index++) {
			vfs_fread((char*) &text_RecordTables.txt_EntryVariantKinds[*first_entry + entry_index], 1, 1, stream);
		}
		vfs_fread((char*) &text_size, 4, 1, stream);
		TEXT_BANK(bank_index).text = m_alloc(text_size, "txt_txt:txt_loadTextFile:Pointer");
		vfs_fread(TEXT_BANK(bank_index).text, text_size, 1, stream);
		offset_count = entry_count;
		entry_index = 0;
		if (offset_count > 0) {
			entry_pointer = txt_TextTable.txt_TextEntries + *first_entry;
			text_base = TEXT_BANK(bank_index).text;
			for (; offset_count > entry_index; entry_index++) {
				*entry_pointer = offset_table[entry_index] + text_base;
				entry_pointer++;
			}
		}
		if (*last_entry > txt_EntryCount + 1) {
			txt_EntryCount = *last_entry + 1;
		}
		vfs_fclose(stream);
		m_free_debug(offset_table);
		return 1;
	}
	return 0;
}
#endif

#if defined(REBREW_GOLD)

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
		e += sizeof(text_RecordTables.txt_TextRecords[0]);
		i++;
	} while ((int) e < (int) text_RecordTables.txt_TextRecords + (int) sizeof(text_RecordTables.txt_TextRecords));
	return -1;
}
#else

/* ADDRESS: GOLDTL 0x0042dc90 */
/* ADDRESS: GOLDDETL 0x00427a60 */
int txt_FindEntryIndex(const char* name)
{
	int i;

	for (i = 0; i < txt_TEXT_ENTRY_COUNT; i++) {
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
