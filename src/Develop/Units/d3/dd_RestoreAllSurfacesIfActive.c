#include <string.h>
#include <windows.h>
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_object.h"


/* ADDRESS: GOLD 0x0041bdd0 */
unsigned char dd_RestoreAllSurfacesIfActive(void)
{
	void* o;

	if (*(int*) 0x14635ac == 0 || *(int*) 0x631204 == 0) {
		return 1;
	}
	o = *(void**) 0x631204;
	return ((int (__stdcall*)(void*)) (*(void***) o)[0x64 / 4])(o) == 0;
}

/* Inferred name; the native diagnostic identifies Dd_vesa.c. */
/* ADDRESS: GOLD 0x0041be00 */
void dd_ReleaseDisplayResources(void)
{
    int mode;
    void* object;

    mode = *(int*) 0x14635ac;
    *(int*) 0x1463590 = 0;
    *(unsigned char*) 0x631222 = 0;
    *(unsigned char*) 0x631223 = 0;
    if (mode == 4) {
        mode = 3;
        *(int*) 0x14635ac = mode;
    } else if (mode == 2) {
        mode = 1;
        *(int*) 0x14635ac = mode;
    }
    switch (mode) {
    case 3:
        object = *(void**) 0x631210;
        if (object != 0) {
            dd_ComResult = ((int (__stdcall*)(void*)) (*(void***) object)[2])(object);
            *(void**) 0x631210 = 0;
        }
        object = *(void**) 0x631204;
        if (object != 0) {
            d3d_LastResult = ((int (__stdcall*)(void*, void*, int)) (*(void***) object)[20])(
                object, *(void**) 0x1463574, 8);
            if (d3d_LastResult != 0) {
                d3d_LogResultError((char*) 0x5f65e0, 0x1d9, (char*) 0x5f6608);
            }
            object = *(void**) 0x631204;
            dd_ComResult = ((int (__stdcall*)(void*)) (*(void***) object)[2])(object);
            *(void**) 0x631204 = 0;
        }
        object = *(void**) 0x631200;
        if (object != 0) {
            dd_ComResult = ((int (__stdcall*)(void*)) (*(void***) object)[2])(object);
            *(void**) 0x631200 = 0;
        }
        if (*(void**) 0x1463584 != 0) {
            m_FreeTracked(*(void**) 0x1463584);
            *(void**) 0x1463584 = 0;
        }
        return;
    case 1:
        object = *(void**) 0x631214;
        if (object != 0) {
            dd_ComResult = ((int (__stdcall*)(void*)) (*(void***) object)[2])(object);
            *(void**) 0x631214 = 0;
        }
        object = *(void**) 0x631210;
        if (object != 0) {
            dd_ComResult = ((int (__stdcall*)(void*)) (*(void***) object)[2])(object);
            *(void**) 0x631210 = 0;
        }
        object = *(void**) 0x631208;
        if (object != 0) {
            dd_ComResult = ((int (__stdcall*)(void*)) (*(void***) object)[2])(object);
            *(void**) 0x631208 = 0;
        }
        object = *(void**) 0x631204;
        if (object != 0) {
            dd_ComResult = ((int (__stdcall*)(void*)) (*(void***) object)[2])(object);
            *(void**) 0x631204 = 0;
        }
        object = *(void**) 0x631200;
        if (object != 0) {
            dd_ComResult = ((int (__stdcall*)(void*)) (*(void***) object)[2])(object);
            *(void**) 0x631200 = 0;
        }
        if (*(void**) 0x1463584 != 0) {
            m_FreeTracked(*(void**) 0x1463584);
            *(void**) 0x1463584 = 0;
        }
        return;
    case 0:
        DeleteObject(*(HGDIOBJ*) 0x14650e0);
        return;
    }
}

/* Same driver layout as dd_SelectDeviceDialogProc.c; gap stores a GUID. */
typedef struct DD_DRIVER {
    GUID* guid;
    char gap[16];
    char description[256];
    char name[256];
} DD_DRIVER;
typedef char dd_driver_size_ok[(sizeof(DD_DRIVER) == 0x214) ? 1 : -1];
extern DD_DRIVER dd_Drivers[];

/* Inferred callback name; native RET 0x14 and enumeration caller establish ABI. */
/* ADDRESS: GOLD 0x0041bf80 */
int CALLBACK dd_EnumDriversCallback(GUID* guid, char* description, char* name, void* context, void* monitor)
{
	DD_DRIVER* driver;
	int i;

	driver = &dd_Drivers[dd_DriverCount];
	strcpy(driver->description, description);
	strcpy(driver->name, name);
	if (guid == 0) {
		driver->guid = 0;
		for (i = 0; i < 16; i++) {
			driver->gap[i] = 0;
		}
	}
	else {
		for (i = 0; i < 16; i++) {
			driver->gap[i] = ((char*) guid)[i];
		}
		driver = &dd_Drivers[dd_DriverCount];
		driver->guid = (GUID*) driver->gap;
	}
	return ++dd_DriverCount != 8;
}

