
/* gm_FreeAmbientAnimals -- if([0x6f0738]) { m_FreeTracked(h); [0x6f0738]=0; }. */

int m_FreeTracked(int);

void gm_FreeAmbientAnimals(void)
{
	int h;
	h = *(int*) 0x6f0738;
	if (h != 0) {
		m_FreeTracked(h);
		*(int*) 0x6f0738 = 0;
	}
}
