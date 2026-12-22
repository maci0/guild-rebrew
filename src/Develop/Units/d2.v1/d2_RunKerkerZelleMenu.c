typedef struct EntityIdRecord {
	int id;
	char rest[0x218];
} EntityIdRecord;

extern char gm_EntityIdField[];
extern unsigned short gm_LocalPlayerSlot;
extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt, d3_CurrentContextIndex;
extern char* txt_TextEntries[];
extern char str_dummy_EINGANG_ZELLE[], str_contact_ENTFUEHREN[], str_contact_LOESEGELD[], str_contact_AUSBRECHEN[];

extern char* gm_LookupEntityRecordById(int);
extern int ch_SpawnEntityCharacter(char*, int, int, int, int, char*);
extern void cm_RequestChrMoveToUniverse(int, int, int, char*);
void d2_ClearStatusTextSlots(void);
extern int main_RunFrameLoop(void (*)(char*, char*), int);
extern int RegisterStatusText(char*, int, int);
extern void d2_StartEntfuehrungDialog(char*);
extern void d2_RunLoesegeldDialog(char*);
extern void d2_AttemptThiefRescue(char*);
extern void ch_DestroyCharacter(int);

/* ADDRESS: GOLD 0x005a5d10 */
/* ADDRESS: GOLDDE 0x005a5bc0 */
/* ADDRESS: GOLDDETL 0x00593b40 */
/* ADDRESS: GOLDTL 0x005af140 */
void d2_RunKerkerZelleMenu(char* record, char* universe)
{
	char* entity;
	int abduct, ransom, rescue, created;
	int id;
	unsigned char kind;
	char* character;
	int destination;
	int clicked;

	abduct = 0;
	ransom = 0;
	rescue = 0;
	entity = 0;
	created = 0;
	id = *(int*) (record + 0x65);
	if (id != -1 && (entity = gm_LookupEntityRecordById(id)) != 0) {
		if (*(char**) (entity + 0x184) == 0 && (kind = entity[2]) != 6 && kind != 7) {
			created = ch_SpawnEntityCharacter(entity, d3_CurrentContextIndex, 0, 0, 0, str_dummy_EINGANG_ZELLE);
		}
		character = *(char**) (entity + 0x184);
		if (character != 0) {
			destination = *(int*) (universe + 2);
			if (*(int*) (character + 0x30) != destination) {
				cm_RequestChrMoveToUniverse(
					*(int*) (entity + 4),
					*(int*) (record + 1),
					destination,
					str_dummy_EINGANG_ZELLE
				);
			}
		}
	}

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunKerkerZelleMenu, 0x67fff)) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			abduct = RegisterStatusText(str_contact_ENTFUEHREN, (int) txt_TextEntries[6583], 0x16);
			ransom = RegisterStatusText(str_contact_LOESEGELD, (int) txt_TextEntries[6595], 0x16);
		}
		if (entity && ((EntityIdRecord*) gm_EntityIdField)[gm_LocalPlayerSlot].id == *(int*) (entity + 4) &&
			(unsigned char) entity[0x1b1] > 0) {
			rescue = RegisterStatusText(str_contact_AUSBRECHEN, (int) txt_TextEntries[16367], 0x16);
		}
		clicked = sv_ClickedObjekt;
		if (clicked != 0) {
			if (clicked == abduct) {
				d2_StartEntfuehrungDialog(record);
			}
			else if (clicked == ransom) {
				d2_RunLoesegeldDialog(record);
			}
			else if (clicked == rescue) {
				d2_AttemptThiefRescue(record);
			}
		}
	}

	if (created != 0 && entity != 0) {
		ch_DestroyCharacter(created);
		*(char**) (entity + 0x184) = 0;
	}
}
