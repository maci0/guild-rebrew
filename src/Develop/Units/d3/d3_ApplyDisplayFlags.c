

void d3_DeinitUniverse(void*);

void d3_ApplyDisplayFlags(void)
{
	void* p;

	p = *(void**) 0x772f48;
	if (p != 0) {
		d3_DeinitUniverse(p);
	}
}
