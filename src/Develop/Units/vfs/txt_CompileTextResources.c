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
int txt_ParseTextVariants(char* text, int index);
void txt_ParseRandomText(char* s);

char* fgets(char* buf, int n, FILE* f);

int fputs(char* s, FILE* f);
char* strncat(char* dst, char* src, int n);

/* Native Gold text storage and helper entry views; no storage allocated here. */
#define txt_ResourceOutputDir ((char*) 0xfe7c40)
#define txt_TextSourceDir ((char*) 0xfe7d40)
#define txt_HeaderFileName ((char*) 0x12c9e80)
#define txt_LabelNameTail ((char*) 0x12c9f50)
#define txt_TextRecords ((char (*)[0x50]) 0xfe7e40)
#define txt_LabelNames ((char (*)[0x50]) 0x1161e80)
#define txt_FullLabelNames ((char (*)[0x50]) 0x12c9fa0)
#define txt_LabelEntryIndices ((int*) 0x144c1e0)
#define txt_FullLabelNameTail ((int*) 0x144c1dc)
#define txt_LabelDepths ((unsigned char*) 0x14359c0)
#define txt_LabelCount (*(int*) 0x6333bc)
#define txt_TextBufferSize (*(int*) 0x6333c4)
#define txt_EntryVariantKinds ((int*) 0x114fe60)
#define hst_CommandlineErrorFlag (*(int*) 0xfe7c20)
#define txt_EntryCount (*(int*) 0x6333b8)
#define txt_TextBuffer (*(char**) 0x6333c0)
#define txt_TextBanks ((char (*)[0x74]) 0x1431fc0)
#define txt_ParseTextVariants ((int (*)(char*, int)) 0x42c4b0)
#define txt_ParseRandomText ((void (*)(char*)) 0x42c950)
#define itoa ((char* (*)(int, char*, int) ) 0x5e5814)

/* Reads the stdio EOF flag at FILE+0xc. */
#define STREAM_FLAG(f) (*(int*) ((char*) (f) + 0xc))

#define BANK(i) ((TextBank_42bf20*) txt_TextBanks)[i]

