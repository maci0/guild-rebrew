
// d2_DrawAllSprites — for table: if(*p) d2_DrawAnimatedSprite(*p, [0x6ed924]).

int __cdecl d2_DrawAnimatedSprite(int, int);

extern int g_77250c;
void __cdecl d2_DrawAllSprites(void)
{
	int p;
	for (p = 0xf8f0a0; p < 0xf8f120; p += 4) {
		if (*(int*) p != 0) {
			d2_DrawAnimatedSprite(*(int*) p, g_77250c);
		}
	}
}
