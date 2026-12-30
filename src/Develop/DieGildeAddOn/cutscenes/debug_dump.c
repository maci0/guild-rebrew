/* Checks of the character allocations and the statistic dump of one round. The file name is inferred.
 * /OPT:REF removes the checks, the begin and the end line everywhere but in the T&L client. */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/ch_action_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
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
void stt_DumpPlayerFamily(char* entity, char* out);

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
void ch_AssertValidCharacterSlot(char* character)
{
	char* sceneObject;

	if (character == 0) {
		return;
	}
	if (!m_is_valid_ptr(character)) {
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
	sceneObject = *(char**) (character + 0x34);
	if (sceneObject == 0) {
		return;
	}
	if (!m_is_valid_ptr(sceneObject)) {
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
	int slot;
	CH_ACTION_RECORD* queue;
	int* allocation;

	for (slot = 0; slot < 0x7d0; slot++) {
		queue = (CH_ACTION_RECORD*) ch_ActionQueue;
		if (queue[slot].art.c == 0) {
			continue;
		}
		allocation = (int*) queue[slot].besitzer;
		if (allocation == 0) {
			continue;
		}
		if (!m_is_valid_ptr(allocation)) {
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
		allocation = *(int**) ((char*) allocation + 0x34);
		if (allocation == 0) {
			continue;
		}
		if (!m_is_valid_ptr(allocation)) {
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
	int* characterSlot;

	for (characterSlot = (int*) ch_Storage.ch_CharacterStock;
		 (int) characterSlot < (int) (ch_Storage.ch_CharacterStock + 0x300);
		 characterSlot++) {
		if (*characterSlot != 0) {
			ch_AssertValidCharacterSlot((char*) *characterSlot);
		}
	}
}

void srv_FormatStatDumpBegin(void)
{
	char buf[0x400];

	sprintf(buf, "++++++++++ Begin statistic dump in round %i +++++++++", gm_ClockTimestampNow.a);
}

/* ADDRESS: GOLDDETL 0x004d3ab0 */
/* ADDRESS: GOLDDE 0x004e58e0 */
void stt_DumpPlayerBaseInfoTab(unsigned char* entity, char* out)
{
	ENTITY_RECORD_VIEW* record = (ENTITY_RECORD_VIEW*) entity;
	char* name;

	if (record->entity_type >= 10) {
		/* The native fallback refers to the storage immediately after the ten rows. */
		name = srv_EntityKindNames[10];
	}
	else {
		name = srv_EntityKindNames[record->entity_type];
	}
	sprintf(
		out,
		"%i\t%i\t%i\t%s\t%s\t%i\t%s\t%i\t%s\t%s\t%s\t%s\t",
		gm_ClockTimestampNow.a,
		record->entity_id,
		record->entity_index,
		name,
		record->first_name,
		record->health,
		txt_TextTable.txt_TextEntries[1161 + record->gender],
		record->profession_type,
		txt_TextTable.txt_TextEntries[1158 + record->side],
		txt_TextTable.txt_TextEntries[276 + record->mode],
		txt_TextTable.txt_TextEntries[304 + record->stat_category],
		txt_TextTable.txt_TextEntries[525 + record->active]
	);
}

/* ADDRESS: GOLDDETL 0x004d3b50 */
/* ADDRESS: GOLDDE 0x004e5980 */
void stt_DumpPlayerHealthTab(char* entity, char* out)
{
	unsigned int healthFlags;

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
	healthFlags = *(unsigned int*) (entity + 0x2c);
	sprintf(
		out + strlen(out),
		"%i\t %i\t %i\t %i\t %i\t %i\t %i\t %i\t %i\t",
		healthFlags & 0xf,
		(healthFlags >> 4) & 0xf,
		(healthFlags >> 8) & 0xf,
		(healthFlags >> 12) & 3,
		(healthFlags >> 14) & 7,
		(healthFlags >> 17) & 7,
		(healthFlags >> 20) & 7,
		(healthFlags >> 23) & 3,
		(healthFlags >> 25) & 0xf
	);
}

/* ADDRESS: GOLDDETL 0x004d3c10 */
/* ADDRESS: GOLDDE 0x004e5a40 */
void stt_DumpPlayerTalenteTab(unsigned char* entity, char* out)
{
	ENTITY_RECORD_VIEW* record = (ENTITY_RECORD_VIEW*) entity;

	sprintf(
		out,
		"%i\t%i\t%i\t%i\t%i\t",
		record->levels[0],
		record->levels[1],
		record->levels[2],
		record->levels[3],
		record->levels[4]
	);
}

/* ADDRESS: GOLDDETL 0x004d3c60 */
/* ADDRESS: GOLDDE 0x004e5a90 */
void stt_DumpPlayerAemterTab(unsigned char* entity, char* out)
{
	ENTITY_RECORD_VIEW* record = (ENTITY_RECORD_VIEW*) entity;

	sprintf(
		out,
		"%s\t%s\t%s\t%s\t",
		txt_TextTable.txt_TextEntries[TXT_OFFICE_NAMES + record->office_type],
		txt_TextTable.txt_TextEntries[TXT_OFFICE_NAMES + record->class_167],
		txt_TextTable.txt_TextEntries[TXT_OFFICE_NAMES + record->applied_office_type],
		txt_TextTable.txt_TextEntries[TXT_OFFICE_NAMES + record->grade]
	);
}

/* ADDRESS: GOLDDETL 0x004d3cc0 */
/* ADDRESS: GOLDDE 0x004e5af0 */
void stt_DumpPlayerAPAndCreditsTab(unsigned short* entity, char* out)
{
	ENTITY_RECORD_VIEW* record = (ENTITY_RECORD_VIEW*) entity;
	int gm_AccumulateTyped2(char* entity);

	sprintf(
		out,
		"%i\t%i\t%i\t%i\t%i\t%i\t%i\t%i\t",
		record->ai_state,
		record->action_points,
		record->value_198,
		record->value_19c,
		record->value_1a0,
		record->value_1a4,
		gm_AccumulateTyped2((char*) entity),
		gm_CalcPersonWealth(*entity)
	);
}

/* ADDRESS: GOLDDETL 0x004d3d20 */
/* ADDRESS: GOLDDE 0x004e5b50 */
void stt_DumpPlayerFamily(char* entity, char* out)
{
	char buf[0x100];
	int* relativeId;
	char* relative;
	int relativeIndex;

	relativeId = ((ENTITY_RECORD_VIEW*) entity)->linked_ids;
	for (relativeIndex = 0; relativeIndex < 8; relativeIndex++, relativeId++) {
		relative = gm_LookupEntityRecordById(*relativeId);
		if (relative != 0) {
			sprintf(
				buf,
				"%i\t%s",
				((ENTITY_RECORD_VIEW*) relative)->entity_id,
				((ENTITY_RECORD_VIEW*) relative)->first_name
			);
		}
		else {
			sprintf(buf, "%i\t%s", -1, txt_TextTable.txt_TextEntries[1165]);
		}
		strcat(out, buf);
	}
}

/* ADDRESS: GOLDDETL 0x004d3dc0 */
/* ADDRESS: GOLDDE 0x004e5bf0 */
void stt_DumpPlayer(unsigned short* entity)
{
	char line[0x1fb8];

	if (entity == 0 || *entity == 0xffff) {
		return;
	}
	memset(line, 0, sizeof(line));
	stt_DumpPlayerBaseInfoTab((unsigned char*) entity, line + strlen(line));
	stt_DumpPlayerHealthTab((char*) entity, line + strlen(line));
	stt_DumpPlayerTalenteTab((unsigned char*) entity, line + strlen(line));
	stt_DumpPlayerAemterTab((unsigned char*) entity, line + strlen(line));
	stt_DumpPlayerAPAndCreditsTab(entity, line + strlen(line));
	stt_DumpPlayerFamily((char*) entity, line + strlen(line));
}

void srv_FormatStatDumpEnd(void)
{
	char buf[0x400];

	sprintf(buf, "++++++++++ End statistic dump in round %i +++++++++", gm_ClockTimestampNow.a);
}
