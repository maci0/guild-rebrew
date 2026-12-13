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
	void* destination;
	volatile int size;

	driver = &dd_Drivers[dd_DriverCount];
	strcpy(driver->description, description);
	strcpy(driver->name, name);
	if (guid == 0) {
		driver->guid = 0;
		destination = driver->gap;
		size = 16;
		memset(destination, 0, size);
	}
	else {
		destination = driver->gap;
		size = 16;
		memcpy(destination, guid, size);
		driver = &dd_Drivers[dd_DriverCount];
		driver->guid = (GUID*) driver->gap;
	}
	dd_DriverCount++;
	return dd_DriverCount != 8;
}

/* Inferred name; native capability masks and record offsets define the contract. */
/* ADDRESS: GOLD 0x0041c080 */
void dd_ExtractDeviceCaps(unsigned char* caps, unsigned char* device)
{
	unsigned char* volatile clear[1];
	int saved;
	unsigned int blend;
	int usable;
	int v;
	int size;
	unsigned char old;
	int one;
	int two;

	size = 0x2c;
	clear[0] = device + 0x30c;
	old = device[0x30d];
	saved = (old >> 2) & 1;
	memset(clear[0], 0, size);
	device[0x30d] = (old & ~4) | (saved << 2);

	if ((*(unsigned int*) (caps + 4) & 0x300) != 0 && (*(unsigned int*) (caps + 4) & 0x40) != 0 &&
		(caps[0x8c] & 0x82) != 0) {
		usable = 1;
	}
	else {
		usable = 0;
	}
	one = 1;
	device[0x30c] =
		(device[0x30c] & ~8) | ((((*(unsigned int*) (caps + 4) & 1) != 0 && *(int*) (caps + 0x18) == one)) << 3);
	two = 2;

	if ((*(unsigned int*) (caps + 4) & 0x40) != 0) {
		device[0x30c] = (device[0x30c] & ~0x20) | ((((*(unsigned int*) (caps + 0x6c) >> 15) & 1) ^ 1) << 5);
		if ((device[0x30c] & 0x20) != 0) {
			*(int*) (device + 0x320) = one;
			device[0x30d] = (device[0x30d] & ~0x10) | (((*(unsigned int*) (caps + 0x6c) >> 18) & 1) << 4);
		}
		else {
			*(int*) (device + 0x320) = 0;
		}
		device[0x30c] = (device[0x30c] & ~0x80) | (((*(unsigned int*) (caps + 0x6c) & 1)) << 7);
		device[0x30c] = (device[0x30c] & ~0x40) | ((((*(unsigned int*) (caps + 0x6c) >> 11) & 1)) << 6);
		v = ((*(unsigned int*) (caps + 0x80) & 0x5000) != 0) ? one : 0;
		device[0x30c] = (device[0x30c] & ~1) | v;
		if ((device[0x30c] & 1) == 0) {
			device[0x30c] =
				(device[0x30c] & ~two) |
				((((*(unsigned int*) (caps + 0x80) & 0x2000) != 0 || (*(unsigned int*) (caps + 0x6c) & 0x200) != 0))
				 << 1);
		}
		device[0x30d] = (device[0x30d] & ~8) | ((((device[0x30c] & 1) == 0 && (device[0x30c] & two) != 0)) << 3);
		device[0x30d] = (device[0x30d] & ~0x20) | ((((*(unsigned int*) (caps + 0x6c) >> 7) & 1)) << 5);
	}

	if (!usable) {
		return;
	}

	device[0x30c] = (device[0x30c] & ~4) | (((caps[0x84] & 1)) << 2);

	/* */
	device[0x30c] = (device[0x30c] & ~0x10) | ((((*(unsigned int*) (caps + 0x88) >> 1) & 1)) << 4);

	*(int*) (device + 0x334) = one;
	one = 3;
	if ((device[0x30c] & 0x10) != 0) {
		if ((*(unsigned int*) (caps + 0x88) & 0x20) != 0) {
			*(int*) (device + 0x334) = one;
		}
		else if ((*(unsigned int*) (caps + 0x88) & 8) != 0) {
			*(int*) (device + 0x334) = two;
		}
	}
	else {
		if ((*(unsigned int*) (caps + 0x88) & 0x10) != 0) {
			*(int*) (device + 0x334) = one;
		}
		else if ((*(unsigned int*) (caps + 0x88) & 4) != 0) {
			*(int*) (device + 0x334) = two;
		}
	}

	device[0x30d] = (device[0x30d] & ~1) | ((*(unsigned int*) (caps + 0x6c) >> 5) & 1);
	v = (*(unsigned short*) (caps + 0xfa) >= two && (caps[0xf4] & 8) != 0 && (device[0x30d] & 4) == 0);
	device[0x30d] = (device[0x30d] & ~2) | (v << 1);

	*(unsigned int*) (device + 0x310) = *(unsigned int*) (caps + 0xac);
	*(unsigned int*) (device + 0x314) = *(unsigned int*) (caps + 0xb0);
	v = *(unsigned int*) (caps + 0xb4);
	*(unsigned int*) (device + 0x318) = v;
	if (v == 0) {
		*(unsigned int*) (device + 0x318) = 0x400;
	}
	v = *(unsigned int*) (caps + 0xb8);
	*(unsigned int*) (device + 0x31c) = v;
	if (v == 0) {
		*(unsigned int*) (device + 0x31c) = 0x400;
	}

	blend = *(unsigned int*) (caps + 0x78);
	/* */
	if ((blend & 0x20) != 0 && (caps[0x74] & 0x10) != 0) {
		*(int*) (device + 0x324) = 6;
		*(int*) (device + 0x328) = 5;
	}
	else {
		if ((blend & 0x20) != 0) {
			*(int*) (device + 0x324) = 6;
		}
		else if ((blend & two) != 0 && (caps[0x74] & two) != 0) {
			*(int*) (device + 0x324) = two;
		}
		else if ((blend & 4) != 0) {
			*(int*) (device + 0x324) = one;
		}
		else if ((blend & 0x100) != 0) {
			*(int*) (device + 0x324) = 9;
		}
		else {
			*(int*) (device + 0x324) = 1;
			device[0x30c] &= 0xfe;
		}
		*(int*) (device + 0x328) = two;
	}

	if ((caps[0x78] & two) != 0 && (caps[0x74] & two) != 0) {
		*(int*) (device + 0x32c) = two;
		*(int*) (device + 0x330) = two;
		return;
	}
	*(int*) (device + 0x32c) = *(int*) (device + 0x324);
	*(int*) (device + 0x330) = *(int*) (device + 0x328);
}
