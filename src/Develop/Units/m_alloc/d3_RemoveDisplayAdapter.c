#include "Develop/Units/d3/display_adapter_info.h"
#include "Develop/Units/m_alloc/m_alloc.h"

extern DISPLAY_ADAPTER_INFO* d3_DisplayAdapterTable;
extern unsigned int d3_DisplayAdapterCount;
void* __cdecl memmove(void* dst, const void* src, unsigned int n);

/* ADDRESS: GOLDDE 0x00418000 */
void __cdecl d3_RemoveDisplayAdapter(int idx)
{
	m_FreeTracked(d3_DisplayAdapterTable[idx].data);
	d3_DisplayAdapterTable[idx].data = 0;
	if (--d3_DisplayAdapterCount != 0) {
		m_FreeTracked(d3_DisplayAdapterTable[idx].data);
		d3_DisplayAdapterTable[idx].data = 0;
		memmove(&d3_DisplayAdapterTable[idx], &d3_DisplayAdapterTable[idx + 1], d3_DisplayAdapterCount * sizeof(DISPLAY_ADAPTER_INFO) - idx * sizeof(DISPLAY_ADAPTER_INFO));
		return;
	}
	m_FreeTracked(d3_DisplayAdapterTable);
	d3_DisplayAdapterTable = 0;
}
