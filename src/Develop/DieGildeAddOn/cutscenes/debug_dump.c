/* Checks of the character allocations and the statistic dump of one round. The file name is inferred.
 * /OPT:REF removes the checks, the begin and the end line everywhere but in the T&L client. */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOnServer/server_stats.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Units/units_storage.h"

#include <stdio.h>
#include <string.h>

char* gm_LookupEntityRecordById(int);
void stt_DumpPlayerFamily(char* x, char* out);

char srv_EntityKindNames[10][24] = {
	"DUMMY_NPC",
	"MEISTER_NPC",
	"POLITICIAN_NPC",
	"AI_NPC",
	"NPC",
	"PLAYER",
	"REMOTE_PLAYER",
	"RELATIVE_PLAYER",
	"USED_PLAYER",
	"INVISIBLE_NPC",
};

/* ADDRESS: GOLDTL 0x004e7310 */
void ch_AssertValidCharacterSlot(char* p)
{
	char* inner;

	if (p == 0) {
		return;
	}
	if (!m_is_valid_ptr(p)) {
#ifdef NOASM
		{
			__declspec(dllimport) void __stdcall DebugBreak(void);

			DebugBreak();
		}
#else
		/* Debugger breakpoint on a failed pointer check; no registers used. Asm
		 * because MSVC 6 has no breakpoint intrinsic. */
		/* clang-format off */
		__asm {
			int 3 ; breakpoint trap
		}
		/* clang-format on */
#endif
	}
	inner = *(char**) (p + 0x34);
	if (inner == 0) {
		return;
	}
	if (!m_is_valid_ptr(inner)) {
#ifdef NOASM
		{
			__declspec(dllimport) void __stdcall DebugBreak(void);

			DebugBreak();
		}
#else
		/* Debugger breakpoint on a failed pointer check; no registers used. Asm
		 * because MSVC 6 has no breakpoint intrinsic. */
		/* clang-format off */
		__asm {
			int 3 ; breakpoint trap
		}
		/* clang-format on */
#endif
	}
}

/* ADDRESS: GOLDTL 0x004e7340 */
void ch_ValidateQueueSlotPointers(void)
{
	int row;
	char* base;
	int* p;

	for (row = 0; row < 0x7d0; row++) {
		base = ch_ActionQueue;
		if (base[row * 0x194 + 9] == 0) {
			continue;
		}
		p = *(int**) (base + row * 0x194 + 0x14);
		if (p == 0) {
			continue;
		}
		if (!m_is_valid_ptr(p)) {
#ifdef NOASM
			{
				__declspec(dllimport) void __stdcall DebugBreak(void);

				DebugBreak();
			}
#else
			/* Debugger breakpoint on a failed pointer check; no registers used. Asm
			 * because MSVC 6 has no breakpoint intrinsic. */
			/* clang-format off */
			__asm {
				int 3 ; breakpoint trap
			}
			/* clang-format on */
#endif
		}
		p = *(int**) ((char*) p + 0x34);
		if (p == 0) {
			continue;
		}
		if (!m_is_valid_ptr(p)) {
#ifdef NOASM
			{
				__declspec(dllimport) void __stdcall DebugBreak(void);

				DebugBreak();
			}
#else
			/* Debugger breakpoint on a failed pointer check; no registers used. Asm
			 * because MSVC 6 has no breakpoint intrinsic. */
			/* clang-format off */
			__asm {
				int 3 ; breakpoint trap
			}
			/* clang-format on */
#endif
		}
	}
}

/* ADDRESS: GOLDTL 0x004e7390 */
void ch_ValidateAllCharacterAllocations(void)
{
	int* entry;

	for (entry = (int*) ch_Storage.ch_CharacterStock; (int) entry < (int) (ch_Storage.ch_CharacterStock + 0x300);
		 entry++) {
		if (*entry != 0) {
			ch_AssertValidCharacterSlot((char*) *entry);
		}
	}
}

void srv_FormatStatDumpBegin(void)
{
	char buf[0x400];

	sprintf(buf, "++++++++++ Begin statistic dump in round %i +++++++++", (*(int*) (&gm_ClockTimestampNow)));
}

/* ADDRESS: GOLDDETL 0x004d3ab0 */
/* ADDRESS: GOLDDE 0x004e58e0 */
void stt_DumpPlayerBaseInfoTab(unsigned char* entity, char* out)
{
	char* name;

	if (entity[2] >= 10) {
		name = srv_EntityKindNames[10];
	}
	else {
		name = srv_EntityKindNames[entity[2]];
	}
	sprintf(
		out,
		"%i\t%i\t%i\t%s\t%s\t%i\t%s\t%i\t%s\t%s\t%s\t%s\t",
		(*(int*) (&gm_ClockTimestampNow)),
		*(int*) (entity + 4),
		*(unsigned short*) entity,
		name,
		entity + 0x30,
		entity[8],
		txt_TextTable.txt_TextEntries[1161 + entity[9]],
		*(unsigned short*) (entity + 0xa),
		txt_TextTable.txt_TextEntries[1158 + entity[0xc]],
		txt_TextTable.txt_TextEntries[276 + entity[0xd]],
		txt_TextTable.txt_TextEntries[304 + entity[0x164]],
		txt_TextTable.txt_TextEntries[525 + entity[0x165]]
	);
}

