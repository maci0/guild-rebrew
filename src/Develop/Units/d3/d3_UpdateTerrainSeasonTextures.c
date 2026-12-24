extern int d3_CurrentFloor;
extern char gm_GameTime[];

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_floor_gold.h"
typedef D3_FLOOR_GOLD FLOOR_TEXTURE_VIEW;
#else
#include "Develop/Units/d3/d3_floor_tl.h"
typedef D3_FLOOR_TL FLOOR_TEXTURE_VIEW;
#endif

int gm_GetSeason(char*);
char* strstr(char*, char*);
int sprintf(char*, const char*, ...);
int d3_ResolveTexturePath(char*);
#include "Develop/Units/d3/client_scene_loader.h"

/* ADDRESS: GOLDTL 0x00516040 */
/* ADDRESS: GOLDDETL 0x00500ab0 */
/* ADDRESS: GOLDDE 0x005128d0 */
void d3_UpdateTerrainSeasonTextures(void)
{
	char buf[0x80];
	char name[0x80];
	int mode;
	int found;
	int i;
	char* p;
	char* q;
	char* s;
	unsigned int offset;
	char byte;

	mode = gm_GetSeason(gm_GameTime);
	if (d3_CurrentFloor == 0) {
		return;
	}
	if (mode == 3) {
		found = 0;
		for (i = 0; !found && i < 8; i++) {
			if (((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames[i * 0x40] != 0 &&
				strstr((((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40), "_SNOW") != 0) {
				found = 1;
			}
		}
		if (found) {
			return;
		}
		for (i = 0; i < 8; i++) {
			p = (((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40);
			if (*p == 0) {
				continue;
			}
			s = p;
			offset = (unsigned int) buf - (unsigned int) s;
			do {
				byte = *s;
				*(char*) ((unsigned int) s + offset) = byte;
				s++;
			} while (byte != 0);
			q = strstr(buf, "_FRUEHLING");
			if (q == 0) {
				q = strstr(buf, "_HERBST");
				if (q == 0) {
					q = strstr(buf, "_SNOW");
				}
			}
			if (q != 0) {
				*q = 0;
			}
			sprintf(name, "%s_SNOW", buf);
			if (d3_ResolveTexturePath(name) != 0) {
				d3_ReloadFloorTextureSlot((char*) d3_CurrentFloor, (int) name, i);
			}
			else {
				d3_ReloadFloorTextureSlot((char*) d3_CurrentFloor, (int) buf, i);
			}
		}
		return;
	}
	if (mode == 2) {
		found = 0;
		for (i = 0; !found && i < 8; i++) {
			if (((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames[i * 0x40] != 0 &&
				strstr((((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40), "_HERBST") != 0) {
				found = 1;
			}
		}
		if (found) {
			return;
		}
		for (i = 0; i < 8; i++) {
			p = (((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40);
			if (*p == 0) {
				continue;
			}
			s = p;
			offset = (unsigned int) buf - (unsigned int) s;
			do {
				byte = *s;
				*(char*) ((unsigned int) s + offset) = byte;
				s++;
			} while (byte != 0);
			q = strstr(buf, "_FRUEHLING");
			if (q == 0) {
				q = strstr(buf, "_HERBST");
				if (q == 0) {
					q = strstr(buf, "_SNOW");
				}
			}
			if (q != 0) {
				*q = 0;
			}
			sprintf(name, "%s_HERBST", buf);
			if (d3_ResolveTexturePath(name) != 0) {
				d3_ReloadFloorTextureSlot((char*) d3_CurrentFloor, (int) name, i);
			}
			else {
				d3_ReloadFloorTextureSlot((char*) d3_CurrentFloor, (int) buf, i);
			}
		}
		return;
	}
	if (mode == 0) {
		found = 0;
		for (i = 0; !found && i < 8; i++) {
			if (((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames[i * 0x40] != 0 &&
				strstr((((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40), "_FRUEHLING") != 0) {
				found = 1;
			}
		}
		if (found) {
			return;
		}
		for (i = 0; i < 8; i++) {
			p = (((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40);
			if (*p == 0) {
				continue;
			}
			s = p;
			offset = (unsigned int) buf - (unsigned int) s;
			do {
				byte = *s;
				*(char*) ((unsigned int) s + offset) = byte;
				s++;
			} while (byte != 0);
			q = strstr(buf, "_FRUEHLING");
			if (q == 0) {
				q = strstr(buf, "_HERBST");
				if (q == 0) {
					q = strstr(buf, "_SNOW");
				}
			}
			if (q != 0) {
				*q = 0;
			}
			sprintf(name, "%s_FRUEHLING", buf);
			if (d3_ResolveTexturePath(name) != 0) {
				d3_ReloadFloorTextureSlot((char*) d3_CurrentFloor, (int) name, i);
			}
			else {
				d3_ReloadFloorTextureSlot((char*) d3_CurrentFloor, (int) buf, i);
			}
		}
		return;
	}
	if (mode == 1) {
		found = 0;
		for (i = 0; !found && i < 8; i++) {
			if (((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames[i * 0x40] != 0 &&
				(strstr((((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40), "_FRUEHLING") != 0 ||
				 strstr((((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40), "_HERBST") != 0 ||
				 strstr((((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40), "_SNOW") != 0)) {
				found = 1;
			}
		}
		if (found == 0) {
			return;
		}
		for (i = 0; i < 8; i++) {
			p = (((FLOOR_TEXTURE_VIEW*) d3_CurrentFloor)->textureNames + i * 0x40);
			if (*p == 0) {
				continue;
			}
			s = p;
			offset = (unsigned int) buf - (unsigned int) s;
			do {
				byte = *s;
				*(char*) ((unsigned int) s + offset) = byte;
				s++;
			} while (byte != 0);
			q = strstr(buf, "_FRUEHLING");
			if (q == 0) {
				q = strstr(buf, "_HERBST");
				if (q == 0) {
					q = strstr(buf, "_SNOW");
				}
			}
			if (q != 0) {
				*q = 0;
				if (d3_ResolveTexturePath(buf) != 0) {
					d3_ReloadFloorTextureSlot((char*) d3_CurrentFloor, (int) buf, i);
				}
			}
		}
	}
}
unsigned char _dpad_6b8300[376];
