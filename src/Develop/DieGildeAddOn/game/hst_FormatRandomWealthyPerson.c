#include <string.h>
#include <stdlib.h>
extern unsigned char g_slot_table[414720];

void* __cdecl gm_LookupEntityRecordById(int id);
void __cdecl hst_SplitFormatPrefix(char* text, char* prefix, int* position, int* remaining);
void __cdecl io_FormatTextBuffer(void* output, int format, ...);
int __cdecl hst_IsCandidateUnlisted(int id);
unsigned short __cdecl gm_RandomMod(int limit);
int __cdecl gm_CalcPersonWealth(unsigned short slot);
int __cdecl gm_IsSlotActivePerson(unsigned short slot);
int __cdecl gm_IsSlotNpcPerson(int slot);
int __cdecl gm_IsSlotPlayerPerson(int slot);

/* Inferred: selects among the five wealthiest eligible script candidates. */
/* ADDRESS: GOLD 0x004af6c0 */
int __cdecl hst_FormatRandomWealthyPerson(int mode, int* pairs, int index, char* text, void* output)
{
    char buffer[0x200];
    int score[5];
    unsigned short ids[5];
    int found, position, remaining, selector, i, k, value, old;
    unsigned short old_id;
    char* record;
    int (__cdecl* eligible)(int);

    for (i = 0; i < 5; ++i) { score[i] = -10000000; ids[i] = 0xffff; }
    found = 0;
    if (mode == 2) return 0;
    memset(buffer, 0, sizeof(buffer));
    hst_SplitFormatPrefix(text, buffer, &position, &remaining);
    if (remaining != 1 || (selector = atoi(text+position)) < 0 || selector > 2) selector = 1;
    if (selector == 0) eligible = (int (__cdecl*)(int))gm_IsSlotActivePerson;
    else if (selector == 1) eligible = gm_IsSlotNpcPerson;
    else eligible = gm_IsSlotPlayerPerson;
    if (mode == 1) {
        record = (char*)gm_LookupEntityRecordById(pairs[index*2+1]);
        if (record == 0 || *(unsigned char*)(record+8) == 0) return 0;
    } else {
        record = (char*) g_slot_table;
        for (i = 0; i < 768; ++i, record += 0x21c) {
            if (eligible(i)) {
                value = gm_CalcPersonWealth((unsigned short)i);
                if (value > score[4] && hst_IsCandidateUnlisted(*(int*)(record+4))) {
                    score[4] = value;
                    found |= 1;
                    ids[4] = *(unsigned short*)record;
                    for (k = 3; k >= 0; --k) {
                        if (score[k+1] > score[k]) {
                            old = score[k]; old_id = ids[k];
                            score[k] = score[k+1]; score[k+1] = old;
                            ids[k] = ids[k+1]; ids[k+1] = old_id;
                        }
                    }
                }
            }
        }
        if (!found) return 0;
        record = (char*) g_slot_table + ids[gm_RandomMod(5)]*0x21c;
        if (mode == 0) pairs[index*2+1] = *(int*)(record+4);
    }
    io_FormatTextBuffer(output, (int)buffer, *(unsigned short*)record);
    return 1;
}
