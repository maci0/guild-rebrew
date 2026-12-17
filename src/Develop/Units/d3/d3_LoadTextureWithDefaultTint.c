typedef struct Tint {
	unsigned char level;                     /* 0x0 */
	unsigned char pad1;                      /* 0x1 */
	unsigned char pad2_0 : 1;                /* 0x2 bit 0 */
	unsigned char force_full_resolution : 1; /* 0x2 bit 1 */
	unsigned char pad2_hi : 6;               /* 0x2 bits 2-7 */
	unsigned char pad3;                      /* 0x3 */
} Tint;

int d3_LoadOrReuseTexture(char* name, Tint tint, int flags, int control);
void d3_LoadTextureSurfaceTl(int texture);

/* The one-bit assignment preserves the other bits in style byte 2. */
/* ADDRESS: GOLDTL 0x0047ce00 */
/* ADDRESS: GOLDDETL 0x0046bdd0 */
int d3_LoadTextureWithDefaultTint(char* name, unsigned char force_full_resolution)
{
	Tint tint;
	int texture;

	*(int*) &tint = 0;
	tint.level = 0x7f;
	tint.force_full_resolution = force_full_resolution;
	texture = d3_LoadOrReuseTexture(name, tint, 0, 0);
	if (texture != 0) {
		d3_LoadTextureSurfaceTl(texture);
	}
	return texture;
}
