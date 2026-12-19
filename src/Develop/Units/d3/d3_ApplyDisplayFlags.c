extern int he_SalonSceneFlags;

void d3_DeinitUniverse(void*);

void d3_ApplyDisplayFlags(void)
{
	void* p;

	p = *(void**) &he_SalonSceneFlags;
	if (p != 0) {
		d3_DeinitUniverse(p);
	}
}
