
/* d3s_CreateCache: [0x633db8]=a; [0x633dbc]=b; [0x633dd0]=m_alloc(a*20, 0x5fcde0). */

void* m_alloc(int, int);

void d3s_CreateCache(int a, int b)
{
	*(int*) 0x633db8 = a;
	*(int*) 0x633dbc = b;
	*(void**) 0x633dd0 = m_alloc(a * 20, 0x5fcde0);
}
