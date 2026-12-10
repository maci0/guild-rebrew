#include "Develop/DieGildeAddOn/game/game_data.h"
extern int sb_WaveDriver;
extern int* sb_BankListHead;
extern char sb_NullSampleBank[];
#include <stdio.h>
#include <string.h>
extern char sb_LogBuffer[256];
char* sb_FindBankByPath(char*);
char* sb_GetLastBank(void);
void* m_alloc(unsigned int, char*);
void m_FreeTracked(void*);
void sb_LoadEntry(char*, char*);
/* DATA TODO: 0x633194, 0x6331a8, bank state in .data; 0x1460920 log buffer, .data virtual tail. */
extern char sb_SampleBasePath[];

typedef struct Bank Bank;

typedef struct {
    int id;
    char name[0x3c];
} Sample;

struct Bank {
    char title[0x32];
    char file[0x100];
    int count;
    Sample* samples;
    Bank* next;
    int loaded;
};

typedef struct {
    char title[0x32];
    char file[0x100];
    short pad132;
    int count;
    char pad138[8];
    int total164;
} BankHeader;

/* ADDRESS: GOLD 0x00426950 */
char* sb_LoadSampleBankFromFile(char* name, int load)
{
    Bank* bank;
    Bank* tail;
    FILE* fp;
    BankHeader hdr;
    char path[0x100];
    char msg[0x200];
    int i;

    if (sb_WaveDriver == 0) {
        return sb_NullSampleBank;
    }
    bank = (Bank*) sb_FindBankByPath(name);
    if (bank == 0) {
        strcpy(path, sb_SampleBasePath);
        strcat(path, name);
        fp = fopen(path, "rb");
        if (fp != 0) {
            if (fread(&hdr, 0x144, 1, fp) == 1) {
                bank = m_alloc(hdr.count * 0x40 + 0x144, "sb_LoadSampleBank");
                if (bank != 0) {
                    strncpy(bank->title, hdr.title, 0x32);
                    strncpy(bank->file, path, 0x100);
                    bank->count = hdr.count;
                    bank->next = 0;
                    bank->samples = (Sample*) (bank + 1);
                    if (fread(bank->samples, 0x40, bank->count, fp) == bank->count) {
                        tail = (Bank*) sb_GetLastBank();
                        if (tail != 0) {
                            tail->next = bank;
                        } else {
                            sb_BankListHead = (int*) bank;
                        }
                        MemUsed = MemUsed + hdr.count * 0x40 + 0x144;
                        sprintf(sb_LogBuffer, "Samplebank %s loaded. MemUsed is now %d bytes.", name, MemUsed);
                        bank->loaded = 1;
                        if (load != 0) {
                            for (i = 0; i < hdr.count; i++) {
                                sb_LoadEntry((char*) bank, (char*) &bank->samples[i]);
                            }
                        }
                    } else {
                        m_FreeTracked(bank);
                        bank = 0;
                    }
                }
            }
            fclose(fp);
        } else {
            sprintf(msg, "sb_LoadSampleBank: Samplebank %s konnte nicht geladen werden!", path);
        }
    } else {
        bank->loaded++;
    }
    return (char*) bank;
}
