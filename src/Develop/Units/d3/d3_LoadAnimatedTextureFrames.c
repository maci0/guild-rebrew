#include "Develop/Units/vfs/vfs.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(REBREW_GOLD)

#include "Develop/Units/d3/client_scene_resources.h"

int d3_ResolveTexturePath(char*);

/* ADDRESS: GOLD 0x00460370 */
/* ADDRESS: GOLDDE 0x00460380 */
void d3_LoadAnimatedTextureFrames(SCENE_RESOURCE* texture, unsigned int style, unsigned int flags, unsigned int flags2)
{
	typedef struct {
		unsigned short a;
		unsigned char fl;
		unsigned char b;
	} D3StyleVal;
	char next_frame_path[0x100];
	char upper_texture_name[0x40];
	char frame_name_prefix[0x40];
	char texture_name[0x40];
	D3StyleVal out;
	char has_frame_suffix;
	char* resolved_path;
	char* directory_separator;
	unsigned int name_length;
	unsigned int suffix_boundary;
	int frame_index;
	SCENE_RESOURCE* candidate;
	unsigned int texture_index;
	extern int d3_NextTextureId;

	has_frame_suffix = 0;
	strcpy(texture_name, texture->name);
	strcpy(frame_name_prefix, texture_name);
	strcpy(upper_texture_name, texture_name);
	strupr(upper_texture_name);
	suffix_boundary = strlen(texture_name);
	while (isdigit(texture_name[--suffix_boundary]) && suffix_boundary > 0) {
		has_frame_suffix = 1;
	}
	name_length = strlen(texture_name);
	if (suffix_boundary < name_length - 1 && suffix_boundary > 1 && upper_texture_name[suffix_boundary - 1] == 'A' &&
		upper_texture_name[suffix_boundary - 2] == '_' && has_frame_suffix != 0) {
		frame_index = atoi(&texture_name[suffix_boundary + 1]);
		if (frame_index == 0 || (((D3StyleVal*) &style)->fl & 4) != 0) {
			out = *(D3StyleVal*) &style;
			out.fl |= 4;
			texture->id = d3_NextTextureId;
			texture->animation_frame_index = frame_index;
			frame_name_prefix[suffix_boundary + 1] = 0;
			resolved_path = (char*) d3_ResolveTexturePath(texture_name);
			if (resolved_path != 0) {
				directory_separator = strrchr(resolved_path, '/');
				if (directory_separator != 0) {
					*directory_separator = 0;
				}
				sprintf(next_frame_path, "%s/%s%i.bmp", resolved_path, frame_name_prefix, frame_index + 1);
				if ((char) vfs_FileExists(next_frame_path) != 0) {
					sprintf(next_frame_path, "%s%i", frame_name_prefix, frame_index + 1);
					d3_LoadOrReuseTexture(next_frame_path, *(unsigned int*) &out, flags, flags2);
				}
				else {
					candidate = d3_TextureBank;
					texture_index = 0;
					while (texture_index < d3_TextureBankCount) {
						if (candidate->level > 0 && candidate->id == d3_NextTextureId) {
							if (strstr(candidate->name, frame_name_prefix) != 0) {
								candidate->animation_frame_count = frame_index + 1;
							}
						}
						texture_index++;
						candidate++;
					}
					d3_NextTextureId++;
				}
			}
		}
	}
}

#else

extern char* d3_TextureBank;
extern unsigned int d3_TextureBankCount;
extern int d3_NextTextureId;

