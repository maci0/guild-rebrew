extern char* d2_OverlaySprites[];

// d2_DrawAllSprites — for table: if(*p) d2_DrawAnimatedSprite(*p, [0x6ed924]).

int __cdecl d2_DrawAnimatedSprite(int, int);

void __cdecl d2_DrawAllSprites(void)
{
	int p;
	for (p = (int) d2_OverlaySprites; p < ((int) d2_OverlaySprites + 0x80); p += 4) {
		if (*(int*) p != 0) {
			d2_DrawAnimatedSprite(*(int*) p, *(int*) 0x6ed924);
		}
	}
}
