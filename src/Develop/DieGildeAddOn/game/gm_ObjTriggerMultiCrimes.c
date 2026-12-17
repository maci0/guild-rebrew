/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include <stdlib.h>
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

extern __int64 gm_TargetPersonTypeMask;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void io_FormatTextBuffer(char*, int, ...);
char* d2_OpenTargetPicker(int*, char*, int, int);
char* gm_LookupEntityRecordById(int);
int gm_HasActiveSpecialObject(char*, int);
void gm_TryRecordCrime(int, int, int, int, int);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLDDETL 0x005c07e0 */
int gm_ObjTriggerMultiCrimes(char* ent, int* arg)
{
	int ok;
	int tmp;
	int desc[20];
	int list[29];
	char name[0x100];
	char text[0x400];
	char* obj;
	char* rec;
	int twice;
	int n;
	int r;
	int i;

	ok = 0;
	if (ent[2] == 6) {
		memset(desc, 0, sizeof(desc));
		memset(desc + 7, 0xff, 8 * sizeof(int));
		io_FormatTextBuffer(name, 0x9c);
		desc[2] = (*(int*) &gm_TargetPersonTypeMask);
		desc[0] = 1;
		desc[1] = 0x400;
		desc[4] = 6;
		desc[3] = gm_TargetPersonFilter;
		obj = d2_OpenTargetPicker(desc, name, 0, 0);
		if (obj == 0) {
			goto end;
		}
		ok = 1;
	}
	else {
		obj = gm_LookupEntityRecordById(arg[1]);
		if (obj == 0) {
			goto end;
		}
		ok = 1;
	}
	twice = gm_HasActiveSpecialObject(ent, 0x2c5) != 0;
	n = 0;
	for (i = 0; i < 29; i++) {
		if (((GM_LAW_ENTRY*) gm_LawEntries)[i].category == 2 && ((GM_LAW_ENTRY*) gm_LawEntries)[i].comparison &&
			((GM_LAW_ENTRY*) gm_LawEntries)[i].value) {
			list[n++] = ((GM_LAW_ENTRY*) gm_LawEntries)[i].id;
		}
	}
	if (n == 0) {
		io_FormatTextBuffer(text, 0xfff);
		he_PostEntityMessage(((ENTITY_SLOT*) obj)->entity_id.s32, -1, text, 0, 0x5fa, 0);
		return 0;
	}
	r = rand() % n;
	gm_TryRecordCrime(
		list[r],
		1,
		((ENTITY_SLOT*) obj)->entity_id.s32,
		*(int*) (ent + 4),
		*(char**) (ent + 0x170) ? *(int*) (*(char**) (ent + 0x170) + 1) : -1
	);
	r = rand() % n;
	gm_TryRecordCrime(
		list[r],
		1,
		((ENTITY_SLOT*) obj)->entity_id.s32,
		*(int*) (ent + 4),
		*(char**) (ent + 0x170) ? *(int*) (*(char**) (ent + 0x170) + 1) : -1
	);
	if (twice) {
		r = rand() % n;
		gm_TryRecordCrime(
			list[r],
			1,
			((ENTITY_SLOT*) obj)->entity_id.s32,
			*(int*) (ent + 4),
			*(char**) (ent + 0x170) ? *(int*) (*(char**) (ent + 0x170) + 1) : -1
		);
		r = rand() % n;
		gm_TryRecordCrime(
			list[r],
			1,
			((ENTITY_SLOT*) obj)->entity_id.s32,
			*(int*) (ent + 4),
			*(char**) (ent + 0x170) ? *(int*) (*(char**) (ent + 0x170) + 1) : -1
		);
	}
	if (obj[2] == 6 || obj[2] == 7) {
		io_FormatTextBuffer(text, 0xfff);
		he_PostEntityMessage(((ENTITY_SLOT*) obj)->entity_id.s32, -1, text, 0, 0x5fb, 0);
	}
	if (ent[2] == 6) {
		rec = gm_LookupSpecialObjectRecord(**(unsigned short**) arg, &tmp);
		arg[4] = 1;
		io_FormatTextBuffer(text, 0xfe8, *(unsigned short*) (rec + 0x18) + 1, ((ENTITY_SLOT*) obj)->entity_index.u16);
		d2_ShowUseObjDialog(text);
	}
end:
	return ok;
}