/* ADDRESS: GOLDDETL 0x004d3b50 */
/* ADDRESS: GOLDDE 0x004e5980 */
void stt_DumpPlayerHealthTab(char* entity, char* out)
{
	unsigned int f;

	sprintf(
		out,
		"%5.2f\t %5.2f\t %5.2f\t %5.2f\t %5.2f\t %5.2f\t %i\t",
		*(float*) (entity + 0x10),
		*(float*) (entity + 0x14),
		*(float*) (entity + 0x18),
		*(float*) (entity + 0x1c),
		*(float*) (entity + 0x20),
		*(int*) (entity + 0x24),
		*(short*) (entity + 0x28)
	);
	f = *(unsigned int*) (entity + 0x2c);
	sprintf(
		out + strlen(out),
		"%i\t %i\t %i\t %i\t %i\t %i\t %i\t %i\t %i\t",
		f & 0xf,
		(f >> 4) & 0xf,
		(f >> 8) & 0xf,
		(f >> 12) & 3,
		(f >> 14) & 7,
		(f >> 17) & 7,
		(f >> 20) & 7,
		(f >> 23) & 3,
		(f >> 25) & 0xf
	);
}

/* ADDRESS: GOLDDETL 0x004d3c10 */
/* ADDRESS: GOLDDE 0x004e5a40 */
void stt_DumpPlayerTalenteTab(unsigned char* entity, char* out)
{
	sprintf(out, "%i\t%i\t%i\t%i\t%i\t", entity[0x80], entity[0x81], entity[0x82], entity[0x83], entity[0x84]);
}

/* ADDRESS: GOLDDETL 0x004d3c60 */
/* ADDRESS: GOLDDE 0x004e5a90 */
void stt_DumpPlayerAemterTab(unsigned char* entity, char* out)
{
	sprintf(
		out,
		"%s\t%s\t%s\t%s\t",
		txt_TextTable.txt_TextEntries[TXT_OFFICE_NAMES + entity[0x166]],
		txt_TextTable.txt_TextEntries[TXT_OFFICE_NAMES + entity[0x167]],
		txt_TextTable.txt_TextEntries[TXT_OFFICE_NAMES + entity[0x168]],
		txt_TextTable.txt_TextEntries[TXT_OFFICE_NAMES + entity[0x169]]
	);
}

/* ADDRESS: GOLDDETL 0x004d3cc0 */
/* ADDRESS: GOLDDE 0x004e5af0 */
void stt_DumpPlayerAPAndCreditsTab(unsigned short* entity, char* out)
{
	int gm_AccumulateTyped2(char* entity);

	sprintf(
		out,
		"%i\t%i\t%i\t%i\t%i\t%i\t%i\t%i\t",
		*(int*) ((char*) entity + 0x190),
		*(int*) ((char*) entity + 0x194),
		*(int*) ((char*) entity + 0x198),
		*(int*) ((char*) entity + 0x19c),
		*(int*) ((char*) entity + 0x1a0),
		*(int*) ((char*) entity + 0x1a4),
		gm_AccumulateTyped2((char*) entity),
		gm_CalcPersonWealth(*entity)
	);
}

/* ADDRESS: GOLDDETL 0x004d3d20 */
/* ADDRESS: GOLDDE 0x004e5b50 */
void stt_DumpPlayerFamily(char* x, char* out)
{
	char buf[0x100];
	int* p;
	char* e;
	int i;

	p = (int*) (x + 0x5c);
	for (i = 0; i < 8; i++, p++) {
		e = gm_LookupEntityRecordById(*p);
		if (e != 0) {
			sprintf(buf, "%i\t%s", *(int*) (e + 4), e + 0x30);
		}
		else {
			sprintf(buf, "%i\t%s", -1, txt_TextTable.txt_TextEntries[1165]);
		}
		strcat(out, buf);
	}
}

/* ADDRESS: GOLDDETL 0x004d3dc0 */
/* ADDRESS: GOLDDE 0x004e5bf0 */
void stt_DumpPlayer(unsigned short* e)
{
	char buf[0x1fb8];

	if (e == 0 || *e == 0xffff) {
		return;
	}
	memset(buf, 0, sizeof(buf));
	stt_DumpPlayerBaseInfoTab((unsigned char*) e, buf + strlen(buf));
	stt_DumpPlayerHealthTab((char*) e, buf + strlen(buf));
	stt_DumpPlayerTalenteTab((unsigned char*) e, buf + strlen(buf));
	stt_DumpPlayerAemterTab((unsigned char*) e, buf + strlen(buf));
	stt_DumpPlayerAPAndCreditsTab(e, buf + strlen(buf));
	stt_DumpPlayerFamily((char*) e, buf + strlen(buf));
}

void srv_FormatStatDumpEnd(void)
{
	char buf[0x400];

	sprintf(buf, "++++++++++ End statistic dump in round %i +++++++++", (*(int*) (&gm_ClockTimestampNow)));
}
