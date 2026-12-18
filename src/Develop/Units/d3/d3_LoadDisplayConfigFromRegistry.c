/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct {
	unsigned char mirrors : 1;
	unsigned char beautiful : 1;
	unsigned char shadows : 3;
	unsigned char pad05 : 3;
	char pad1[3];
	int fill;
} D3_DISPLAY_CONFIG;
/* SIZE 0x8 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_input.h"
/* clang-format on */
int io_ReadRegistryString(int h, const char* name, char* out);
int _strcmpi(const char* a, const char* b);

/* Reads the Direct3D display options from the registry over the defaults. */
/* ADDRESS: GOLDTL 0x00437710 */
char d3_LoadDisplayConfigFromRegistry(D3_DISPLAY_CONFIG* cfg, const char* key, D3_DISPLAY_CONFIG* def)
{
	int v;
	int n;
	int h;
	char mode[0x100];

	if (cfg != def) {
		n = sizeof(D3_DISPLAY_CONFIG);
		/*
		 * TODO: replace this inline-asm copy with proper C once a spelling is
		 * found; recorded C fill/copy probes did not emit the prelude
		 * (archived docs/msvc6-allocator.md Finding 19).
		 */
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (cfg);
			const char* copy_src_ = (const char*) (def);
			int copy_len_ = (int) (n);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, cfg         ; edi = destination
			mov esi, def         ; esi = source
			mov ebx, n           ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	h = io_OpenRegistryKey(key, 1);
	if (h != -1) {
		v = io_ReadRegistryDword(h, (int) "d3d_registry_version");
		if (v != 3) {
			io_CloseRegistryKey(h);
		}
		else {
			if (io_TryReadRegistryDword(h, (int) "d3d_beautiful", &v) != 0) {
				cfg->beautiful = v;
			}
			if (io_ReadRegistryString(h, "d3d_fillmode", mode) != 0) {
				if (_strcmpi(mode, "D3DFILL_POINT") == 0) {
					cfg->fill = 1;
				}
				else if (_strcmpi(mode, "D3DFILL_WIREFRAME") == 0) {
					cfg->fill = 2;
				}
				/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
				else if (_strcmpi(mode, "D3DFILL_SOLID") == 0) {
					cfg->fill = 3;
				}
				else {
					cfg->fill = 3;
				}
			}
			if (io_TryReadRegistryDword(h, (int) "d3_mirrors", &v) != 0) {
				cfg->mirrors = v;
			}
			if (io_TryReadRegistryDword(h, (int) "d3d_shadows", &v) != 0) {
				cfg->shadows = v;
			}
			io_CloseRegistryKey(h);
			return 1;
		}
	}
	return 0;
}
