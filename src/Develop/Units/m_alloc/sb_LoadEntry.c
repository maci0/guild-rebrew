#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_sample_bank_path.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>

typedef struct {
	unsigned int offset;
	char name[0x32];
	unsigned char type;
	unsigned char pad37;
	void* block;
	int mem;
} SB_LOAD_STATE;

#if defined(REBREW_GOLD)
/* DATA TODO: 0x633190 (sample mem limit), 0x633194 (MemUsed), 0x1460920 (log buffer) */
/* ADDRESS: GOLD 0x00426660 */
int sb_LoadEntry(char* a0, SB_LOAD_STATE* loadState)
{
	FILE* f;
	unsigned char hdr[12];
	unsigned char hdr2[12];
	void* blk;
	int rc;
	int i;
	int sum;

	blk = 0;
	sum = 0;
	rc = 0;
	if (sb_WaveDriver == 0) {
		return 0;
	}
	if (loadState->block == 0 && a0 != 0) {
		f = fopen(((SB_SAMPLE_BANK_PATH_VIEW*) a0)->file_path, "rb");
		if (f != 0) {
			if (fseek(f, loadState->offset, 0) == 0) {
				if (loadState->type == 1) {
					if (fread(hdr, 0xc, 1, f) == 1) {
						if (sb_MaxSampleMemory - MemUsed < *(int*) (hdr + 4) + 0xc) {
							sb_EnsureSampleMemory(*(int*) (hdr + 4) + 0xc);
						}
						blk = m_alloc(*(int*) (hdr + 4) + 0xc, "sb_LoadEntry");
						if (blk != 0) {
							*(unsigned char*) blk = hdr[0];
							*(int*) ((char*) blk + 4) = *(int*) (hdr + 4);
							*(void**) ((char*) blk + 8) = (char*) blk + 0xc;
							if (fread(*(void**) ((char*) blk + 8), *(int*) ((char*) blk + 4), 1, f) == 1) {
								loadState->mem = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
								MemUsed += *(int*) (hdr + 4) + 0xc;
							}
							else {
								m_FreeTracked(blk);
								blk = 0;
								rc = -1;
							}
						}
						else {
							sprintf(sb_LogBuffer, "sb_LoadEntry: m_alloc schlug fehl f\xfcr %s", loadState->name);
						}
					}
					else {
						rc = -1;
					}
					loadState->block = blk;
				}
				else if (loadState->type == 2 && fread(hdr2, 0xc, 1, f) == 1) {
					if (sb_MaxSampleMemory - MemUsed < *(int*) (hdr2 + 8) + 0xc) {
						rc = sb_EnsureSampleMemory(*(int*) (hdr2 + 8) + 0xc);
					}
					blk = m_alloc(*(int*) (hdr2 + 8) + 0xc, "sb_LoadEntry");
					if (blk != 0) {
						*(int*) blk = *(int*) hdr2;
						*(int*) ((char*) blk + 8) = *(int*) (hdr2 + 8);
						*(void**) ((char*) blk + 4) = (char*) blk + 0xc;
						if (fread(*(void**) ((char*) blk + 4), *(int*) ((char*) blk + 8), 1, f) == 1) {
							for (i = 0; i < *(int*) blk; i++) {
								*(int*) (*(char**) ((char*) blk + 4) + i * 0xc + 8) =
									*(int*) ((char*) blk + 4) + *(int*) blk * 0xc + sum;
								sum += *(int*) (*(char**) ((char*) blk + 4) + i * 0xc + 4);
							}
							MemUsed += *(int*) (hdr2 + 8) + 0xc;
							loadState->mem = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
							sprintf(
								sb_LogBuffer,
								"Variation %s loaded ! MemUsed is now %d bytes.",
								loadState->name,
								MemUsed
							);
						}
						else {
							m_FreeTracked(blk);
							blk = 0;
							rc = -1;
						}
					}
					else {
						rc = -1;
					}
					loadState->block = blk;
				}
				else {
					rc = -1;
				}
			}
			else {
				rc = -1;
			}
			fclose(f);
		}
		else {
			rc = -1;
		}
	}
	else {
		rc = -1;
	}
	return rc;
}
#else
/* ADDRESS: GOLDTL 0x00422ad0 */
/* ADDRESS: GOLDDE 0x0041f950 */
int sb_LoadEntry(char* a0, SB_LOAD_STATE* loadState)
{
	FILE* f;
	unsigned char hdr[12];
	unsigned char hdr2[12];
	void* blk;
	int rc;
	int i;
	int sum;

	blk = 0;
	sum = 0;
	rc = 0;
	if (sb_WaveDriver == 0) {
		return 0;
	}
	if (loadState->block == 0 && a0 != 0) {
		f = fopen(((SB_SAMPLE_BANK_PATH_VIEW*) a0)->file_path, "rb");
		if (f != 0) {
			if (fseek(f, loadState->offset, 0) == 0) {
				if (loadState->type == 1) {
					if (fread(hdr, 0xc, 1, f) == 1) {
						if (sb_MaxSampleMemory - MemUsed < *(int*) (hdr + 4) + 0xc) {
							sb_EnsureSampleMemory(*(int*) (hdr + 4) + 0xc);
						}
						blk = m_alloc(*(int*) (hdr + 4) + 0xc, "sb_LoadEntry");
						if (blk != 0) {
							*(unsigned char*) blk = hdr[0];
							*(int*) ((char*) blk + 4) = *(int*) (hdr + 4);
							*(void**) ((char*) blk + 8) = (char*) blk + 0xc;
							if (fread(*(void**) ((char*) blk + 8), *(int*) ((char*) blk + 4), 1, f) == 1) {
								loadState->mem = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
								MemUsed += *(int*) (hdr + 4) + 0xc;
							}
							else {
								m_FreeTracked(blk);
								blk = 0;
								rc = -1;
							}
						}
						else {
							sprintf(sb_LogBuffer, "sb_LoadEntry: m_alloc schlug fehl f\xfcr %s", loadState->name);
						}
					}
					else {
						rc = -1;
					}
					loadState->block = blk;
				}
				else if (loadState->type == 2 && fread(hdr2, 0xc, 1, f) == 1) {
					if (sb_MaxSampleMemory - MemUsed < *(int*) (hdr2 + 8) + 0xc) {
						rc = sb_EnsureSampleMemory(*(int*) (hdr2 + 8) + 0xc);
					}
					blk = m_alloc(*(int*) (hdr2 + 8) + 0xc, "sb_LoadEntry");
					if (blk != 0) {
						*(int*) blk = *(int*) hdr2;
						*(int*) ((char*) blk + 8) = *(int*) (hdr2 + 8);
						*(void**) ((char*) blk + 4) = (char*) blk + 0xc;
						if (fread(*(void**) ((char*) blk + 4), *(int*) ((char*) blk + 8), 1, f) == 1) {
							for (i = 0; i < *(int*) blk; i++) {
								*(int*) (*(char**) ((char*) blk + 4) + i * 0xc + 8) =
									*(int*) ((char*) blk + 4) + *(int*) blk * 0xc + sum;
								sum += *(int*) (*(char**) ((char*) blk + 4) + i * 0xc + 4);
							}
							MemUsed += *(int*) (hdr2 + 8) + 0xc;
							loadState->mem = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
							sprintf(
								sb_LogBuffer,
								"Variation %s loaded ! MemUsed is now %d bytes.",
								loadState->name,
								MemUsed
							);
						}
						else {
							m_FreeTracked(blk);
							blk = 0;
							rc = -1;
						}
					}
					else {
						rc = -1;
					}
					loadState->block = blk;
				}
				else {
					rc = -1;
				}
			}
			else {
				rc = -1;
			}
			fclose(f);
		}
		else {
			rc = -1;
		}
	}
	else {
		rc = -1;
	}
	return rc;
}
#endif