/* SIZE 0x70 */
typedef struct D3_ANIMATED_TEXTURE_RECORD {
	char name[0x40];        /* 0x00 */
	int reference_count;    /* 0x40 */
	int idx44;              /* 0x44 */
	int animation_group_id; /* 0x48 */
	int pad4c;              /* 0x4c */
	int field50;            /* 0x50 */
	unsigned char b0 : 1;   /* 0x54 */
	unsigned char b1 : 1;
	unsigned char dxt : 1;
	unsigned char b3 : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b67 : 2;
	unsigned char high_control_bits : 5; /* 0x55 */
	unsigned char x55 : 3;
	unsigned char frame_delay_control : 5; /* 0x56 */
	unsigned char x56 : 3;
	char pad57;                          /* 0x57 */
	unsigned int id;                     /* 0x58 */
	unsigned char animation_frame_count; /* 0x5c */
	unsigned char animation_frame_index; /* 0x5d */
	unsigned char field5e : 4;           /* 0x5e */
	unsigned char x5e : 4;
	char pad5f;             /* 0x5f */
	unsigned int format;    /* 0x60 */
	int width;              /* 0x64 */
	int source_width;       /* 0x68 */
	unsigned int pattern6c; /* 0x6c */
} D3_ANIMATED_TEXTURE_RECORD;

typedef struct Col {
	unsigned char a;
	unsigned char b;
	unsigned char fl;
	unsigned char d;
} Col;

char* d3_FindTextureByName(const char*);
int d3_ResolveTexturePath(char*);
D3_ANIMATED_TEXTURE_RECORD* d3_LoadOrReuseTexture(char* name, Col style, unsigned int flags, unsigned int control);

/* ADDRESS: GOLDTL 0x0045c380 */
/* ADDRESS: GOLDDETL 0x00451330 */
void d3_LoadAnimatedTextureFrames(D3_ANIMATED_TEXTURE_RECORD* texture, Col c, unsigned int flags, unsigned int flags2)
{
	char next_frame_path[0x100];
	char upper_texture_name[0x40];
	char frame_name_prefix[0x40];
	char texture_name[0x40];
	Col out;
	char has_frame_suffix;
	char* resolved_path;
	char* directory_separator;
	unsigned int name_length;
	unsigned int suffix_boundary;
	int frame_index;
	D3_ANIMATED_TEXTURE_RECORD* candidate;
	unsigned int texture_index;

	has_frame_suffix = 0;
	strcpy(texture_name, texture->name);
	strcpy(frame_name_prefix, texture_name);
	strcpy(upper_texture_name, texture_name);
	strupr(upper_texture_name);
	suffix_boundary = strlen(texture_name);
	while (isdigit(texture_name[--suffix_boundary]) && suffix_boundary > 0) {
		has_frame_suffix = 1;
	}
	name_length = strlen(texture_name);
	if (suffix_boundary < name_length - 1 && suffix_boundary > 1 && upper_texture_name[suffix_boundary - 1] == 'A' &&
		upper_texture_name[suffix_boundary - 2] == '_' && has_frame_suffix != 0) {
		frame_index = atoi(&texture_name[suffix_boundary + 1]);
		if (frame_index == 0 || (c.fl & 4) != 0) {
			out = c;
			out.fl |= 4;
			texture->animation_group_id = d3_NextTextureId;
			texture->animation_frame_index = frame_index;
			frame_name_prefix[suffix_boundary + 1] = 0;
			resolved_path = (char*) d3_ResolveTexturePath(texture_name);
			if (resolved_path != 0) {
				directory_separator = strrchr(resolved_path, '/');
				if (directory_separator != 0) {
					*directory_separator = 0;
				}
				sprintf(next_frame_path, "%s/%s%i.bmp", resolved_path, frame_name_prefix, frame_index + 1);
				/* The native caller tests the low byte of the boolean result. */
				if ((char) vfs_FileExists(next_frame_path) != 0) {
					sprintf(next_frame_path, "%s%i", frame_name_prefix, frame_index + 1);
					d3_LoadOrReuseTexture(next_frame_path, out, flags, flags2);
				}
				else {
					candidate = (D3_ANIMATED_TEXTURE_RECORD*) d3_TextureBank;
					texture_index = 0;
					while (texture_index < d3_TextureBankCount) {
						if (candidate->reference_count > 0 && candidate->animation_group_id == d3_NextTextureId) {
							if (strstr((char*) candidate, frame_name_prefix) != 0) {
								candidate->animation_frame_count = (frame_index + 1);
							}
						}
						texture_index++;
						candidate = (D3_ANIMATED_TEXTURE_RECORD*) ((char*) candidate + 0x70);
					}
					d3_NextTextureId++;
				}
			}
		}
	}
}

#endif
