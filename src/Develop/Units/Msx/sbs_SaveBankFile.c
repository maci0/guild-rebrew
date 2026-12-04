#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include <stdio.h>
extern char str_wb[3];
extern int * sb_BankListHead;


int __cdecl sbs_SaveBankFile(char* path)
{
	int r;
	FILE* f;

	r = 0;
	if (MemUsed != 0) {
		f = fopen(path, str_wb);
		if (f != 0) {
			if (fwrite(*(void**) &sb_BankListHead, sbs_CalcCompiledSize(), 1, f) != 1) {
				r = -1;
			}
			fclose(f);
		}
	}
	return r;
}
