#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
extern int str_SCENARIO;
extern int g_6a23bc;
extern char g_6a23c0;
extern char gm_TownTable[];
extern unsigned char gm_PlayerCount;
extern char gm_GameTime[];
#include "Develop/DieGildeAddOn/game/game_player.h"
extern unsigned char gm_ActiveTownIndex;
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern char ls_SaveSlotIndex;
extern char gm_DifficultyLevel[];
extern char ls_CurrentSaveTitle[];
typedef struct {
	int id;
	int pad;
} Peer;
extern Peer ls_NetSavePeerChecksums[8];
extern char* d2_VisitedBuilding;
extern char* d2_InteriorBuilding;
extern char* sv_SelectedBuilding;

char* m_alloc(int, char*);
void m_FreeTracked(void*);
unsigned int vfs_fwrite(void*, int, int, void*);
void gfx_UnpackPixelRgb(unsigned int, char*, char*, char*);
int gm_CalcPersonWealth(unsigned short);
int gm_AmountToUnits(int, unsigned char);

/* ADDRESS: GOLDTL 0x0051e490 */
/* ADDRESS: GOLDDETL 0x00507760 */
int ls_WriteSaveHeader(void* outputStream, int flags)
{
	char hdr[0x10];
	char town_name[0xf0];
	char zq[4];
	char b0;
	char b1;
	char b2;
	char b3;
	unsigned int save_version;
	unsigned int town_map_coordinates[2];

	unsigned int building_id;
	unsigned int tmp;
	char town_max_players;
	char player_count;
	char* preview_rgb;
	char* town_record;
	char* town_name_source;
	char* p;
	char* s;
	unsigned int r;
	int i;
	int j;
	int n;
	int no_building_id;

	no_building_id = -1;
	i = 0;
	*(int*) hdr = str_SCENARIO;
	*(int*) (hdr + 9) = 0;
	*(short*) (hdr + 0xd) = 0;
	*(int*) (hdr + 4) = g_6a23bc;
	hdr[8] = g_6a23c0;
	hdr[0xf] = 0;
	b0 = b1 = b2 = b3 = 0;
	building_id = no_building_id;
	ls_SaveVersion = 0x1005a;
	save_version = 0x1005a;
	preview_rgb = m_alloc(0xe100, str_ls_tmp);
	r = vfs_fwrite(&save_version, 4, 1, outputStream);
	if (r <= 0) {
		goto fail;
	}
	r = vfs_fwrite(&flags, 1, 1, outputStream);
	if (r <= 0) {
		goto fail;
	}
	town_record = &gm_TownTable[gm_ActiveTownIndex * 0x2f4];
	p = town_name;
	town_name_source = town_record;
	do {
		*p = *town_name_source;
		p++;
	} while (*town_name_source++ != 0);
	town_map_coordinates[0] = *(unsigned int*) (town_record + 0x40);
	tmp = *(unsigned int*) (town_record + 0x44);
	town_max_players = town_record[0x48];
	player_count = gm_PlayerCount;
	town_map_coordinates[1] = tmp;
	if (vfs_fwrite(town_name, 0x20, 1, outputStream) <= 0) {
		goto fail;
	}
	if (vfs_fwrite(town_map_coordinates, 8, 1, outputStream) <= 0) {
		goto fail;
	}
	if (vfs_fwrite(&town_max_players, 1, 1, outputStream) <= 0) {
		goto fail;
	}
	if (vfs_fwrite(&player_count, 1, 1, outputStream) <= 0) {
		goto fail;
	}
	if (vfs_fwrite(gm_GameTime, 0xe, 1, outputStream) <= 0) {
		goto fail;
	}
	if (gm_LocalPlayerSlot != 0xffff) {
		n = gm_LocalPlayerSlot;
		p = (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[n];
		if (vfs_fwrite(
				&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].name_030,
				0x10,
				1,
				outputStream
			) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(
				&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].name_040,
				0x10,
				1,
				outputStream
			) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].side, 1, 1, outputStream) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].value_054, 4, 1, outputStream) <=
			0) {
			goto fail;
		}
		if (vfs_fwrite(
				&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].stat_category,
				1,
				1,
				outputStream
			) <= 0) {
			goto fail;
		}
		if (vfs_fwrite(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].class_166, 1, 1, outputStream) <=
			0) {
			goto fail;
		}
		if (vfs_fwrite(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].mode, 1, 1, outputStream) <= 0) {
			goto fail;
		}
		tmp = gm_AmountToUnits(gm_CalcPersonWealth(gm_LocalPlayerSlot), gm_ActiveTownIndex);
		if (vfs_fwrite(&tmp, 4, 1, outputStream) <= 0) {
			goto fail;
		}
		s = &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].gender;
	}
	else {
		if (vfs_fwrite(hdr, 0x10, 1, outputStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&b1, 1, 1, outputStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&b3, 1, 1, outputStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&b0, 1, 1, outputStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(zq, 4, 1, outputStream) <= 0) {
			return 0;
		}
		s = &b2;
	}
	if (vfs_fwrite(s, 1, 1, outputStream) <= 0) {
	fail:
		return 0;
	}
	if (vfs_fwrite(&ls_SaveSlotIndex, 1, 1, outputStream) <= 0) {
		return 0;
	}
	if (d2_VisitedBuilding != 0) {
		building_id = *(unsigned int*) (d2_VisitedBuilding + 1);
	}
	else if (d2_InteriorBuilding != 0) {
		building_id = *(unsigned int*) (d2_InteriorBuilding + 1);
	}
	else {
		building_id = no_building_id;
	}
	vfs_fwrite(&building_id, 4, 1, outputStream);
	if (sv_SelectedBuilding != 0) {
		building_id = *(unsigned int*) (sv_SelectedBuilding + 2);
	}
	else {
		building_id = no_building_id;
	}
	vfs_fwrite(&building_id, 4, 1, outputStream);
	p = (char*) ls_NetSavePeerChecksums + 4;
	while ((int) p < (int) ((char*) ls_NetSavePeerChecksums + 0x44)) {
		vfs_fwrite(p, 4, 1, outputStream);
		p += 8;
	}
	tmp = 0x78;
	do {
		p = preview_rgb + i * 3 + 1;
		j = 0xa0;
		do {
			r = ls_SavePreviewPixels[i];
			gfx_UnpackPixelRgb(r, p - 1, p, p + 1);
			i = i + 1;
			p = p + 3;
			j = j - 1;
		} while (j != 0);
		tmp = tmp - 1;
	} while (tmp != 0);
	r = vfs_fwrite(preview_rgb, 0xe100, 1, outputStream);
	if (r <= 0) {
		return 0;
	}
	if (preview_rgb != 0) {
		m_FreeTracked(preview_rgb);
	}
	vfs_fwrite(gm_DifficultyLevel, 4, 1, outputStream);
	vfs_fwrite(ls_CurrentSaveTitle, 0x60, 1, outputStream);
	return 1;
}
