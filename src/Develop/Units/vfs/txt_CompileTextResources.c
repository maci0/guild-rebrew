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

extern char txt_ResourceOutputDir[0x100];
extern char txt_TextSourceDir[0x100];
extern char txt_HeaderFileName[0x100];
extern char txt_TextRecords[][0x50];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/txt_text_entries.h"
extern char str_empty[];
extern int txt_LabelCount;
#include "Develop/Units/vfs/vfs.h"
#include "txt_text_buffer.h"

char* m_alloc(int size, char* tag);
void m_FreeTracked(void* p);
void ReportMessage(char* msg);

char* fgets(char* buf, int n, FILE* f);

int fputs(char* s, FILE* f);
char* strncat(char* dst, char* src, int n);

char* _itoa(int value, char* buf, int radix);

/* The scratch buffer holds 0x4800 texts of 0x1000 bytes each. */
#define TEXT_TABLE ((char (*)[0x4800][0x1000]) txt_TextBuffer)
#define ENTRY_TEXT ((char*) ((int) txt_TextBuffer + (txt_EntryCount << 12)))

#define BANK(i) ((TextBank_42bf20*) txt_TextBanks)[i]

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
	memset(txt_FullLabelNames, 0, 0x168000);
	memset(txt_TextBuffer, 0, 0x4800000);
	memset(txt_TextRecords, 0, 0x168000);
	memset(txt_LabelNames, 0, 0x168000);
	memset(txt_TextEntries, 0, 0x12000);
	memset(txt_TextBanks, 0, 0x3a00);
	memset(txt_EntryVariantKinds, 0, 0x12000);
	txt_EntryCount = 0;
	txt_TextBufferSize = 0;
	for (scan_index = 0; scan_index < 0x4800; scan_index++) {
		txt_EntryVariantKinds[scan_index] = 0xff;
	}

	p = strrchr(definitionPath, '\\');
	if (p != 0) {
		memset(txt_ResourceOutputDir, 0, 0x100);
		memset(path, 0, 0x104);
		memcpy(path, definitionPath, p - definitionPath + 1);
		strcpy(txt_TextSourceDir, path);
		strcat(txt_TextSourceDir, "text\\");
		strcpy(txt_ResourceOutputDir, definitionPath);
		p = strrchr(txt_ResourceOutputDir, '\\');
		if (p != 0) {
			*p = 0;
		}
		p = strrchr(txt_ResourceOutputDir, '\\');
		if (p != 0) {
			*p = 0;
		}
		sprintf(path, "%s\\resources\\textbin_%s\\", main_IniLanguage);
		strcpy(txt_ResourceOutputDir, path);
	}
	else {
		strcpy(txt_TextSourceDir, "text\\");
		strcpy(txt_ResourceOutputDir, "\\project\\DieGilde\\gfx\\textbin\\");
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
			strcpy(txt_ResourceOutputDir, start);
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
			strcpy(txt_HeaderFileName, start);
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
		strcpy(line, txt_TextSourceDir);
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
			if (strcmp(line, str_empty) == 0) {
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
					txt_LabelEntryIndices[label_count] = txt_EntryCount;
					label_end = scan_index;
					if (txt_EntryCount == 0x71b) {
						label_end = scan_index;
					}
					while ((unsigned int) label_end < strlen(line) && line[label_end] != 0xa &&
						   line[label_end] != 0x20 && line[label_end] != 9) {
						label_end++;
					}
					memset(txt_LabelNames[label_count], 0, 0x50);
					strncpy(txt_LabelNames[label_count], line + scan_index, label_end - scan_index);
					for (k = 0; k < 8; k++) {
						if ((int) column_or_offset <= indentation_limits[k]) {
							txt_LabelDepths[label_count] = k;
							memset(label_paths_by_depth[k], 0, 0x80);
							indentation_limits[k] = column_or_offset;
							memset(txt_FullLabelNames[label_count], 0, 0x50);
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
							strcpy(txt_FullLabelNames[label_count], label_paths_by_depth[k]);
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
					strcpy(txt_TextRecords[txt_EntryCount], txt_FullLabelNames[label_count - 1]);
					strcat(txt_TextRecords[txt_EntryCount], "+");
					_itoa(txt_EntryCount - txt_LabelEntryIndices[label_count - 1], decimal_index_text, 10);
					strcat(txt_TextRecords[txt_EntryCount], decimal_index_text);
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
			txt_TextEntries[scan_index] = BANK(source_file_index).text + text_offset;
			text_offset += strlen((*TEXT_TABLE)[scan_index]) + 1;
			if (text_offset > txt_TextBufferSize) {
				ReportMessage("txt_OpenText():Zugriffsverletzung!");
			}
			text_length = strlen((*TEXT_TABLE)[scan_index]);
			for (k = 0; k < text_length; k++) {
				if (txt_TextEntries[scan_index][k] == '|') {
					txt_TextEntries[scan_index][k] = 0;
				}
			}
		}
		strcpy(line, txt_ResourceOutputDir);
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
			text_offset = txt_TextEntries[scan_index] - BANK(source_file_index).text;
			fwrite(&text_offset, 4, 1, fp);
		}
		for (scan_index = first_source_entry; scan_index < txt_EntryCount; scan_index++) {
			fwrite(txt_TextRecords[scan_index], 0x50, 1, fp);
		}
		for (scan_index = first_source_entry; scan_index < txt_EntryCount; scan_index++) {
			fwrite(&txt_EntryVariantKinds[scan_index], 1, 1, fp);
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
		{
			for (scan_index = 0; scan_index < label_count; scan_index++) {
				memset(line, 0, 0xc8);
				strcpy(line, "#define ");
				strcat(line, txt_FullLabelNames[scan_index]);
				strcat(line, "  ");
				_itoa(txt_LabelEntryIndices[scan_index], decimal_index_text, 10);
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
