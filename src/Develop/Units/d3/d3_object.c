#include "d3_object.h"
#include "../m_alloc/m_alloc.h"
#include "d3_camera.h"

#ifdef REBREW_GOLD
void d3_ClearObjectDrawRecord(char*);
#else
typedef struct D3_RELEASE_COL {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} D3_RELEASE_COL;

typedef struct D3_RELEASE_SLOT {
	char* name;
	int rest[30];
} D3_RELEASE_SLOT;

typedef void (* D3_MODEL_RELEASE_FN)(char*);

void d3_ChangeObjectTransparency(int, char*, D3_RELEASE_COL);
void d3_ReleaseObjectResources(char*);
#endif

#ifdef REBREW_GOLD
int d3_DisposeObject(int);
#else
void d3_DisposeObject(char*);
#endif

/* Inferred name and placement; this removes a list node, not its hierarchy. */
/* ADDRESS: GOLDDE 0x00432a40 */
void d3_RemoveObjectFromList(D3_OBJECT* object)
{
    switch (object->art) {
    case 3:
        if (d3_ActiveCamera == (char*) object) {
            d3_ActiveCamera = 0;
        }
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        object->naechstes->voriges = object->voriges;
        object->voriges->naechstes = object->naechstes;
        break;
    }
    object->flags0 &= ~2;
}

#ifndef REBREW_GOLD
/* ADDRESS: GOLDTL 0x00439c90 */
/* ADDRESS: GOLDDE 0x00432ba0 */
void d3_ReleaseObjectResources(char* o)
{
	D3_RELEASE_COL col;
	int i;
	D3_RELEASE_SLOT* slots;

	if (*(unsigned char*) (o + 0x49c) < 0xff || (o[0x49e] & 1) != 0) {
		*(int*) &col = 0;
		col.c = 0;
		col.a = 0xff;
		d3_ChangeObjectTransparency(*(int*) (o + 0x320), o, col);
	}
	*(int*) (o + 0x310) = 0;
	*(int*) (o + 0x314) = 0;
	if (*(int**) (o + 0x31c) != 0) {
		if (*(char**) (o + 0x318) != 0) {
			for (i = 0; i < *(int*) (*(char**) (o + 0x318) + 0x1e4); i++) {
				if ((*(int**) (o + 0x31c))[i] != 0) {
					d3_ReleaseTexture((*(int**) (o + 0x31c))[i]);
				}
			}
		}
		m_FreeTracked(*(int**) (o + 0x31c));
		*(int**) (o + 0x31c) = 0;
	}
	if (*(char**) (o + 0x318) != 0) {
		(*(D3_MODEL_RELEASE_FN*) (*(char**) (o + 0x318) + 0x1ec))(*(char**) (o + 0x318));
		*(char**) (o + 0x318) = 0;
	}
	slots = (D3_RELEASE_SLOT*) (o + 0x390);
	for (i = 0; i < 3; i++) {
		if (slots[i].name != 0) {
			d3_ReleaseAnim(slots[i].name, 0);
			slots[i].name = 0;
		}
	}
}
#endif

/* Inferred name and placement; native draw-part providers remain separate. */
/* ADDRESS: GOLDDE 0x00432c90 */
void d3_CleanupObjectDrawData(D3_OBJECT* object)
{
	int i;

	if (object->zeichendaten != 0) {
		for (i = 0; i < object->zeichendaten->teile_anzahl; i++) {
#ifdef REBREW_GOLD
			d3_ClearObjectDrawRecord((char*) &object->zeichendaten->teile[i]);
#else
			d3_ReleaseObjectResources((char*) &object->zeichendaten->teile[i]);
#endif
		}
#ifdef REBREW_GOLD
		d3_ClearObjectDrawRecord((char*) &object->zeichendaten->teile[3]);
#else
		d3_ReleaseObjectResources((char*) &object->zeichendaten->teile[3]);
#endif
		object->zeichendaten->teile_anzahl = 0;
		m_FreeTracked(object->zeichendaten);
		object->zeichendaten = 0;
	}
	object->kontext = 0;
}

/* ADDRESS: GOLDDE 0x00432fb0 */
void d3_UnlinkObject(D3_OBJECT* object)
{
	if (object->naechstes != 0) {
		object->naechstes->voriges = object->voriges;
		if (object->voriges != 0) {
			object->voriges->naechstes = object->naechstes;
		} else if (object->eltern->kinder == object) {
			object->eltern->kinder = object->naechstes;
		}
	} else {
		if (object->voriges != 0) {
			object->voriges->naechstes = 0;
		} else if (object->eltern->kinder == object) {
			object->eltern->kinder = 0;
		}
	}
	object->eltern = 0;
	object->voriges = 0;
	object->naechstes = 0;
	object->flags0 &= ~2;
}

/* ADDRESS: GOLDDE 0x0043b030 */
char d3_DestroyObject(D3_OBJECT* object)
{
	if (object != 0) {
		d3_UnlinkObject(object);
#ifdef REBREW_GOLD
		d3_DisposeObject((int) object);
#else
		d3_DisposeObject((char*) object);
#endif
		return 1;
	}
	return 0;
}

/* Inferred auxiliary cleanup; per-record providers retain their native identities. */
#ifdef REBREW_GOLD
void d3_ReleaseResourceSlot(char*);
#else
void d3_ReleaseMeshSlotTextures(char*);
#endif
/* ADDRESS: GOLDDE 0x0044c340 */
void d3_CleanupObjectAuxSlots(D3_OBJECT* object)
{
    int i;
    if (object->zusatz_flag && object->zeichendaten != 0) {
        for (i = 0; i < 4; i++) {
            if (object->zeichendaten->zusatz[i].unbekannt_000 != 0) {
#ifdef REBREW_GOLD
                d3_ReleaseResourceSlot((char*) &object->zeichendaten->zusatz[i]);
#else
                d3_ReleaseMeshSlotTextures((char*) &object->zeichendaten->zusatz[i]);
#endif
                object->zeichendaten->zusatz[i].objekt = 0;
                object->zeichendaten->zusatz[i].unbekannt_a = 0;
                object->zeichendaten->zusatz[i].unbekannt_b = 0;
                object->zeichendaten->zusatz[i].unbekannt_c = 0;
            }
        }
    }
}