/* Inferred name; native capability masks and record offsets define the contract. */
/* ADDRESS: GOLD 0x0041c080 */
void dd_ExtractDeviceCaps(unsigned char* caps, unsigned char* device)
{
	unsigned char* p;
	int saved;
	int count;
	int v;
	unsigned int blend;
	unsigned int flags;

	count = 0x2c;
	saved = (device[0x30d] >> 2) & 1;
	p = device + 0x30c;
	memset(p, 0, count);
	device[0x30d] = (device[0x30d] & ~4) | (saved << 2);

	flags = *(unsigned int*) (caps + 4);
	count = ((flags & 0x300) != 0 && (flags & 0x40) != 0 && (caps[0x8c] & 0x82) != 0) ? 1 : 0;

	device[0x30c] = (device[0x30c] & ~8) | ((((flags & 1) != 0 && *(unsigned int*) (caps + 0x18) == 1) ? 1 : 0) << 3);

	if ((caps[4] & 0x40) != 0) {
		device[0x30c] = (device[0x30c] & ~0x20) | ((((*(unsigned int*) (caps + 0x6c) >> 15) ^ 1) & 1) << 5);
		if ((device[0x30c] & 0x20) != 0) {
			*(int*) (device + 0x320) = 1;
			device[0x30d] = (device[0x30d] & ~0x10) | (((*(unsigned int*) (caps + 0x6c) >> 18) & 1) << 4);
		}
		else {
			*(int*) (device + 0x320) = 0;
		}
		device[0x30c] = (device[0x30c] & ~0x80) | ((caps[0x6c] & 1) << 7);
		device[0x30c] = (device[0x30c] & ~0x40) | (((*(unsigned int*) (caps + 0x6c) >> 11) & 1) << 6);
		device[0x30c] = (device[0x30c] & ~1) | (((*(unsigned int*) (caps + 0x80) & 0x5000) != 0) ? 1 : 0);
		if ((device[0x30c] & 1) == 0) {
			device[0x30c] =
				(device[0x30c] & ~2) |
				((((*(unsigned int*) (caps + 0x80) & 0x2000) != 0 || (*(unsigned int*) (caps + 0x6c) & 0x200) != 0) ? 1
																													: 0)
				 << 1);
		}
		device[0x30d] = (device[0x30d] & ~8) | ((((device[0x30c] & 1) == 0 && (device[0x30c] & 2) != 0) ? 1 : 0) << 3);
		device[0x30d] = (device[0x30d] & ~0x20) | (((*(unsigned int*) (caps + 0x6c) >> 7) & 1) << 5);
	}

	if (!count) {
		return;
	}

	device[0x30c] = (device[0x30c] & ~4) | ((caps[0x84] & 1) << 2);
	device[0x30c] = (device[0x30c] & ~0x10) | (((*(unsigned int*) (caps + 0x88) >> 1) & 1) << 4);

	*(int*) (device + 0x334) = 1;
	if ((device[0x30c] & 0x10) != 0) {
		if ((*(unsigned int*) (caps + 0x88) & 0x20) != 0) {
			*(int*) (device + 0x334) = 3;
		}
		else if ((*(unsigned int*) (caps + 0x88) & 8) != 0) {
			*(int*) (device + 0x334) = 2;
		}
	}
	else {
		if ((*(unsigned int*) (caps + 0x88) & 0x10) != 0) {
			*(int*) (device + 0x334) = 3;
		}
		else if ((*(unsigned int*) (caps + 0x88) & 4) != 0) {
			*(int*) (device + 0x334) = 2;
		}
	}

	device[0x30d] = (device[0x30d] & ~1) | ((*(unsigned int*) (caps + 0x6c) >> 5) & 1);
	if (*(unsigned short*) (caps + 0xfa) >= 2 && (caps[0xf4] & 8) != 0 && (device[0x30d] & 4) == 0) {
		v = 1;
	}
	else {
		v = 0;
	}
	device[0x30d] = (device[0x30d] & ~2) | (v << 1);

	*(unsigned int*) (device + 0x310) = *(unsigned int*) (caps + 0xac);
	*(unsigned int*) (device + 0x314) = *(unsigned int*) (caps + 0xb0);
	*(unsigned int*) (device + 0x318) = *(unsigned int*) (caps + 0xb4);
	if (*(unsigned int*) (device + 0x318) == 0) {
		*(unsigned int*) (device + 0x318) = 0x400;
	}
	*(unsigned int*) (device + 0x31c) = *(unsigned int*) (caps + 0xb8);
	if (*(unsigned int*) (device + 0x31c) == 0) {
		*(unsigned int*) (device + 0x31c) = 0x400;
	}

	blend = *(unsigned int*) (caps + 0x78);
	if ((blend & 0x20) != 0 && (caps[0x74] & 0x10) != 0) {
		*(int*) (device + 0x324) = 6;
		*(int*) (device + 0x328) = 5;
	}
	else {
		if ((blend & 0x20) != 0) {
			*(int*) (device + 0x324) = 6;
		}
		else if ((blend & 2) != 0 && (caps[0x74] & 2) != 0) {
			*(int*) (device + 0x324) = 2;
		}
		else if ((blend & 4) != 0) {
			*(int*) (device + 0x324) = 3;
		}
		else if ((blend & 0x100) != 0) {
			*(int*) (device + 0x324) = 9;
		}
		else {
			*(int*) (device + 0x324) = 1;
			device[0x30c] &= 0xfe;
		}
		*(int*) (device + 0x328) = 2;
	}

	if ((caps[0x78] & 2) != 0 && (caps[0x74] & 2) != 0) {
		*(int*) (device + 0x32c) = 2;
		*(int*) (device + 0x330) = 2;
		return;
	}
	*(int*) (device + 0x32c) = *(int*) (device + 0x324);
	*(int*) (device + 0x330) = *(int*) (device + 0x328);
}
