
void* m_alloc(int, char*);

/* ADDRESS: GOLDDETL 0x00469bc0 */
void* d2_AllocShapeBuffer(int wordCount, int entryCount, int unused)
{
	void* p;

	p = m_alloc(0x38, "shape");
	*(int*) ((char*) p + 0x24) = wordCount;
	*(int*) ((char*) p + 0x28) = (int) m_alloc(wordCount * 4, "shape_surf");
	*(int*) ((char*) p + 0x2c) = entryCount;
	*(int*) ((char*) p + 0x30) = (int) m_alloc(entryCount * 12, "shape_u_coords");
	return p;
}
