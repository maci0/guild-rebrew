/* clang-format off */
#include "Develop/Units/d3/display_adapter_info.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdlib.h>
#include <string.h>
/* clang-format on */
/* d3_Direct3D8 and d3_DisplayAdapterCount come from d3_object.h.
 * d3_DisplayAdapterTable has no canonical header yet. */
extern DISPLAY_ADAPTER_INFO* d3_DisplayAdapterTable;

/* Display mode record enumerated for one adapter. */
typedef struct {
	unsigned int width;
	unsigned int height;
	unsigned int refresh;
	unsigned int format;
} MODE8;

typedef int(__stdcall* ADAPTERCOUNTFN)(void*);
typedef int(__stdcall* ADAPTERIDENTFN)(void*, unsigned int, unsigned int, void*);
typedef int(__stdcall* MODECOUNTFN)(void*, unsigned int);
typedef int(__stdcall* ENUMMODEFN)(void*, unsigned int, unsigned int, void*);
typedef int(__stdcall* DISPLAYMODEFN)(void*, unsigned int, void*);
typedef int(__stdcall* CHECKTYPEFN)(void*, unsigned int, unsigned int, unsigned int, unsigned int, int);
typedef int(__stdcall* CHECKFORMATFN)(
	void*,
	unsigned int,
	unsigned int,
	unsigned int,
	unsigned int,
	unsigned int,
	unsigned int
);
typedef int(__stdcall* CHECKDSMATCHFN)(void*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
typedef int(__stdcall* GETCAPSFN)(void*, unsigned int, unsigned int, void*);

extern void* __stdcall Direct3DCreate8(unsigned int version);
extern int d3_CompareDisplayModes(const void* a, const void* b);

#define D3D d3_Direct3D8
#define ADAPTERS ((char*) d3_DisplayAdapterTable)
#define ADAPTERCOUNT d3_DisplayAdapterCount
#define VTBL(off) (*(int*) (*(int*) D3D + (off)))
#define MODES ((int*) (*(int*) (ADAPTERS + offset + 0x504)))
#define MODECOUNT (*(unsigned int*) (ADAPTERS + offset + 0x500))
#define MODEAT(k) ((unsigned int*) ((char*) MODES + (k) * 0x10))

/* ADDRESS: GOLDTL 0x0041a380 */
/* ADDRESS: GOLDDETL 0x004180c0 */
int d3_EnumerateDisplayAdapters(unsigned int minWidth, unsigned int minHeight, unsigned char windowed)
{
	MODE8 cur;
	unsigned char reliable;
	unsigned int i;
	unsigned int offset;
	unsigned int m;
	unsigned int i2;
	unsigned int j;
	unsigned int fmt;
	int r;

	if (D3D == 0) {
		r = (int) Direct3DCreate8(0xdc);
		D3D = (void*) r;
		if (r == 0) {
			goto done;
		}
	}
	while (ADAPTERCOUNT > 0) {
		d3_RemoveDisplayAdapter(0);
	}
	ADAPTERCOUNT = ((ADAPTERCOUNTFN) VTBL(0x10))((void*) D3D);
	d3_DisplayAdapterTable = m_alloc(ADAPTERCOUNT * 0x508, "dd:AdapterInfo");
	i = 0;
	if (i < ADAPTERCOUNT) {
		offset = 0;
		do {
			((ADAPTERIDENTFN) VTBL(0x14))((void*) D3D, i, 2, (ADAPTERS + offset));
			((GETCAPSFN) VTBL(0x34))((void*) D3D, i, 1, (offset + ADAPTERS + 0x42c));
			((DISPLAYMODEFN) VTBL(0x20))((void*) D3D, i, &cur);
			reliable = (~(*(unsigned int*) (ADAPTERS + offset + 0x450) >> 15) & 1);
			MODECOUNT = ((MODECOUNTFN) VTBL(0x18))((void*) D3D, i);
			*(int*) (ADAPTERS + offset + 0x504) = (int) m_alloc(MODECOUNT * 0x10, "dd:ModeInfo");
			m = 0;
			while (m < MODECOUNT) {
				((ENUMMODEFN) VTBL(0x1c))((void*) D3D, i, m, (void*) MODEAT(m));
				m++;
			}
			for (i2 = 0; i2 < MODECOUNT; i2++) {
				for (j = i2 + 1; j < MODECOUNT; j++) {
					if (MODEAT(i2)[3] == MODEAT(j)[3] && MODEAT(i2)[0] == MODEAT(j)[0] &&
						MODEAT(i2)[1] == MODEAT(j)[1]) {
						--MODECOUNT;
						memmove((void*) MODEAT(j), (void*) (MODEAT(j) + 4), (MODECOUNT - j) * 0x10);
						j--;
					}
				}
				if (MODEAT(i2)[0] < minWidth || MODEAT(i2)[1] < minHeight ||
					(fmt = MODEAT(i2)[3], ((CHECKTYPEFN) VTBL(0x24))((void*) D3D, i, 1, fmt, fmt, windowed)) < 0 ||
					(windowed && MODEAT(i2)[3] != cur.format)) {
					--MODECOUNT;
					memmove((void*) MODEAT(i2), (void*) (MODEAT(i2) + 4), (MODECOUNT - i2) * 0x10);
					i2--;
					continue;
				}
				MODEAT(i2)[2] = 0;
				if (reliable) {
					if (((CHECKFORMATFN) VTBL(0x28))((void*) D3D, i, 1, MODEAT(i2)[3], 2, 1, 0x47) >= 0 &&
						((CHECKDSMATCHFN) VTBL(0x30))((void*) D3D, i, 1, MODEAT(i2)[3], MODEAT(i2)[3], 0x47) >= 0) {
						MODEAT(i2)[2] = 0x47;
					}
					else if (
						((CHECKFORMATFN) VTBL(0x28))((void*) D3D, i, 1, MODEAT(i2)[3], 2, 1, 0x4d) >= 0 &&
						((CHECKDSMATCHFN) VTBL(0x30))((void*) D3D, i, 1, MODEAT(i2)[3], MODEAT(i2)[3], 0x4d) >= 0
					) {
						MODEAT(i2)[2] = 0x4d;
					}
					else if (
						((CHECKFORMATFN) VTBL(0x28))((void*) D3D, i, 1, MODEAT(i2)[3], 2, 1, 0x50) < 0 ||
						((CHECKDSMATCHFN) VTBL(0x30))((void*) D3D, i, 1, MODEAT(i2)[3], MODEAT(i2)[3], 0x50) >= 0
					) {
						--MODECOUNT;
						memmove((void*) MODEAT(i2), (void*) (MODEAT(i2) + 4), (MODECOUNT - i2) * 0x10);
						i2--;
						continue;
					}
					else {
						MODEAT(i2)[2] = 0x50;
					}
				}
			}
			qsort((void*) MODES, MODECOUNT, 0x10, d3_CompareDisplayModes);
			i++;
			offset += 0x508;
		} while (i < ADAPTERCOUNT);
	}
	for (i = 0, offset = 0; i < ADAPTERCOUNT; i++, offset += 0x508) {
		if ((windowed && !(*(unsigned int*) (ADAPTERS + offset + 0x438) & 0x80000)) ||
			*(unsigned int*) (ADAPTERS + offset + 0x500) == 0) {
			d3_RemoveDisplayAdapter(i);
			i--;
			offset -= 0x508;
		}
	}
done:
	return (int) ADAPTERCOUNT;
}
