
/* anm_InitAnimalArray: p=m_alloc(0x2480, 0x602768); [0x6f0738]=p; [0x6f0734]=0; *(int*)p=0. */

void* m_alloc(int, int);

void anm_InitAnimalArray(void)
{
	void* p;
	p = m_alloc(0x2480, 0x602768);
	*(void**) 0x6f0738 = p;
	*(int*) 0x6f0734 = 0;
	*(int*) p = 0;
}
