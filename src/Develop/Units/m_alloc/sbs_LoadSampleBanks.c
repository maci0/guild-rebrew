#include "Develop/Units/Msx/sbs_set_record.h"
#pragma optimize("y", off)

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>
int sbs_GetFileSize(char*);

/* ADDRESS: GOLDTL 0x00424de0 */
int sbs_LoadSampleBanks(char* sampleListPath, char* languageSuffix)
{
	void* list_file;
	char token_buffer[0x100];
	int result;
	void* last_sample;
	SBS_SET_RECORD* last_set;
	void* new_record;
	void* sample_set;
	char* token_cursor;
	int zero_byte_count;

	last_sample = 0;
	result = 0;
	if (sbs_BankManager != 0) {
		goto fail;
	}
	list_file = fopen(sampleListPath, "rt");
	if (list_file == 0) {
		goto fail;
	}
	sbs_BankManager = m_alloc(0x40, "sbs_Load");

	if (sbs_BankManager == 0) {
		result = -1;
		goto done;
	}
	zero_byte_count = 0x40;
	__asm {
		mov edi, sbs_BankManager
		mov ebx, zero_byte_count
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
	if (fscanf(list_file, "%s", sbs_BankManager) == -1)
	{
		result = -1;
		goto after_banks;
	}
	token_cursor = sbs_BankManager;
	for (;;) {
		token_cursor = strstr(token_cursor, "~");
		if (token_cursor == 0) {
			break;
		}
		*token_cursor = 0x20;
		token_cursor++;
	}
	for (;;) {
		if (fscanf(list_file, "%s", token_buffer) == -1) {
			result = -1;
			goto after_banks;
		}
		if (strcmp(token_buffer, "{EndOfSamples}") == 0) {
			break;
		}
		new_record = m_alloc(0x108, "sbs_Load");
		if (last_sample != 0) {
			*(void**) ((char*) last_sample + 0x104) = new_record;
		}
		else {
			*(void**) (sbs_BankManager + 0x38) = new_record;
		}
		last_sample = new_record;
		if (new_record == 0) {
			result = -1;
			goto done;
		}
		zero_byte_count = 0x108;
		__asm {
			mov edi, new_record
			mov ebx, zero_byte_count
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
		for (token_cursor = strstr(token_buffer, "~"); token_cursor != 0; token_cursor = strstr(token_cursor + 1, "~"))
		{
			*token_cursor = 0x20;
		}
		strncpy(new_record, token_buffer, 0x100);
		token_cursor = strstr(token_buffer, "%lang");
		if (token_cursor != 0) {
			*token_cursor = 0;
			strcat(token_buffer, languageSuffix);
			strcat(token_buffer, (char*) new_record + (token_cursor - token_buffer) + 5);
		}
		*(int*) ((char*) new_record + 0x100) = sbs_GetFileSize(token_buffer);
	}
after_banks:
	if (result != 0) {
		goto done;
	}
	last_set = 0;
	for (;;) {
		last_sample = 0;
		if (fscanf(list_file, "%s", token_buffer) == -1) {
			result = -1;
			goto done;
		}
		if (strcmp(token_buffer, "{EndOfSampleBank}") == 0) {
			break;
		}
		new_record = m_alloc(0x40, "sbs_Load");
		if (last_set != 0) {
			last_set->next_set.vp = new_record;
		}
		else {
			*(void**) (sbs_BankManager + 0x3c) = new_record;
		}
		sample_set = new_record;
		if (sample_set == 0) {
			result = -1;
			goto done;
		}
		zero_byte_count = 0x40;
		__asm {
			mov edi, sample_set
			mov ebx, zero_byte_count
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
		for (token_cursor = strstr(token_buffer, "~"); token_cursor != 0; token_cursor = strstr(token_cursor + 1, "~"))
		{
			*token_cursor = 0x20;
		}
		strncpy(sample_set, token_buffer, 0x32);
		for (;;) {
			if (fscanf(list_file, "%s", token_buffer) == -1) {
				result = -1;
				goto done;
			}
			if (strcmp(token_buffer, "{EndOfVariation}") == 0) {
				break;
			}
			new_record = m_alloc(0x108, "sbs_Load");
			if (last_sample == 0) {
				*(void**) ((char*) sample_set + 0x38) = new_record;
			}
			else {
				*(void**) ((char*) last_sample + 0x104) = new_record;
			}
			last_sample = new_record;
			if (new_record == 0) {
				result = -1;
				goto done;
			}
			zero_byte_count = 0x108;
			__asm {
				mov edi, new_record
				mov ebx, zero_byte_count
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
			for (token_cursor = strstr(token_buffer, "~"); token_cursor != 0;
				 token_cursor = strstr(token_cursor + 1, "~"))
			{
				*token_cursor = 0x20;
			}
			strncpy(new_record, token_buffer, 0x100);
			token_cursor = strstr(token_buffer, "%lang");
			if (token_cursor != 0) {
				*token_cursor = 0;
				strcat(token_buffer, languageSuffix);
				strcat(token_buffer, (char*) new_record + (token_cursor - token_buffer) + 5);
			}
			*(int*) ((char*) new_record + 0x100) = sbs_GetFileSize(token_buffer);
			if (*(int*) ((char*) new_record + 0x100) != 0) {
				*(int*) (sbs_BankManager + 0x34) += *(int*) ((char*) new_record + 0x100);
				*(int*) ((char*) sample_set + 0x34) += *(int*) ((char*) new_record + 0x100);
			}
		}
		last_set = sample_set;
	}
done:
	fclose(list_file);
	return result;
fail:
	return -1;
}
