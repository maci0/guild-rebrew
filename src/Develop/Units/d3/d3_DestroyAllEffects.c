
// d3_DestroyAllEffects — while([0xfb98f4] != 0xfb9280) d3_DestroyEffect([0xfb98f4]).

int __cdecl d3_DestroyEffect(int);

extern char * d3_SceneRenderListHead;
void __cdecl d3_DestroyAllEffects(void)
{
	int v;

	v = *(int*) &d3_SceneRenderListHead;
	if (v != 0xfb9280) {
		do {
			d3_DestroyEffect(v);
			v = *(int*) &d3_SceneRenderListHead;
		} while (v != 0xfb9280);
	}
}
