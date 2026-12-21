#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_floor_material.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

void d3_ReleaseSceneResourceRef(void*);

#define SLOT(p, off) (*(void**) ((char*) (p) + (off)))

/* ADDRESS: GOLD 0x0043ff90 */
/* ADDRESS: GOLDDE 0x0043ff90 */
void d3_DestroyFloor(char* scene)
{
	int i;
	int j;
	char* rec;
	char* row;
	void** q;

	row = scene + 0x30;
	for (i = 8; i != 0; i--) {
		q = (void**) row;
		for (j = 3; j != 0; j--) {
			if (*q != 0) {
				m_FreeTracked(*q);
				*q = 0;
			}
			q += 8;
		}
		row += 4;
	}
	rec = scene + 0x108;
	for (i = 8; i != 0; i--) {
		for (j = 8; j != 0; j--) {
			m_FreeTracked(SLOT(rec, -0x10));
			SLOT(rec, -0x10) = 0;
			m_FreeTracked(SLOT(rec, 0));
			SLOT(rec, 0) = 0;
			m_FreeTracked(SLOT(rec, 8));
			SLOT(rec, 8) = 0;
			m_FreeTracked(SLOT(rec, 0x14));
			SLOT(rec, 0x14) = 0;
			if (*(unsigned char*) (rec + 0x38)) {
				m_FreeTracked(SLOT(rec, 0xc));
				SLOT(rec, 0xc) = 0;
				m_FreeTracked(SLOT(rec, -0xc));
				SLOT(rec, -0xc) = 0;
				m_FreeTracked(SLOT(rec, 4));
				SLOT(rec, 4) = 0;
			}
			rec += 0x64;
		}
	}
	if (SLOT(scene, 0x10) != 0) {
		m_FreeTracked(SLOT(scene, 0x10));
		SLOT(scene, 0x10) = 0;
	}
	if (SLOT(scene, 0x14) != 0) {
		m_FreeTracked(SLOT(scene, 0x14));
		SLOT(scene, 0x14) = 0;
	}
	if (SLOT(scene, 0x18) != 0) {
		m_FreeTracked(SLOT(scene, 0x18));
		SLOT(scene, 0x18) = 0;
	}
	if (SLOT(scene, 0x1c) != 0) {
		m_FreeTracked(SLOT(scene, 0x1c));
		SLOT(scene, 0x1c) = 0;
	}
	if (SLOT(scene, 0x20) != 0) {
		m_FreeTracked(SLOT(scene, 0x20));
		SLOT(scene, 0x20) = 0;
	}
	if (((D3_FLOOR_GOLD*) scene)->waterRegions.vp != 0) {
		for (i = 0; i < ((volatile D3_FLOOR_GOLD*) scene)->waterRegionCount; i++) {
			d3_ReleaseSceneResourceRef(((D3_FLOOR_MATERIAL*) ((char*) ((D3_FLOOR_GOLD*) scene)->waterRegions.vp +
															  i * sizeof(D3_FLOOR_MATERIAL)))
										   ->base_texture);
		}
		m_FreeTracked(((D3_FLOOR_GOLD*) scene)->waterRegions.vp);
		((D3_FLOOR_GOLD*) scene)->waterRegions.vp = 0;
	}
	for (i = 3; i != 0; i--) {
		if (SLOT(scene, 0x24 + (3 - i) * 4) != 0) {
			m_FreeTracked(SLOT(scene, 0x24 + (3 - i) * 4));
			SLOT(scene, 0x24 + (3 - i) * 4) = 0;
		}
	}
	d3_ResetFloorTileCache();
	m_FreeTracked(scene);
}
