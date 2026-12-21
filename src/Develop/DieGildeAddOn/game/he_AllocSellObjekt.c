#pragma pack(push, 1)

typedef struct {
	int a;
	int b;
	int c;
	short d;
} S14b;

#pragma pack(pop)
/* SIZE 0xe */

int gm_RandomMod(int);
void he_FreeAction(void*);

/* ADDRESS: GOLDDE 0x00548b70 */
void he_AllocSellObjekt(void* record)
{
	*(S14b*) ((char*) record + 0x52) = *(S14b*) ((char*) record + 0x44);
	if ((short) gm_RandomMod(2) != 0) {
		he_FreeAction(record);
	}
}
