#include "Develop/Units/d3/d3_object.h"

#include <string.h>

extern char* d3_TextureBank;

#ifdef REBREW_GOLD
#include "Develop/Units/d3/tex_slot.h"
typedef TexSlot D3_TEXTURE_BANK_ENTRY;
#define TEXTURE_REFERENCE_COUNT(entry) ((entry)->reference_count)
#else
#include "Develop/Units/d3/d3_texture_tl.h"
typedef D3_TEXTURE_TL D3_TEXTURE_BANK_ENTRY;
#define TEXTURE_REFERENCE_COUNT(entry) ((entry)->reference_count)
#endif

/* ADDRESS: GOLDTL 0x0045bde0 */
/* ADDRESS: GOLDDETL 0x00450ea0 */
/* ADDRESS: GOLDDE 0x0045f980 */
char* d3_FindTextureByName(const char* name)
{
	char texture_name[0x40];
	unsigned int texture_index;
	D3_TEXTURE_BANK_ENTRY* candidate;

	strcpy(texture_name, name);
	candidate = (D3_TEXTURE_BANK_ENTRY*) d3_TextureBank;
	for (texture_index = 0; texture_index < d3_TextureBankCount; texture_index++, candidate++) {
		if (TEXTURE_REFERENCE_COUNT(candidate) > 0 && strcmpi(texture_name, (char*) candidate) == 0) {
			return (char*) candidate;
		}
	}
	return 0;
}