/* Inferred name: compiles text definitions, resources and their C header. */
int txt_CompileTextResources(char* definitionPath, char* writeHeader)
{
	int scan_index;
	int column_or_offset;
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
	int label_end_or_pending_text;
	int label_table_byte_offset;
	int indentation_limits[10];
	char line[0xc8];
	char msg[0x100];
	char path[0x104];
	char label_path_scratch[0x80];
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
	label_end_or_pending_text = 0;
	source_file_count = 0;
	txt_EntryCount = 0;
	scan_index = 0x80;
	p = (char*) txt_TextBanks + 0x68;
	do {
		*(int*) p = 0;
		p += 0x74;
	} while ((int) p < (int) txt_TextBanks + 0x3a68);

	p = m_alloc(0x4800000, "txt_txt_t:TextArray");
	txt_TextBuffer = p;
	if (p == 0) {
		MessageBoxA((HWND) 0, "Konnte speicher nicht reservieren!", "txt_OpenText", 0x30);
		return 0;
	}
	memset(txt_FullLabelNames, 0, 0x168000);
	memset(p, 0, 0x4800000);
	memset(txt_TextRecords, 0, 0x168000);
	memset(txt_LabelNames, 0, 0x168000);
	memset(txt_TextEntries, 0, 0x12000);
	memset(txt_TextBanks, 0, 0x3a00);
	memset(txt_EntryVariantKinds, 0, 0x12000);
	for (p = (char*) txt_EntryVariantKinds; p < (char*) (txt_EntryVariantKinds + 0x4800); p += 4) {
		*(int*) p = 0xff;
	}

	txt_EntryCount = 0;
	txt_TextBufferSize = 0;
	scan_index = 0x4800;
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
		sprintf(path, "\\resources\\textbin_%s\\", main_IniLanguage);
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
			goto pass1_done;
		}
		p = strstr(line, "#outputpath");
		if (p != 0) {
			p = strchr(p, '"');
			if (p == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			p++;
			q = strchr(p, '"');
			if (q == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			*q = 0;
			strcpy(txt_ResourceOutputDir, p);
		}
		p = strstr(line, "#headerfile");
		if (p != 0) {
			p = strchr(p, '"');
			if (p == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			p++;
			q = strchr(p, '"');
			if (q == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			*q = 0;
			strcpy(txt_HeaderFileName, p);
		}
		p = strstr(line, "#include");
		if (p != 0) {
			p = strchr(p, '"');
			if (p == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			p++;
			q = strchr(p, '"');
			if (q == 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
			*q = 0;
			strcpy(included_source_paths[source_file_count++], p);
			if (source_file_count > 0x80) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
		}
	pass1_done:;
	} while ((STREAM_FLAG(fp) & 0x10) == 0);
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
			label_table_byte_offset = label_count * 0x50;
			for (column_or_offset = scan_index; (unsigned int) scan_index < strlen(line);
				 scan_index++, column_or_offset++) {
				p = line + scan_index;
				switch (line[scan_index]) {
				case '\t':
					column_or_offset += 4;
					continue;
				case '(':
					if (txt_ParseTextVariants(p, label_count) == 0) {
						sprintf(msg, "Syntax error in file %s in line %i", fileName, lineNo);
						MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
					}
					scan_index = strlen(line);
					break;
				case '{':
					txt_ParseRandomText(p);
					scan_index = column_or_offset + 4;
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
					if (label_end_or_pending_text != 0) {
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
					label_end_or_pending_text = scan_index;
					while ((unsigned int) label_end_or_pending_text < strlen(line) &&
						   line[label_end_or_pending_text] != 0xa && line[label_end_or_pending_text] != 0x20 &&
						   line[label_end_or_pending_text] != 9) {
						label_end_or_pending_text++;
					}
					memset((char*) txt_LabelNames + label_table_byte_offset, 0, 0x50);
					strncpy(
						(char*) txt_LabelNames + label_table_byte_offset,
						line + scan_index,
						label_end_or_pending_text - scan_index
					);
					for (k = 0; k < 8; k++) {
						if (column_or_offset <= indentation_limits[k]) {
							txt_LabelDepths[label_count] = k;
							memset(label_paths_by_depth[k], 0, 0x80);
							indentation_limits[k] = column_or_offset;
							indentation_limits[k + 1] = column_or_offset + 0xa;
							memset((char*) txt_FullLabelNames + label_table_byte_offset, 0, 0x50);
							if (k == 0) {
								strncpy(
									label_paths_by_depth[0],
									line + scan_index,
									label_end_or_pending_text - scan_index
								);
								strcpy(label_path_scratch, label_paths_by_depth[0]);
								for (q = (char*) 1; (int) q < 8; q++) {
									indentation_limits[(int) q] = column_or_offset + (int) q * 0xa;
								}
								k = 0;
							}
							else {
								strcpy(label_paths_by_depth[k], label_paths_by_depth[k - 1]);
								strncat(
									label_paths_by_depth[k],
									line + scan_index,
									label_end_or_pending_text - scan_index
								);
								strcpy(label_path_scratch, label_paths_by_depth[k - 1]);
								strcat(label_path_scratch, label_paths_by_depth[k]);
							}
							strcpy((char*) txt_FullLabelNames + label_table_byte_offset, label_paths_by_depth[k]);
							label_count++;
							label_table_byte_offset += 0x50;
							if (label_count > 0x4800) {
								sprintf(msg, "Zuviele Label! Zeile:%i", lineNo);
								MessageBoxA((HWND) 0, msg, "txt_OpenText", 0x30);
								m_FreeTracked(txt_TextBuffer);
								txt_TextBuffer = 0;
								fclose(fp);
								return 0;
							}
							column_or_offset = column_or_offset + (label_end_or_pending_text - scan_index) - 2;
							break;
						}
					}
					scan_index = label_end_or_pending_text - 2;
					column_or_offset = column_or_offset + (label_end_or_pending_text - scan_index) - 2;
					label_end_or_pending_text = 0;
					break;
				case '"':
					scan_index++;
					column_or_offset++;
					p = strchr(line + scan_index, '"');
					k = (p - (line + scan_index));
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
						while (p != 0) {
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
							memmove(p, q + 2, strlen(q + 2) + 1);
							p = strstr(msg, "/*");
						}
						k = strlen(msg);
						if (strlen(&txt_TextBuffer[txt_EntryCount * 0x1000]) + k > 0xfff) {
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
						strncat(&txt_TextBuffer[txt_EntryCount * 0x1000], msg, k);
					}
					else {
						if (strlen(&txt_TextBuffer[txt_EntryCount * 0x1000]) + k > 0xfff) {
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
						strncat(&txt_TextBuffer[txt_EntryCount * 0x1000], line + scan_index, k);
						scan_index += k + 1;
						column_or_offset += k + 1;
					}
					txt_TextBufferSize += k;
					label_end_or_pending_text = 1;
					if (line[scan_index] == ',') {
						do {
							scan_index += 2;
							p = strchr(line + scan_index, '"');
							k = (p - (line + scan_index));
							if (k < 0) {
								sprintf(msg, "Syntax error in file %s in line %i", fileName, lineNo);
								MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
								scan_index = strlen(line);
								break;
							}
							msg[0] = '|';
							strcpy(msg + 1, line + scan_index);
							if (strlen(&txt_TextBuffer[txt_EntryCount * 0x4800000]) + strlen(msg) > 0xfff) {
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
							strncat(&txt_TextBuffer[txt_EntryCount * 0x1000], msg, strlen(msg));
							txt_TextBufferSize += (int) strlen(msg);
							scan_index += k + 1;
							column_or_offset += k + 1;
						} while (line[scan_index] == ',');
					}
					scan_index--;
					column_or_offset--;
					break;
				case ';':
					strcpy(
						txt_TextRecords[txt_EntryCount],
						(char*) txt_FullLabelNames + label_table_byte_offset - 0x50
					);
					strcat(txt_TextRecords[txt_EntryCount], "+");
					itoa(txt_EntryCount - txt_LabelEntryIndices[label_count - 1], decimal_index_text, 10);
					strcat(txt_TextRecords[txt_EntryCount], decimal_index_text);
					txt_TextBufferSize++;
					if (++txt_EntryCount > 0x4800) {
						MessageBoxA((HWND) 0, "Zuviele Textenums!", "txt_OpenText", 0x30);
						m_FreeTracked(txt_TextBuffer);
						txt_TextBuffer = 0;
						fclose(fp);
						return 0;
					}
					label_end_or_pending_text = 0;
					column_or_offset++;
					continue;
				default:
					break;
				}
			}
		} while ((STREAM_FLAG(fp) & 0x10) == 0);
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
		column_or_offset = 0;
		for (scan_index = first_source_entry; scan_index < txt_EntryCount; scan_index++) {
			memcpy(
				BANK(source_file_index).text + column_or_offset,
				&txt_TextBuffer[scan_index * 0x1000],
				strlen(&txt_TextBuffer[scan_index * 0x1000]) + 1
			);
			txt_TextEntries[scan_index] = BANK(source_file_index).text + column_or_offset;
			column_or_offset += (int) strlen(&txt_TextBuffer[scan_index * 0x1000]) + 1;
			if (column_or_offset > txt_TextBufferSize) {
				ReportClientMessage("txt_OpenText():Zugriffsverletzung!");
			}
			lineNo = strlen(&txt_TextBuffer[scan_index * 0x1000]);
			for (k = 0; k < lineNo; k++) {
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
			column_or_offset = (txt_TextEntries[scan_index] - BANK(source_file_index).text);
			fwrite(&column_or_offset, 4, 1, fp);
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
		txt_TextBufferSize = 0;
		sprintf(msg, "txt_OpenText(): %s compiled!", fileName);
		first_source_entry = txt_EntryCount;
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
	{
		for (scan_index = 0; scan_index < label_count; scan_index++) {
			memset(line, 0, 0xc8);
			strcpy(line, "#define ");
			strcat(line, txt_FullLabelNames[scan_index]);
			strcat(line, "  ");
			itoa(txt_LabelEntryIndices[scan_index], decimal_index_text, 10);
			strcat(line, decimal_index_text);
			strcat(line, "\n");
			fputs(line, fp);
		}
	}
	for (scan_index = 0; scan_index < header_directive_count; scan_index++) {
		fputs(header_directive_lines[scan_index], fp);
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
