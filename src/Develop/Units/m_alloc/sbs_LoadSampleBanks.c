#include "Develop/Units/Msx/sbs_set_record.h"
#pragma optimize("y", off)

#include "Develop/DieGildeAddOn/game/game_data.h"

void* __cdecl fopen(char*, char*);
int __cdecl fscanf(void*, char*, ...);
int __cdecl fclose(void*);
char* __cdecl strstr(char*, char*);
char* __cdecl strncpy(char*, char*, unsigned int);
int __cdecl strcmp(char*, char*);
char* __cdecl strcpy(char*, char*);
char* __cdecl strcat(char*, char*);
unsigned int __cdecl strlen(char*);
void* __cdecl memset(void*, int, unsigned int);
void* __cdecl m_alloc(unsigned int, char*);
int __cdecl sbs_GetFileSize(char*);

/* ADDRESS: GOLDTL 0x00424de0 */
int __cdecl sbs_LoadSampleBanks(char* sampleListPath, char* languageSuffix)
{
	void* fp;
	char buf[0x100];
	int result;
	void* tail;
	SBS_SET_RECORD* prev;
	void* node;
	void* hdr;
	char* p;
	char* s;
	char* d;
	int fn;

	tail = 0;
	result = 0;
	if (sbs_BankManager != 0) {
		goto fail;
	}
	fp = fopen(sampleListPath, "rt");
	if (fp == 0) {
		goto fail;
	}
	sbs_BankManager = m_alloc(0x40, "sbs_Load");

	if (sbs_BankManager == 0) {
		result = -1;
		goto done;
	}
	fn = 0x40;
	__asm {
		mov edi, sbs_BankManager
		mov ebx, fn
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L49
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L49:
		add ecx, ebx
		rep stosb
	}
	if (fscanf(fp, "%s", sbs_BankManager) == -1) {
		result = -1;
		goto after_banks;
	}
	p = sbs_BankManager;
	for (;;) {
		p = strstr(p, "~");
		if (p == 0) {
			break;
		}
		*p = 0x20;
		p++;
	}
	for (;;) {
		if (fscanf(fp, "%s", buf) == -1) {
			result = -1;
			goto after_banks;
		}
		if (strcmp(buf, "{EndOfSamples}") == 0) {
			break;
		}
		node = m_alloc(0x108, "sbs_Load");
		if (tail != 0) {
			*(void**) ((char*) tail + 0x104) = node;
		} else {
			*(void**) (sbs_BankManager + 0x38) = node;
		}
		tail = node;
		if (node == 0) {
			result = -1;
			goto done;
		}
		fn = 0x108;
		__asm {
			mov edi, node
			mov ebx, fn
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L77
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L77:
			add ecx, ebx
			rep stosb
		}
		for (p = strstr(buf, "~"); p != 0; p = strstr(p + 1, "~")) {
			*p = 0x20;
		}
		strncpy(node, buf, 0x100);
		p = strstr(buf, "%lang");
		if (p != 0) {
			*p = 0;
			strcat(buf, languageSuffix);
			strcat(buf, (char*) node + (p - buf) + 5);
		}
		*(int*) ((char*) node + 0x100) = sbs_GetFileSize(buf);
	}
after_banks:
	if (result != 0) {
		goto done;
	}
	prev = 0;
	for (;;) {
		tail = 0;
		if (fscanf(fp, "%s", buf) == -1) {
			result = -1;
			goto done;
		}
		if (strcmp(buf, "{EndOfSampleBank}") == 0) {
			break;
		}
		node = m_alloc(0x40, "sbs_Load");
		if (prev != 0) {
			prev->f_3c.vp = node;
		} else {
			*(void**) (sbs_BankManager + 0x3c) = node;
		}
		hdr = node;
		if (hdr == 0) {
			result = -1;
			goto done;
		}
		fn = 0x40;
		__asm {
			mov edi, hdr
			mov ebx, fn
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L116
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L116:
			add ecx, ebx
			rep stosb
		}
		for (p = strstr(buf, "~"); p != 0; p = strstr(p + 1, "~")) {
			*p = 0x20;
		}
		strncpy(hdr, buf, 0x32);
		for (;;) {
			if (fscanf(fp, "%s", buf) == -1) {
				result = -1;
				goto done;
			}
			if (strcmp(buf, "{EndOfVariation}") == 0) {
				break;
			}
			node = m_alloc(0x108, "sbs_Load");
			if (tail == 0) {
				*(void**) ((char*) hdr + 0x38) = node;
			} else {
				*(void**) ((char*) tail + 0x104) = node;
			}
			tail = node;
			if (node == 0) {
				result = -1;
				goto done;
			}
			fn = 0x108;
			__asm {
				mov edi, node
				mov ebx, fn
				xor eax, eax
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short L141
				rep stosb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep stosd
			L141:
				add ecx, ebx
				rep stosb
			}
			for (p = strstr(buf, "~"); p != 0; p = strstr(p + 1, "~")) {
				*p = 0x20;
			}
			strncpy(node, buf, 0x100);
			p = strstr(buf, "%lang");
			if (p != 0) {
				*p = 0;
				strcat(buf, languageSuffix);
				strcat(buf, (char*) node + (p - buf) + 5);
			}
			*(int*) ((char*) node + 0x100) = sbs_GetFileSize(buf);
			if (*(int*) ((char*) node + 0x100) != 0) {
				*(int*) (sbs_BankManager + 0x34) += *(int*) ((char*) node + 0x100);
				*(int*) ((char*) hdr + 0x34) += *(int*) ((char*) node + 0x100);
			}
		}
		prev = hdr;
	}
done:
	fclose(fp);
	return result;
fail:
	return -1;
}
