#define WIN32_LEAN_AND_MEAN
/* clang-format off */
#include <windows.h>
#include <string.h>

#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct VFS_DIR VFS_DIR;

/* Native method record: type, 0x20-byte name, three callback pointers and
   three 4-entry effect blocks; stride 0x94. */
typedef struct AM_EFFECTS {
	AM_EFFECT e[4];
} AM_EFFECTS;

typedef struct AM_METHOD_DATA {
	unsigned char type;
	char name[0x20];
	void* score;
	void* start;
	void* run;
	AM_EFFECTS effects;
	AM_EFFECTS saved;
	AM_EFFECTS other;
	int flags;
} AM_METHOD_DATA;

extern VFS_DIR* vfs_RootDir;
extern AM_METHOD_DATA am_Methods[];

void* vfs_Tfopen(const char* name, const char* mode, VFS_DIR* root);
unsigned int vfs_fwrite(void* data, int size, int count, char* f);
unsigned int vfs_ReadData(char* buf, int size, int count, char* f);
void CloseVfsStream(char* f);

/* ADDRESS: GOLDTL 0x00494820 */
/* ADDRESS: GOLDDETL 0x004832e0 */
/* ADDRESS: GOLD 0x00494e60 */
/* ADDRESS: GOLDDE 0x00494e70 */
int am_InitMethods(void)
{
	AM_METHOD_DATA tmp;
	unsigned int nmeth;
	int sig;
	unsigned int count;
	char* f;
	char* in;
	int i;
	unsigned int n;

	count = 0x49;
	memset(am_Methods, 0, sizeof(AM_METHOD_DATA) * 0x49);
	sig = 0x6144466e;
	if (am_MethodInitScriptBuffer != 0) {
		nmeth = 0x49;
		GetModuleFileNameA((HMODULE) main_Instance, am_MethodIniPath, 0x104);
		strrchr(am_MethodIniPath, '\\')[1] = 0;
		strcat(am_MethodIniPath, "ai_method_addon.ini");
		if (am_RegisterGameMethods(am_MethodInitScriptBuffer) == 0) {
			goto bad;
		}
		if (ai_RegisterGraveyardMethods(am_MethodInitScriptBuffer) == 0) {
			goto bad;
		}
		if (ai_RegisterDomizilMethods(am_MethodInitScriptBuffer) == 0) {
			goto bad;
		}
		if (ai_RegisterSocialMethods(am_MethodInitScriptBuffer) == 0) {
			goto bad;
		}
		f = vfs_Tfopen("/gamedata/ai/ai_data_2.dfn", "wb", vfs_RootDir);
		if (f == 0) {
			goto bad;
		}
		if (vfs_fwrite(&sig, 4, 1, f) <= 0) {
			CloseVfsStream(f);
			goto bad;
		}
		if (vfs_fwrite(&nmeth, 4, 1, f) <= 0) {
			CloseVfsStream(f);
			goto bad;
		}
		for (i = 0; i < 0x49; i++) {
			if (vfs_fwrite(&am_Methods[i].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(am_Methods[i].name, 0x20, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&am_Methods[i].effects.e[0].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&am_Methods[i].effects.e[0].value, 4, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&am_Methods[i].effects.e[1].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&am_Methods[i].effects.e[1].value, 4, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&am_Methods[i].effects.e[2].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&am_Methods[i].effects.e[2].value, 4, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&am_Methods[i].effects.e[3].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&am_Methods[i].effects.e[3].value, 4, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&am_Methods[i].other.e[0].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&am_Methods[i].other.e[0].value, 4, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&am_Methods[i].other.e[1].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&am_Methods[i].other.e[1].value, 4, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&am_Methods[i].other.e[2].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&am_Methods[i].other.e[2].value, 4, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&am_Methods[i].other.e[3].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&am_Methods[i].other.e[3].value, 4, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
		}
		CloseVfsStream(f);
		return 1;
	}
	in = vfs_Tfopen("/gamedata/ai/ai_data_2.dfn", "rb", vfs_RootDir);
	if (in == 0) {
		goto bad;
	}
	if (am_RegisterGameMethods(am_MethodInitScriptBuffer) == 0 ||
		ai_RegisterGraveyardMethods(am_MethodInitScriptBuffer) == 0 ||
		ai_RegisterDomizilMethods(am_MethodInitScriptBuffer) == 0 ||
		ai_RegisterSocialMethods(am_MethodInitScriptBuffer) == 0) {
		CloseVfsStream(in);
		goto bad;
	}
	if (vfs_ReadData((char*) &sig, 4, 1, in) <= 0) {
		CloseVfsStream(in);
		goto bad;
	}
	if (sig != 0x6144466e) {
		goto bad;
	}
	if (vfs_ReadData((char*) &count, 4, 1, in) <= 0) {
		CloseVfsStream(in);
		goto bad;
	}
	for (n = 0; n < count; n++) {
		if (vfs_ReadData((char*) &tmp.type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData(tmp.name, 0x20, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.effects.e[0].type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.effects.e[0].value, 4, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.effects.e[1].type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.effects.e[1].value, 4, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.effects.e[2].type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.effects.e[2].value, 4, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.effects.e[3].type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.effects.e[3].value, 4, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.other.e[0].type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.other.e[0].value, 4, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.other.e[1].type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.other.e[1].value, 4, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.other.e[2].type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.other.e[2].value, 4, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.other.e[3].type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.other.e[3].value, 4, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		memmove(&tmp.saved, &tmp.effects, 0x20);
		if (tmp.type < 0x49) {
			am_Methods[tmp.type].type = tmp.type;
			strcpy(am_Methods[tmp.type].name, tmp.name);
			am_Methods[tmp.type].effects = tmp.effects;
			am_Methods[tmp.type].other = tmp.other;
			am_Methods[tmp.type].saved = tmp.saved;
		}
	}
	CloseVfsStream(in);
	return 1;
bad:
	return 0;
}
