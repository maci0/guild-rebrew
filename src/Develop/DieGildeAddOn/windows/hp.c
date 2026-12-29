/* clang-format off */
typedef struct HP_PROD_SHARE {
	unsigned int product_id;
	unsigned char product_share_percent;
	unsigned char is_locked;
	char pad[2];
} HP_PROD_SHARE;

/* GOLDTL 0x774a78: head of a singly linked list of these. */
typedef struct HP_PROD_ENTRY {
	int entity_id;
	int random_state;
	unsigned char share_adjust_cursor;
	char pad9[3];
	HP_PROD_SHARE product_shares[7];
	float sell_price_factor;
	struct HP_PROD_ENTRY* next;
} HP_PROD_ENTRY;
/* SIZE 0x4c */

extern HP_PROD_ENTRY* hp_ProdEntryList;
HP_PROD_ENTRY* hp_FindProdSettingNode(int key);
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/hp_prod_node.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <stdlib.h>
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
/* clang-format on */

extern GM_RECIPE_ENTRY gm_RecipeTable[37];
int rand(void);
int vfs_fwrite(void*, int, int, int);

const GM_RECIPE_ENTRY hp_SpecialProdEntries[3] = {
	{31, {461, 462, 463}},
	{32, {464, 465, 466, 467}},
	{30, {458, 459, 460}},
};
const int hp_SpecialProdEntryCount = 3;

HP_PROD_ENTRY* hp_ProdEntryList = 0;

GM_RECIPE_ENTRY* hp_LookupProdEntry(char* building);

/* ADDRESS: GOLD 0x005a8490 */
/* ADDRESS: GOLDTL 0x005b1910 */
/* ADDRESS: GOLDDETL 0x00596310 */
/* ADDRESS: GOLDDE 0x005a8340 */
float gm_NextLCGFloat(int* rng)
{
	rng[1] = rng[1] * 0x41c64e6d + 0x3039;
	return (float) ((unsigned int) *(unsigned short*) ((char*) rng + 6) % 0x7fff) * 3.051850945e-05f;
}

/* ADDRESS: GOLD 0x005a84e0 */
/* ADDRESS: GOLDTL 0x005b1960 */
/* ADDRESS: GOLDDETL 0x00596360 */
/* ADDRESS: GOLDDE 0x005a8390 */
void ls_FreeProdNodes(HP_PROD_ENTRY* node)
{
	HP_PROD_ENTRY* next;

	next = node->next;
	if (next != 0) {
		ls_FreeProdNodes(next);
	}
	m_free_debug(node);
}

/* ADDRESS: GOLD 0x005a8500 */
/* ADDRESS: GOLDTL 0x005b1980 */
/* ADDRESS: GOLDDETL 0x00596380 */
/* ADDRESS: GOLDDE 0x005a83b0 */
void hp_UpdateProdSetting(char* building, HP_PROD_ENTRY* setting)
{
	unsigned char* prod_entry;
	unsigned short* prod_ids;
	int n;
	int k;
	int found;
	unsigned int id;
	unsigned int total;
	int cnt;
	int rem;
	int step;
	int j;

	prod_entry = (unsigned char*) hp_LookupProdEntry(building);
	if (prod_entry == 0) {
		return;
	}
	prod_ids = (unsigned short*) (prod_entry + 1);
	for (n = 0; n < 10; n++, prod_ids++) {
		if (*prod_ids != 0) {
			found = 0;
			id = *prod_ids;
			for (k = 0; k < 7; k++) {
				if (*prod_ids == setting->product_shares[k].product_id) {
					found = 1;
				}
			}
			if (!found) {
				for (k = 0; k < 7; k++) {
					if (setting->product_shares[k].product_id == 0) {
						setting->product_shares[k].product_id = id;
						setting->product_shares[k].product_share_percent = 0xe;
						break;
					}
				}
			}
		}
	}
	total = 0;
	cnt = 0;
	for (k = 0; k < 7; k++) {
		if (setting->product_shares[k].product_id != 0) {
			cnt++;
			total += setting->product_shares[k].product_share_percent;
		}
	}
	if (total == 100) {
		return;
	}
	if (total > 100) {
		rem = total - 100;
		step = -1;
	}
	else {
		rem = 100 - total;
		step = 1;
	}
	for (j = 0; rem != 0 && cnt != 0; j = (j + 1) % 7) {
		if (setting->product_shares[j].product_id != 0) {
			if (setting->product_shares[j].product_share_percent + step > -1 &&
				setting->product_shares[j].product_share_percent + step < 101) {
				setting->product_shares[j].product_share_percent += step;
				rem--;
			}
		}
	}
}

