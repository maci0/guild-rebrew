#ifndef CH_ACTION_H
#define CH_ACTION_H

/* Inferred action record; field meanings and names remain provisional. */
typedef struct CH_ACTION CH_ACTION;

struct CH_ACTION {
	void (*ausfuehren)(CH_ACTION* t);
	void (*abschluss)(CH_ACTION* t);
	unsigned char stufe;
	char art;
	char pad0a[2];
	int zustand;
	unsigned char merkmale;
	char pad11[3];
	char* besitzer;
	char pad18[0x24 - 0x18];
	CH_ACTION* vorherige;
	CH_ACTION* naechste;
	char pad2c[4];
	int parameter;
	int unbekannt_034;
	int unbekannt_038;
	char pad3c[0xf0 - 0x3c];
	char name[0x40];
	char name_2[0x40];
	int unbekannt_170;
	int unbekannt_174;
	float unbekannt_178;
	char pad17c[0x190 - 0x17c];
	unsigned char cancel_requested;
	char pad191[3];
};

int ch_UpdateAction(char* object);
void ch_StandUp(unsigned char* object);

#ifndef REBREW_SERVER
CH_ACTION* ch_CreateAction(char* e);
#endif

#ifndef REBREW_SERVER
int ch_DropObject(char* e, const char* name, const char* name2, int param);
#endif

#ifndef REBREW_SERVER
int ch_CheckForCollision(char* self, char** out);
#endif

#ifndef REBREW_SERVER
void ch_RunQueuedAniScript(char* task);
#endif
char* ch_AttachEntityGfxScript(char* ent, int script_id);
int ch_GetNewPath(int character, int blocker_count, int* blockers);
int ch_ConvertGridPointToCharacterGrid(
	int grid_x,
	int grid_y,
	int grid_z,
	int grid_context,
	int* out_grid_x,
	int* out_grid_y
);
int ch_GenerateNearbyWalkablePoints(float* position, int count, float* out);
int ch_3DToMap(float* grid_origin, float* world_position, int* out_grid_x, int* out_grid_z);
void ch_CollectContextCharacters(char* building);
char* ch_WalkToDummy(char* owner, char* e);
char ch_FindUnblocked(char* map, float* from, float* to, int x, int y, int* outX, int* outY, int maxRows, int flags);
char* ch_AttachAni(char* obj, char* name, unsigned char force);

#endif
