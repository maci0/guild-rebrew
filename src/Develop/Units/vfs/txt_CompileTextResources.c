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
extern char g_13350d0[];
extern char txt_TextRecords[][0x50];
#include "Develop/Units/vfs/txt_text_entries.h"
extern int g_14b731c[];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_empty[];
extern int txt_LabelCount;
#include "txt_text_buffer.h"
#include "Develop/Units/vfs/vfs.h"

char* m_alloc(int size, char* tag);
void m_FreeTracked(void* p);
void ReportClientMessage(char* msg);
int txt_ParseTextVariants(char* text, int index);
void txt_ParseRandomText(char* s);

char* fgets(char* buf, int n, FILE* f);

int fputs(char* s, FILE* f);
char* strncat(char* dst, char* src, int n);

/* Native Gold text storage and helper entry views; no storage allocated here. */
#define txt_ResourceOutputDir ((char *)0xfe7c40)
#define txt_TextSourceDir ((char *)0xfe7d40)
#define txt_HeaderFileName ((char *)0x12c9e80)
#define g_13350d0 ((char *)0x12c9f50)
#define txt_TextRecords ((char (*)[0x50])0xfe7e40)
#define txt_LabelNames ((char (*)[0x50])0x1161e80)
#define txt_FullLabelNames ((char (*)[0x50])0x12c9fa0)
#define txt_LabelEntryIndices ((int *)0x144c1e0)
#define g_14b731c ((int *)0x144c1dc)
#define txt_LabelDepths ((unsigned char *)0x14359c0)
#define txt_LabelCount (*(int *)0x6333bc)
#define txt_TextBufferSize (*(int *)0x6333c4)
#define txt_EntryVariantKinds ((int *)0x114fe60)
#define hst_CommandlineErrorFlag (*(int *)0xfe7c20)
#define txt_EntryCount (*(int *)0x6333b8)
#define txt_TextBuffer (*(char **)0x6333c0)
#define txt_TextBanks ((char (*)[0x74])0x1431fc0)
#define txt_ParseTextVariants ((int (*)(char *, int))0x42c4b0)
#define txt_ParseRandomText ((void (*)(char *))0x42c950)
#define itoa ((char *(*)(int, char *, int))0x5e5814)

/* Reads the stdio EOF flag at FILE+0xc. */
#define STREAM_FLAG(f) (*(int*) ((char*) (f) + 0xc))

#define BANK(i) ((TextBank_42bf20*) txt_TextBanks)[i]