/* ADDRESS: GOLD 0x005a8600 */
/* ADDRESS: GOLDTL 0x005b1a80 */
/* ADDRESS: GOLDDETL 0x00596480 */
/* ADDRESS: GOLDDE 0x005a84b0 */
HP_PROD_ENTRY* hp_FindProdSettingNode(int key)
{
	HP_PROD_ENTRY* node;

	node = hp_ProdEntryList;
	while (node != 0) {
		if (node->entity_id == key) {
			return node;
		}
		node = node->next;
	}
	return 0;
}

/* ADDRESS: GOLD 0x005a8620 */
/* ADDRESS: GOLDTL 0x005b1aa0 */
/* ADDRESS: GOLDDETL 0x005964a0 */
/* ADDRESS: GOLDDE 0x005a84d0 */
GM_RECIPE_ENTRY* hp_LookupProdEntry(char* building)
{
	int i;

	if (*building == 0x20 || *building == 0x1e || *building == 0x1f) {
		for (i = 0; i < 3; i++) {
			if ((char) hp_SpecialProdEntries[i].k == *building) {
				return (GM_RECIPE_ENTRY*) &hp_SpecialProdEntries[i];
			}
		}
	}
	for (i = 0; i < 37; i++) {
		if ((char) gm_RecipeTable[i].k == *building) {
			return &gm_RecipeTable[i];
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x005b1b10 */
/* ADDRESS: GOLDDETL 0x00596510 */
/* ADDRESS: GOLDDE 0x005a8540 */
char* hp_FindProdSetting(int id)
{
	char* p;

	p = (char*) hp_ProdEntryList;
	while (p != 0) {
		if (*(int*) p == id) {
			return p + 0xc;
		}
		p = *(char**) (p + 0x48);
	}
	return 0;
}

/* Both zero-fills are the original's hand-written block-fill prelude; no
 * msvc6 C memset spelling emits it (archived docs/codegen-walls.md section 6b). */
/* ADDRESS: GOLDTL 0x005b1b30 */
/* ADDRESS: GOLDDETL 0x00596530 */
/* ADDRESS: GOLDDE 0x005a8560 */
char* hp_AddProdSetting(char* a)
{
	char* p;
	char* r;

	if (hp_ProdEntryList == 0) {
		if (hp_LookupProdEntry(a) == 0) {
			return 0;
		}
		p = m_alloc(0x4c, "hp_AddProdSetting");
		if (p != 0) {
			int n;

			n = 0x4c;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (p);
				int fill_len_ = (int) (n);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, p           ; edi = destination
				mov ebx, n           ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
			*(int*) p = *(int*) (a + 1);
			*(int*) (p + 4) = rand();
			*(float*) (p + 0x44) = 1.0f;
			hp_UpdateProdSetting(a, (HP_PROD_ENTRY*) p);
			hp_ProdEntryList = (HP_PROD_ENTRY*) p;
			return p + 0xc;
		}
	}
	else {
		r = hp_FindProdSetting(*(int*) (a + 1));
		if (r != 0) {
			return r;
		}
		if (hp_LookupProdEntry(a) == 0) {
			return 0;
		}
		p = m_alloc(0x4c, "hp_AddProdSetting");
		if (p == 0) {
			return 0;
		}
		{
			int n;

			n = 0x4c;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (p);
				int fill_len_ = (int) (n);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, p           ; edi = destination
				mov ebx, n           ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L2         ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			L2:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
			*(int*) p = *(int*) (a + 1);
			*(int*) (p + 4) = rand();
			*(float*) (p + 0x44) = 1.0f;
			hp_UpdateProdSetting(a, (HP_PROD_ENTRY*) p);
			*(char**) (p + 0x48) = (char*) hp_ProdEntryList;
			hp_ProdEntryList = (HP_PROD_ENTRY*) p;
			return p + 0xc;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x005a8810 */
/* ADDRESS: GOLDTL 0x005b1c90 */
/* ADDRESS: GOLDDETL 0x00596690 */
/* ADDRESS: GOLDDE 0x005a86c0 */
int hp_RemoveProdEntry(int id)
{
	HP_PROD_ENTRY* prev;
	HP_PROD_ENTRY* node;

	prev = 0;
	for (node = hp_ProdEntryList; node != 0; node = node->next) {
		if (node->entity_id == id) {
			break;
		}
		prev = node;
	}
	if (node == 0) {
		return -1;
	}
	if (prev != 0) {
		prev->next = node->next;
	}
	else {
		hp_ProdEntryList = node->next;
	}
	m_free_debug(node);
	return 0;
}

/* ADDRESS: GOLDTL 0x005b1ce0 */
/* ADDRESS: GOLDDETL 0x005966e0 */
/* ADDRESS: GOLDDE 0x005a8710 */
void gm_AdjustProductionShare(char* building, int entryKey, unsigned char requestedShare)
{
	char* p;
	int used;
	int avail;
	int i;
	int idx;
	int cur;
	int delta;
	int step;

	p = (char*) hp_FindProdSettingNode(*(int*) (building + 1));
	avail = 100;
	if (entryKey == 0) {
		return;
	}
	used = 0;
	for (i = 0; i < 7; i++) {
		if (*(int*) (p + 0xc + i * 8) != 0) {
			used++;
		}
	}
	for (i = 0; i < 7; i++) {
		if (*(int*) (p + 0xc + i * 8) != 0 && ((HP_PROD_ENTRY*) p)->product_shares[i].is_locked != 0) {
			avail -= *(unsigned char*) (p + 0x10 + i * 8);
			used--;
		}
	}
	if ((int) requestedShare > avail || used < 2) {
		return;
	}
	for (idx = 0; idx < 7; idx++) {
		if (*(int*) (p + 0xc + idx * 8) == entryKey && requestedShare != *(unsigned char*) (p + 0x10 + idx * 8)) {
			goto found;
		}
	}
	return;
found:
	step = *(unsigned char*) (p + 0x10 + idx * 8) < requestedShare ? -1 : 1;
	delta = abs(*(unsigned char*) (p + 0x10 + idx * 8) - requestedShare);
	cur = ((HP_PROD_NODE*) p)->share_adjust_cursor;
	while (delta != 0) {
		if (idx != cur && *(int*) (p + 0xc + cur * 8) != 0 &&
			((HP_PROD_ENTRY*) p)->product_shares[cur].is_locked == 0) {
			if (*(unsigned char*) (p + 0x10 + cur * 8) + step > -1 &&
				*(unsigned char*) (p + 0x10 + cur * 8) + step < avail + 1) {
				*(unsigned char*) (p + 0x10 + cur * 8) += (unsigned char) step;
				delta--;
			}
		}
		cur = (cur + 1) % 7;
	}
	*(unsigned char*) (p + 0x10 + idx * 8) = requestedShare;
	((HP_PROD_NODE*) p)->share_adjust_cursor = cur;
}

/* ADDRESS: GOLD 0x005a89a0 */
/* ADDRESS: GOLDTL 0x005b1e20 */
/* ADDRESS: GOLDDETL 0x00596820 */
/* ADDRESS: GOLDDE 0x005a8850 */
void hp_SyncProdSetting(char* p)
{
	HP_PROD_ENTRY* entry;

	entry = hp_FindProdSettingNode(*(int*) (p + 1));
	if (entry != 0) {
		hp_UpdateProdSetting(p, entry);
	}
}

/* ADDRESS: GOLD 0x005a89c0 */
/* ADDRESS: GOLDTL 0x005b1e40 */
/* ADDRESS: GOLDDETL 0x00596840 */
/* ADDRESS: GOLDDE 0x005a8870 */
int hp_PickWeightedProdItem(char* p)
{
	HP_PROD_ENTRY* entry;
	int thr;
	int k;
	int res;
	int sum;
	int* rec;

	entry = hp_FindProdSettingNode(*(int*) (p + 1));
	if (entry == 0) {
		return 0;
	}
	thr = (gm_NextLCGFloat((int*) entry) * 100.0f);
	k = 0;
	res = 0;
	sum = 0;
	rec = (int*) entry->product_shares;
	for (; k < 7; k++, rec += 2) {
		if (res != 0) {
			break;
		}
		if (rec[0] != 0) {
			sum += *(unsigned char*) (rec + 1);
			if (*(unsigned char*) (rec + 1) != 0 && thr < sum) {
				res = rec[0];
			}
		}
	}
	return res;
}

/* ADDRESS: GOLD 0x005a8a30 */
/* ADDRESS: GOLDTL 0x005b1eb0 */
/* ADDRESS: GOLDDETL 0x005968b0 */
/* ADDRESS: GOLDDE 0x005a88e0 */
float hp_GetProdSellPriceFactor(char* entity)
{
	char* setting;

	setting = hp_FindProdSetting(*(int*) (entity + 1));
	if (setting != 0) {
		return *(float*) (setting + 0x38);
	}
	return 1.0f;
}

/* ADDRESS: GOLD 0x005a8a50 */
/* ADDRESS: GOLDTL 0x005b1ed0 */
/* ADDRESS: GOLDDETL 0x005968d0 */
/* ADDRESS: GOLDDE 0x005a8900 */
void hp_SetProdSettingScale(char* entity, int scaleBits)
{
	char* setting;

	setting = (char*) hp_FindProdSettingNode(*(int*) (entity + 1));
	if (setting != 0) {
		((HP_PROD_NODE*) setting)->sell_price_factor.s32 = scaleBits;
	}
}

/* ADDRESS: GOLD 0x005a8a70 */
/* ADDRESS: GOLDTL 0x005b1ef0 */
/* ADDRESS: GOLDDETL 0x005968f0 */
/* ADDRESS: GOLDDE 0x005a8920 */
void ls_FreeProdSettings(void)
{
	if (hp_ProdEntryList != 0) {
		ls_FreeProdNodes(hp_ProdEntryList);
	}
	hp_ProdEntryList = 0;
}

/* ADDRESS: GOLD 0x005a8a90 */
/* ADDRESS: GOLDTL 0x005b1f10 */
/* ADDRESS: GOLDDETL 0x00596910 */
/* ADDRESS: GOLDDE 0x005a8940 */
int ls_SaveProdSettings(int fh)
{
	int listEntryCount;
	char* listEntry;
	int settingIndex;

	listEntryCount = 0;
	for (listEntry = (char*) hp_ProdEntryList; listEntry != 0; listEntryCount++) {
		listEntry = *(char**) (listEntry + 0x48);
	}
	if (vfs_fwrite(&listEntryCount, 4, 1, fh) == 0) {
		return 0;
	}
	for (listEntry = (char*) hp_ProdEntryList; listEntry != 0; listEntry = *(char**) (listEntry + 0x48)) {
		if (vfs_fwrite(listEntry, 4, 1, fh) == 0) {
			return 0;
		}
		if (vfs_fwrite(listEntry + 4, 4, 1, fh) == 0) {
			return 0;
		}
		if (vfs_fwrite(listEntry + 0x44, 4, 1, fh) == 0) {
			return 0;
		}
		for (settingIndex = 0; settingIndex < 7; settingIndex++) {
			if (vfs_fwrite(listEntry + 0xc + settingIndex * 8, 4, 1, fh) == 0) {
				return 0;
			}
			if (vfs_fwrite(listEntry + 0x10 + settingIndex * 8, 1, 1, fh) == 0) {
				return 0;
			}
		}
	}
	return 1;
}

/* The record zero-fill is the original's hand-written block-fill prelude;
 * recorded C memset probes did not emit it (archived docs/codegen-walls.md section 6b). */
/* ADDRESS: GOLD 0x005a8b70 */
/* ADDRESS: GOLDTL 0x005b1ff0 */
/* ADDRESS: GOLDDETL 0x005969f0 */
/* ADDRESS: GOLDDE 0x005a8a20 */
int ls_LoadProdSettings(void* fh)
{
	int listEntryCount;
	int allocatedEntryIndex;
	char* listEntry;
	int settingIndex;

	ls_FreeProdSettings();
	if (ls_memread(&listEntryCount, 4, 1, fh) == 0) {
		return 0;
	}
	for (allocatedEntryIndex = 0; allocatedEntryIndex < listEntryCount; allocatedEntryIndex++) {
		char* newEntry;
		int blockFillByteCount;

		newEntry = m_alloc(0x4c, "hp_LoadProdSetting");
		if (newEntry == 0) {
			goto fail;
		}
		blockFillByteCount = 0x4c;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (newEntry);
			int fill_len_ = (int) (blockFillByteCount);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, newEntry           ; edi = destination
			mov ebx, blockFillByteCount ; ebx = byte count
			xor eax, eax                ; fill value 0
			lea ecx, [edi+edi*2]        ; ecx = 3 * destination
			and ecx, 3                  ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                ; bytes left after the head
			jle short L1                ; too short for the aligned path: do it all bytewise
			rep stosb                   ; fill one byte at a time
			mov ecx, ebx                ; ecx = bytes after the head
			and ebx, 3                  ; ebx = tail bytes
			shr ecx, 2                  ; ecx = whole dwords
			rep stosd                   ; fill four bytes at a time
		L1:
			add ecx, ebx                ; ecx = remaining bytes
			rep stosb                   ; fill one byte at a time
		}
		/* clang-format on */
#endif
		*(int*) newEntry = -1;
		if (hp_ProdEntryList != 0) {
			*(char**) (newEntry + 0x48) = (char*) hp_ProdEntryList;
		}
		hp_ProdEntryList = (HP_PROD_ENTRY*) newEntry;
	}
	for (listEntry = (char*) hp_ProdEntryList; listEntry != 0; listEntry = *(char**) (listEntry + 0x48)) {
		if (ls_memread(listEntry, 4, 1, fh) == 0) {
			goto fail;
		}
		if (ls_memread(listEntry + 4, 4, 1, fh) == 0) {
			goto fail;
		}
		if (ls_memread(listEntry + 0x44, 4, 1, fh) == 0) {
			goto fail;
		}
		for (settingIndex = 0; settingIndex < 7; settingIndex++) {
			if (ls_memread(listEntry + 0xc + settingIndex * 8, 4, 1, fh) == 0) {
				goto fail;
			}
			if (ls_memread(listEntry + 0x10 + settingIndex * 8, 1, 1, fh) == 0) {
				goto fail;
			}
		}
	}
	return 1;
fail:
	ls_FreeProdSettings();
	return 0;
}
