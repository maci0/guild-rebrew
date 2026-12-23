#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/display_adapter_info.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

extern DISPLAY_ADAPTER_INFO* d3_DisplayAdapterTable;

/* ADDRESS: GOLDTL 0x0041a2c0 */
/* ADDRESS: GOLDDETL 0x00418000 */
void d3_RemoveDisplayAdapter(int idx)
{
	m_FreeTracked(d3_DisplayAdapterTable[idx].modes);
	d3_DisplayAdapterTable[idx].modes = 0;
	if (--d3_DisplayAdapterCount != 0) {
		m_FreeTracked(d3_DisplayAdapterTable[idx].modes);
		d3_DisplayAdapterTable[idx].modes = 0;
		memmove(
			&d3_DisplayAdapterTable[idx],
			&d3_DisplayAdapterTable[idx + 1],
			d3_DisplayAdapterCount * sizeof(DISPLAY_ADAPTER_INFO) - idx * sizeof(DISPLAY_ADAPTER_INFO)
		);
		return;
	}
	m_FreeTracked(d3_DisplayAdapterTable);
	d3_DisplayAdapterTable = 0;
}
