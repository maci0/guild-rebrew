typedef struct Bits8 {
	unsigned char color_key_enabled : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 1;
	unsigned char b3 : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} Bits8;
/* SIZE 0x1 */

typedef struct D3_TEXTURE_COLOR_STYLE {
	unsigned char alpha;
	unsigned char color_byte;
	Bits8 flags;
	unsigned char d;
} D3_TEXTURE_COLOR_STYLE;
/* SIZE 0x4 */

typedef struct {
	unsigned char prefix[0x58];
	D3_TEXTURE_COLOR_STYLE style;
} D3_TEXTURE_COLOR_VIEW;

void d3_CloneTexture(unsigned char* source, D3_TEXTURE_COLOR_STYLE style, char clone_animation_frames);

/* ADDRESS: GOLDTL 0x0045d3b0 */
/* ADDRESS: GOLDDETL 0x00452360 */
void d3_CloneTextureWithColorKey(unsigned char* source, D3_TEXTURE_COLOR_STYLE style, char clone_animation_frames)
{
	D3_TEXTURE_COLOR_VIEW* texture = (D3_TEXTURE_COLOR_VIEW*) source;

	if (texture->style.alpha >= 0xff && !texture->style.flags.color_key_enabled &&
		(style.alpha != 0xff || style.flags.color_key_enabled)) {
		d3_CloneTexture(source, style, clone_animation_frames);
	}
}