/* Inferred name: compiles text definitions, resources and their C header. */
int txt_CompileTextResources(char* definitionPath, char* writeHeader)
{
	int v10;
	int v14;
	int v18;
	int lineNo;
	int v20;
	char* p;
	char* q;
	char* r;
	char* fileName;
	FILE* fp;
	int fileIndex;
	int endPos;
	int k;
	int len;
	int offset;
	int fileCount;
	int startEntry;
	int defineCount;
	int v44;
	int starts[10];
	char line[0xc8];
	char msg[0x100];
	char path[0x104];
	char buf250[0x80];
	char rec[10][0xc4];
	char u140[0x14];
	char def[0x60][0x100];
	char inc[0x80][0x100];

	starts[0] = 0;
	starts[1] = 0x14;
	starts[2] = 0x28;
	starts[3] = 0x3c;
	starts[4] = 0x50;
	starts[5] = 0x64;
	starts[6] = 0x78;
	starts[7] = 0x8c;
	starts[8] = 0xa0;
	starts[9] = 0xb4;
	v18 = 0;
	startEntry = 0;
	v20 = 0;
	defineCount = 0;
	v44 = 0;
	fileCount = 0;
	txt_EntryCount = 0;
	v10 = 0x80;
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
	v10 = 0x4800;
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
		sprintf(path, "%s\\resources\\textbin_%s\\", "german");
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
			strcpy(inc[fileCount++], p);
			if (fileCount > 0x80) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
				return 0;
			}
		}
	pass1_done:;
	} while ((STREAM_FLAG(fp) & 0x10) == 0);
	fclose(fp);

	/* Pass 2: compile every listed text file into its binary resource. */
	for (fileIndex = 0; fileIndex < fileCount; fileIndex++) {
		strcpy(line, txt_TextSourceDir);
		fileName = inc[fileIndex];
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
			v10 = 0;
			if (strstr(line, "#define") != 0) {
				line[strlen(line) - 1] = 0;
				sprintf(def[defineCount++], "%s\n", line);
				if (defineCount > 0x60) {
					MessageBoxA((HWND) 0, "To many defines!", "Error", 0x30);
				}
				v10 = strlen(line);
			}
			if (v20 != 0) {
				if (strchr(line, '"') == 0 && strstr(line, "*/") != 0) {
					v20 = 0;
				}
				v10 = strlen(line);
			}
			while (line[v10++] == ' ') {
			}
			v10--;
			for (v14 = v10; (unsigned int) v10 < strlen(line); v10++, v14++) {
				p = line + v10;
				switch (line[v10]) {
				case '\t':
					v14 += 4;
					continue;
				case '(':
					if (txt_ParseTextVariants(p, v18) == 0) {
						sprintf(msg, "Syntax error in file %s in line %i", fileName, lineNo);
						MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
					}
					v10 = strlen(line);
					break;
				case '{':
					txt_ParseRandomText(p);
					v10 = v14 + 4;
					continue;
				case '/':
					if (line[v10 + 1] == '*') {
						v20++;
						if (strstr(line + v10 + 1, "*/") != 0) {
							v20--;
						}
					}
					v10 = strlen(line);
					break;
				case '*':
					if (line[v10 + 1] == '/') {
						v20--;
					}
					if (v20 < 0) {
						sprintf(msg, "txt_TextOpen(): nested comments found. in file %s in line %i", fileName, lineNo);
					}
					break;
				case '_':
					if (v44 != 0) {
						sprintf(msg, "Syntax error in file %s in line %i: missing ';'", inc[fileIndex], lineNo);
						MessageBoxA((HWND) 0, msg, "txt_OpenText", 0x30);
						m_FreeTracked(txt_TextBuffer);
						txt_TextBuffer = 0;
						fclose(fp);
						return 0;
					}
					txt_LabelEntryIndices[v18] = txt_EntryCount;
					endPos = v10;
					while ((unsigned int) endPos < strlen(line) && line[endPos] != 0xa && line[endPos] != 0x20 &&
						   line[endPos] != 9) {
						endPos++;
					}
					memset(txt_LabelNames[v18], 0, 0x50);
					strncpy(txt_LabelNames[v18], line + v10, endPos - v10);
					for (k = 0; k < 8; k++) {
						if (v14 <= starts[k]) {
							txt_LabelDepths[v18] = k;
							memset(rec[k], 0, 0x80);
							starts[k] = v14;
							starts[k + 1] = v14 + 0xa;
							memset(txt_FullLabelNames[v18], 0, 0x50);
							if (k == 0) {
								strncpy(rec[0], line + v10, endPos - v10);
								strcpy(buf250, rec[0]);
								for (k = 1; k < 8; k++) {
									starts[k] = v14 + k * 0xa;
								}
								k = 0;
							}
							else {
								strcpy(rec[k], rec[k - 1]);
								strncat(rec[k], line + v10, endPos - v10);
								strcpy(buf250, rec[k - 1]);
								strcat(buf250, rec[k]);
							}
							strcpy(txt_FullLabelNames[v18], rec[k]);
							v18++;
							if (v18 > 0x4800) {
								sprintf(msg, "Zuviele Label! Zeile:%i", lineNo);
								MessageBoxA((HWND) 0, msg, "txt_OpenText", 0x30);
								m_FreeTracked(txt_TextBuffer);
								txt_TextBuffer = 0;
								fclose(fp);
								return 0;
							}
							v14 = v14 + (endPos - v10) - 2;
							break;
						}
					}
					v10 = endPos - 2;
					v14 = v14 + (endPos - v10) - 2;
					break;
				case '"':
					v10++;
					v14++;
					p = strchr(line + v10, '"');
					k = (p - (line + v10));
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
					strncpy(msg, line + v10, k);
					p = strstr(msg, "/*");
					if (p != 0) {
						v10 += k + 1;
						v14 += k + 1;
						while (p != 0) {
							r = strstr(msg, "*/");
							if (r < p) {
								sprintf(msg, "Syntax error in file %s in line %i: Missing '/*'", fileName, lineNo);
								MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
								break;
							}
							if (r == 0) {
								sprintf(msg, "Syntax error in file %s in line %i: Missing '*/'", fileName, lineNo);
								MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
								break;
							}
							memmove(p, r + 2, strlen(r + 2) + 1);
							p = strstr(msg, "/*");
						}
						k = strlen(msg);
						if (strlen(&txt_TextBuffer[txt_EntryCount * 0x1000]) + k > 0xfff) {
							sprintf(msg, "String too long in file %s in line %i", inc[fileIndex], lineNo);
							m_FreeTracked(txt_TextBuffer);
							txt_TextBuffer = 0;
							return 0;
						}
						strncat(&txt_TextBuffer[txt_EntryCount * 0x1000], msg, k);
					}
					else {
						if (strlen(&txt_TextBuffer[txt_EntryCount * 0x1000]) + k > 0xfff) {
							sprintf(msg, "String too long in file %s in line %i", inc[fileIndex], lineNo);
							m_FreeTracked(txt_TextBuffer);
							txt_TextBuffer = 0;
							return 0;
						}
						strncat(&txt_TextBuffer[txt_EntryCount * 0x1000], line + v10, k);
						v10 += k + 1;
						v14 += k + 1;
					}
					txt_TextBufferSize += k;
					v44 = 1;
					if (line[v10] == ',') {
						do {
							v10 += 2;
							p = strchr(line + v10, '"');
							k = (p - (line + v10));
							if (k < 0) {
								sprintf(msg, "Syntax error in file %s in line %i", fileName, lineNo);
								MessageBoxA((HWND) 0, msg, "Error in textfile", 0x30);
								v10 = strlen(line);
								break;
							}
							msg[0] = '|';
							strcpy(msg + 1, line + v10);
							if (strlen(&txt_TextBuffer[txt_EntryCount * 0x4800000]) + strlen(msg) > 0xfff) {
								sprintf(msg, "String too long in file %s in line %i", inc[fileIndex], lineNo);
								m_FreeTracked(txt_TextBuffer);
								txt_TextBuffer = 0;
								return 0;
							}
							strncat(&txt_TextBuffer[txt_EntryCount * 0x1000], msg, strlen(msg));
							txt_TextBufferSize += (int) strlen(msg);
							v10 += k + 1;
							v14 += k + 1;
						} while (line[v10] == ',');
					}
					v10--;
					v14--;
					break;
				case ';':
					strcpy(txt_TextRecords[txt_EntryCount], txt_FullLabelNames[v18 - 1]);
					strcat(txt_TextRecords[txt_EntryCount], "+");
					itoa(txt_EntryCount - txt_LabelEntryIndices[v18 - 1], u140, 10);
					strcat(txt_TextRecords[txt_EntryCount], u140);
					txt_TextBufferSize = txt_TextBufferSize + 1;
					txt_EntryCount = txt_EntryCount + 1;
					if (txt_EntryCount > 0x4800) {
						MessageBoxA((HWND) 0, "Zuviele Textenums!", "txt_OpenText", 0x30);
						m_FreeTracked(txt_TextBuffer);
						txt_TextBuffer = 0;
						fclose(fp);
						return 0;
					}
					v44 = 0;
					v14++;
					continue;
				default:
					break;
				}
			}
		} while ((STREAM_FLAG(fp) & 0x10) == 0);
		fclose(fp);
		p = m_alloc(txt_TextBufferSize, "txt_txt:txt_textbuffer");
		BANK(fileIndex).text = p;
		if (p == 0) {
			MessageBoxA((HWND) 0, "Memory could not be allocated!", "txt_openText", 0x30);
			if (txt_TextBuffer != 0) {
				m_FreeTracked(txt_TextBuffer);
				txt_TextBuffer = 0;
			}
			return 0;
		}
		memset(p, 0, txt_TextBufferSize);
		offset = 0;
		v10 = startEntry;
		if (startEntry < txt_EntryCount) {
			do {
				memcpy(
					BANK(fileIndex).text + offset,
					&txt_TextBuffer[v10 * 0x1000],
					strlen(&txt_TextBuffer[v10 * 0x1000]) + 1
				);
				txt_TextEntries[v10] = BANK(fileIndex).text + offset;
				offset += (int) strlen(&txt_TextBuffer[v10 * 0x1000]) + 1;
				if (offset > txt_TextBufferSize) {
					ReportClientMessage("txt_OpenText():Zugriffsverletzung!");
				}
				len = strlen(&txt_TextBuffer[v10 * 0x1000]);
				k = 0;
				if (len > 0) {
					do {
						if (txt_TextEntries[v10][k] == '|') {
							txt_TextEntries[v10][k] = 0;
						}
						k++;
					} while (k < len);
				}
				v10++;
			} while (v10 < txt_EntryCount);
		}
		strcpy(line, txt_ResourceOutputDir);
		strcat(line, fileName);
		q = strrchr(line, '.');
		if (q != 0) {
			*q = 0;
		}
		strcpy(BANK(fileIndex).name, fileName);
		q = strrchr(BANK(fileIndex).name, '.');
		if (q != 0) {
			*q = 0;
		}
		BANK(fileIndex).first = startEntry;
		BANK(fileIndex).count = txt_EntryCount - 1;
		strcat(line, ".res");
		fp = (FILE*) fopen(line, "wb");
		if (fp == 0) {
			MessageBoxA((HWND) 0, "Could not write ResourceFile!", "txt_OpenText", 0x30);
			m_FreeTracked(txt_TextBuffer);
			txt_TextBuffer = 0;
			return 0;
		}
		fseek(fp, 0, 0);
		v10 = txt_EntryCount - startEntry;
		fwrite(&v10, 4, 1, fp);
		fwrite(&BANK(fileIndex).first, 4, 1, fp);
		fwrite(&BANK(fileIndex).count, 4, 1, fp);
		if (startEntry < txt_EntryCount) {
			do {
				k = (txt_TextEntries[v10] - BANK(fileIndex).text);
				fwrite(&k, 4, 1, fp);
				v10++;
			} while (v10 < txt_EntryCount);
		}
		if (startEntry < txt_EntryCount) {
			v10 = startEntry;
			do {
				fwrite(txt_TextRecords[v10], 0x50, 1, fp);
				v10++;
			} while (v10 < txt_EntryCount);
		}
		if (startEntry < txt_EntryCount) {
			v10 = startEntry;
			do {
				fwrite(&txt_EntryVariantKinds[v10], 1, 1, fp);
				v10++;
			} while (v10 < txt_EntryCount);
		}
		fwrite((int*) 0x6333c4, 4, 1, fp);
		fwrite(BANK(fileIndex).text, txt_TextBufferSize, 1, fp);
		fclose(fp);
		txt_TextBufferSize = 0;
		sprintf(msg, "txt_OpenText(): %s compiled!", fileName);
		startEntry = txt_EntryCount;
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
	if (v18 > 0) {
		for (v10 = 0; v10 < v18; v10++) {
			memset(line, 0, 0xc8);
			strcpy(line, "#define ");
			strcat(line, txt_FullLabelNames[v10]);
			strcat(line, "  ");
			itoa(txt_LabelEntryIndices[v10], u140, 10);
			strcat(line, u140);
			strcat(line, "\n");
			fputs(line, fp);
		}
	}
	for (v10 = 0; v10 < defineCount; v10++) {
		fputs(def[v10], fp);
	}
	fclose(fp);

success:
	if (txt_TextBuffer != 0) {
		m_FreeTracked(txt_TextBuffer);
		txt_TextBuffer = 0;
	}
	txt_LabelCount = v18;
	hst_CommandlineErrorFlag = 1;
	return 1;
}
