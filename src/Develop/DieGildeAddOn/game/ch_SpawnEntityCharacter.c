#if defined(REBREW_GOLD)
extern int d3_CurrentContextIndex;
extern char str_sp_fmt_i[];

void d3_SelectSceneContext(int, int);
int d3_FindSceneObjectGold(char*, int, char*, char*);
void d3_TransformPoint(char*, char*, int*);
int gm_LookupPortraitSpec(unsigned int);
char* ch_CreateAtPosition(char*, float*);
int sprintf(char*, const char*, ...);
void d3_SetObjectRotation(char*, int*);
void d3_UpdateEntityTextureVariant(int*);
void ch_AssignHeadIcon(int*);
char* strcpy(char*, const char*);
/* ADDRESS: GOLD 0x004fbb80 */
/* ADDRESS: GOLDDE 0x004fbb80 */
int ch_SpawnEntityCharacter(char* entity, int sceneCtx, int* posPtr, int* rotPtr, int parentObj, int* dummyName)
{
	int savedContext;
	int found;
	float def[4];
	float opt[4];
	int* rot;
	int* pos;
	int dummy_or_head_set;
	char* character_asset_name;

	savedContext = d3_CurrentContextIndex;
	found = 0;
	def[0] = 0.0f;
	def[1] = 0.0f;
	def[2] = 0.0f;
	def[3] = 0.0f;
	pos = posPtr;
	if (pos == 0) {
		pos = (int*) def;
	}
	rot = rotPtr;
	if (rot == 0) {
		rot = (int*) def;
	}
	if (sceneCtx < 0) {
		return 0;
	}
	d3_SelectSceneContext(sceneCtx, 1);
	if (dummyName != 0) {
		dummy_or_head_set = (int) d3_FindSceneObjectGold((char*) parentObj, 0x100, (char*) 0, (char*) dummyName);
		if (dummy_or_head_set != 0) {
			found = 1;
		}
	}
	if (found || pos != 0 || rot != 0) {
		if (found) {
			d3_TransformPoint((char*) dummy_or_head_set, (char*) dummy_or_head_set + 0x4c, (int*) opt);
		}
		else {
			*(int*) &opt[0] = pos[0];
			*(int*) &opt[1] = pos[1];
			*(int*) &opt[2] = pos[2];
		}
		dummy_or_head_set = gm_LookupPortraitSpec(*(unsigned short*) entity);
		if (dummy_or_head_set != 0) {
			character_asset_name = (char*) (dummy_or_head_set + 4);
			*(char**) (entity + 0x184) = ch_CreateAtPosition(character_asset_name, opt);
			if (*(char**) (entity + 0x184) != 0) {
				sprintf(*(char**) (*(char**) (entity + 0x184) + 0x34), str_sp_fmt_i, *(int*) (entity + 4));
				*(void**) (*(char**) (*(char**) (entity + 0x184) + 0x34) + 0x200) = (void*) entity;
				*(int*) (*(char**) (*(char**) (entity + 0x184) + 0x34) + 0x48) = *(unsigned short*) entity | 0x3000000;
				if (rotPtr != 0) {
					d3_SetObjectRotation(*(char**) (*(char**) (entity + 0x184) + 0x34), rotPtr);
				}
				strcpy(entity + 0x1f4, character_asset_name);
				d3_UpdateEntityTextureVariant((int*) entity);
				ch_AssignHeadIcon((int*) entity);
			}
		}
	}
	d3_SelectSceneContext(savedContext, 1);
	return *(int*) (entity + 0x184);
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

void d3_SelectSceneContext(int, int);
int d3_FindSceneObject(int rootObj, int flags, int matchPtr, int* matchName);
void d3_TransformPoint(char*, char*, int*);
int gm_SelectEntityHeadSet(int);
char* ch_CreateAtPosition(char*, float*);
void d3_SetObjectRotation(char*, int*);
void d3_UpdateEntityTextureVariant(char*);
void ch_AssignHeadIcon(char*);

/* ADDRESS: GOLDTL 0x004fe2e0 */
/* ADDRESS: GOLDDETL 0x004e9d60 */
int ch_SpawnEntityCharacter(char* entity, int sceneCtx, int* posPtr, int* rotPtr, int parentObj, int* dummyName)
{
	int savedContext;
	int found;
	float def[4];
	float opt[4];
	int* rot;
	int* pos;
	int dummy_or_head_set;
	char* character_asset_name;

	savedContext = d3_CurrentContextIndex;
	found = 0;
	def[0] = 0.0f;
	def[1] = 0.0f;
	def[2] = 0.0f;
	def[3] = 0.0f;
	pos = posPtr;
	if (pos == 0) {
		pos = (int*) def;
	}
	rot = rotPtr;
	if (rot == 0) {
		rot = (int*) def;
	}
	if (sceneCtx < 0) {
		return 0;
	}
	d3_SelectSceneContext(sceneCtx, 1);
	if (dummyName != 0) {
		dummy_or_head_set = d3_FindSceneObject(parentObj, 0x100, 0, dummyName);
		if (dummy_or_head_set != 0) {
			found = 1;
		}
	}
	if (found || pos != 0 || rot != 0) {
		if (found) {
			d3_TransformPoint((char*) dummy_or_head_set, (char*) dummy_or_head_set + 0x4c, (int*) opt);
		}
		else {
			*(int*) &opt[0] = pos[0];
			*(int*) &opt[1] = pos[1];
			*(int*) &opt[2] = pos[2];
		}
		dummy_or_head_set = gm_SelectEntityHeadSet(*(unsigned short*) entity);
		if (dummy_or_head_set != 0) {
			character_asset_name = (char*) (dummy_or_head_set + 4);
			*(char**) (entity + 0x184) = ch_CreateAtPosition(character_asset_name, opt);
			if (*(char**) (entity + 0x184) != 0) {
				sprintf(*(char**) (*(char**) (entity + 0x184) + 0x34), str_sp_fmt_i, *(int*) (entity + 4));
				*(void**) (*(char**) (*(char**) (entity + 0x184) + 0x34) + 0x204) = entity;
				*(int*) (*(char**) (*(char**) (entity + 0x184) + 0x34) + 0x48) = *(unsigned short*) entity | 0x3000000;
				if (rotPtr != 0) {
					d3_SetObjectRotation(*(char**) (*(char**) (entity + 0x184) + 0x34), rotPtr);
				}
				strcpy(entity + 0x1f4, character_asset_name);
				d3_UpdateEntityTextureVariant(entity);
				ch_AssignHeadIcon(entity);
			}
		}
	}
	d3_SelectSceneContext(savedContext, 1);
	return *(int*) (entity + 0x184);
}
#endif
