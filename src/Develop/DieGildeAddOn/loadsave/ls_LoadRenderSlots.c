int __cdecl ls_ReadVfsDataChecked(void* outBuffer, int elementSize, int elementCount, void* streamCtx);
extern volatile int gm_GameTicks;
/* Load the eight 0x170-byte render-object records from a save stream.  Older
   versions (before 0x10055) carry no rotation block, so the two rotation
   floats are forced to 1.0f. */
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4dbae0: addresses read from its body (D18) */
#define ADDR_772FE8 0x71c308
#define ADDR_772FEC 0x71c30c
#define ADDR_772FEE 0x71c30e
#define ADDR_772FF2 0x71c312
#define ADDR_9A9200 0x9512c0
#define ADDR_9A9204 0x9512c4
#define ADDR_9A9208 0x9512c8
#define ADDR_9A9214 0x9512d4
#define ADDR_9A9218 0x9512d8
#define ADDR_9A921C 0x9512dc
#define ADDR_772FF8 0x71c318
#define ADDR_7731B8 0x7731b8
#define ADDR_4EF250 0x4ef250
#elif defined(REBREW_GOLD)
#define ADDR_772FE8 0x6f0e38
#define ADDR_772FEC 0x6f0e3c
#define ADDR_772FEE 0x6f0e3e
#define ADDR_772FF2 0x6f0e42
#define ADDR_9A9200 0x925100
#define ADDR_9A9204 0x925104
#define ADDR_9A9208 0x925108
#define ADDR_9A9214 0x925114
#define ADDR_9A9218 0x925118
#define ADDR_9A921C 0x92511c
#define ADDR_772FF8 0x6f0e48
#define ADDR_7731B8 0x6f1008
#define ADDR_4EF250 0x4ed3f0
#else
#define ADDR_772FE8 0x772fe8
#define ADDR_772FEC 0x772fec
#define ADDR_772FEE 0x772fee
#define ADDR_772FF2 0x772ff2
#define ADDR_9A9200 0x9a9200
#define ADDR_9A9204 0x9a9204
#define ADDR_9A9208 0x9a9208
#define ADDR_9A9214 0x9a9214
#define ADDR_9A9218 0x9a9218
#define ADDR_9A921C 0x9a921c
#define ADDR_772FF8 0x772ff8
#define ADDR_7731B8 0x7731b8
#define ADDR_4EF250 0x4ef250
#endif
/* ADDRESS: GOLD 0x004ed910 */
/* ADDRESS: GOLDTL 0x004ef770 */
/* ADDRESS: GOLDDE 0x004dbae0 */
int __cdecl ls_LoadRenderSlots(void* file, int version)
{
    int i;

    if (!ls_ReadVfsDataChecked((void*) ADDR_772FE8, 4, 1, file)) {
        return 0;
    }
    if (!ls_ReadVfsDataChecked((void*) ADDR_772FEC, 2, 1, file)) {
        return 0;
    }
    if (!ls_ReadVfsDataChecked((void*) ADDR_772FEE, 4, 1, file)) {
        return 0;
    }
    if (!ls_ReadVfsDataChecked((void*) ADDR_772FF2, 4, 1, file)) {
        return 0;
    }
    if (!ls_ReadVfsDataChecked((void*) ADDR_9A9200, 4, 1, file)) {
        return 0;
    }
    if (!ls_ReadVfsDataChecked((void*) ADDR_9A9204, 4, 1, file)) {
        return 0;
    }
    if (!ls_ReadVfsDataChecked((void*) ADDR_9A9208, 0xc, 1, file)) {
        return 0;
    }
    if (!ls_ReadVfsDataChecked((void*) ADDR_9A9214, 4, 1, file)) {
        return 0;
    }
    if (!ls_ReadVfsDataChecked((void*) ADDR_9A9218, 4, 1, file)) {
        return 0;
    }
    if (!ls_ReadVfsDataChecked((void*) ADDR_9A921C, 4, 1, file)) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        char* p = (char*) ADDR_7731B8 + i * 0x170;
        char* q = (char*) ADDR_772FF8 + i * 0x38;

        if (!ls_ReadVfsDataChecked((void*) p, 4, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 8), 4, 1, file)) {
            return 0;
        }
        if (version >= 0x10055) {
            if (!ls_ReadVfsDataChecked((void*) (p + 0xc), 4, 1, file)) {
                return 0;
            }
            if (!ls_ReadVfsDataChecked((void*) (p + 0x10), 4, 1, file)) {
                return 0;
            }
        } else {
            *(unsigned int*) (p + 0xc) = 0x3f800000;
            *(unsigned int*) (p + 0x10) = 0x3f800000;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x14), 4, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x18), 0x10, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x28), 0x10, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x38), 0x10, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x58), 0x10, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x68), 4, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x6c), 4, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x70), 4, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x74), 4, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x7c), 4, 1, file)) {
            return 0;
        }
        *(unsigned int*) (p + 0x78) = (unsigned int) gm_GameTicks;
        if (!ls_ReadVfsDataChecked((void*) (p + 0x80), 0x10, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x90), 0x10, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0xa0), 0x10, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0xc0), 0x10, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0xd0), 4, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0xd4), 4, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0xd8), 4, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0xdc), 4, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0xe4), 4, 1, file)) {
            return 0;
        }
        *(unsigned int*) (p + 0xe0) = (unsigned int) gm_GameTicks;
        if (!ls_ReadVfsDataChecked((void*) (p + 0xe8), 0x10, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0xf8), 0x10, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x108), 0x10, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x128), 0x10, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x138), 4, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x13c), 4, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x140), 4, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x144), 4, 1, file)) {
            return 0;
        }
        if (!ls_ReadVfsDataChecked((void*) (p + 0x14c), 4, 1, file)) {
            return 0;
        }
        *(unsigned int*) (p + 0x148) = (unsigned int) gm_GameTicks;
        if (!ls_ReadVfsDataChecked((void*) (p + 0x150), 0xc, 1, file)) {
            return 0;
        }
        *(int*) (p + 0x16c) = (int) q;
        *(unsigned int*) (p + 0x168) = ADDR_4EF250;
    }
    return 1;
}
