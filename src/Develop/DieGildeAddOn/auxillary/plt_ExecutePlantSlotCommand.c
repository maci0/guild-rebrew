extern int g_633444;
#include "Develop/Units/net/nt_connection.h"
extern int g_6f0748;
extern unsigned char* g_7e3f30;
extern signed char g_76fa60[];

int plt_CheckZoneAvailability(void*, unsigned int, unsigned int, unsigned int);
char* plt_FindRecord(void*, unsigned int, unsigned int);
char* plt_SetPlantMapSlot(void* tab, unsigned int map_x, unsigned int map_y, int id, unsigned int mode);
char* plt_FindPlantInfo(int);
char* gm_StartFilteredEntitySearch(int, ...);
void d3_SelectSceneContext(int, int);
char d3_DestroyObject(void*);
void init_SetPflanzenMap(char*, int);
/* ADDRESS: GOLD 0x004c9520 */
/* ADDRESS: GOLDTL 0x004ca0c0 */
/* ADDRESS: GOLDDETL 0x004b78a0 */
/* ADDRESS: GOLDDE 0x004c9520 */
int plt_ExecutePlantSlotCommand(int cmd, char* result)
{
	char status;
	char* entity;
	char* rec;
	char* found;
	int needs_create;
	int saved;

	saved = g_633444;
	status = '\x02';
	found = (char*) 0x0;
	needs_create = 0;

	if (nt_ClientSocket != -1) {
		g_6f0748 = *(int*) (cmd + 0x10);
	}
	entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x14));
	if (entity != 0) {
		rec = plt_FindPlantInfo((int) *(unsigned short*) (cmd + 0x1a));

		if ((rec == (char*) 0x0) || (*(unsigned char*) (cmd + 0x1c) != 0) ||
			(plt_CheckZoneAvailability(
				 *(void**) (entity + 0x71),
				 *(unsigned char*) (cmd + 0x18),
				 *(unsigned char*) (cmd + 0x19),
				 (unsigned char) rec[0x42]
			 ) != 0)) {
			needs_create = 1;
		}

		if (*(unsigned char*) (cmd + 0x1c) != 0) {
			found = plt_FindRecord(
				*(void**) (entity + 0x71),
				*(unsigned char*) (cmd + 0x18),
				*(unsigned char*) (cmd + 0x19)
			);
			if ((found != (char*) 0x0) && (*(int*) (found + 0x10) != -1)) {
				return 1;
			}
		}
		else if (*(int*) (cmd + 0x1d) != -1) {
			found = plt_FindRecord(
				*(void**) (entity + 0x71),
				*(unsigned char*) (cmd + 0x18),
				*(unsigned char*) (cmd + 0x19)
			);
			if (found != (char*) 0x0 && *(int*) (found + 0x10) == *(int*) (cmd + 0x1d)) {
				d3_SelectSceneContext(
					(int) g_76fa60
						[((unsigned char*) g_7e3f30 + *(unsigned char*) entity)[*(unsigned char*) entity * 0x24c]],
					1
				);
				d3_DestroyObject(*(void**) (found + 0x14));
				*(void**) (found + 0x14) = 0;
				init_SetPflanzenMap(found, 0);
				*(int*) (found + 0x10) = -1;
				d3_SelectSceneContext(saved, 1);
			}
			if (result == (char*) 0x0) {
				return 0;
			}
			*(char**) (result + 6) = found;
			*result = '\x01';
			result[1] = '\x05';
			return 0;
		}

		if (needs_create != 0) {
			d3_SelectSceneContext(
				(int)
					g_76fa60[((unsigned char*) g_7e3f30 + *(unsigned char*) entity)[*(unsigned char*) entity * 0x24c]],
				1
			);
			found = plt_SetPlantMapSlot(
				*(void**) (entity + 0x71),
				*(unsigned char*) (cmd + 0x18),
				*(unsigned char*) (cmd + 0x19),
				*(unsigned short*) (cmd + 0x1a),
				*(unsigned char*) (cmd + 0x1c)
			);
			d3_SelectSceneContext(saved, 1);
		}

		if (found != (char*) 0x0) {
			status = '\x01';
			*(int*) (found + 4) = *(int*) (entity + 1);
			if (*(unsigned char*) (cmd + 0x1c) != 0) {
				*(int*) (found + 0x10) = *(int*) (cmd + 0x1d);
			}
		}
	}

	if (result != (char*) 0x0) {
		*(char**) (result + 6) = found;
		*result = status;
		result[1] = '\x05';
	}

	return 0;
}
