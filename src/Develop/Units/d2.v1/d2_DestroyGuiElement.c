typedef struct Parent {
    char pad00[0x18];
    int *list;
    short count;
    char pad1e[0x396];
    int control;
} Parent;

typedef struct Window {
    char pad00[0x198];
    int active;
} Window;

typedef struct Control {
    int id;
    int used;
    int resource;
    char pad0c[4];
    short x, y, w, h;
    int kind;
    char pad1c[0x14];
    Parent *parent;
    char pad34[0xc];
    Window *window;
    char pad44[0x34];
    int data;
    void *buffer;
    char pad80[0x18];
    char *surface;
    char pad9c[0x250];
} Control;

typedef struct Resource {
    char pad00[0x13c];
    int ref;
    char pad140[0x20];
} Resource;

extern Control *g_f8f080;
extern Control **g_6ed964;
extern int g_6ed94c;
extern Resource *g_6ed9dc;
extern Resource g_fa6020[];
void __cdecl d2_FreeAnimationSlot(int);
void __cdecl d2_DestroyElementWindow(int);
void __cdecl d2_DecrementRefcount(int);
int __cdecl d2_DestroySurface(char *);
void __cdecl d2_QueueDirtyRect(int, int, int, int, Window *);
void __cdecl d2_AddDirtyRect(int, int, int, int);
void __cdecl m_FreeTracked(void *);
void *__cdecl fcn_005df860(void *, const void *, unsigned int);
void *__cdecl memset(void *, int, unsigned int);

/* ADDRESS: GOLD 0x0046e700 */
void __cdecl d2_DestroyGuiElement(int slot)
{
    Control *element;
    Parent *parent;
    Window *window;
    int resourceId;
    Resource *resource;
    Control **stack;
    int i;
    int count;

    element = &g_f8f080[slot];
    if (!element->used)
        return;
    switch (element->kind) {
    case 0x43:
        if (element->data)
            m_FreeTracked((void *)element->data);
        break;
    case 4:
        d2_FreeAnimationSlot(element->data);
        break;
    case 0x40:
        d2_DestroyElementWindow(element->data);
        break;
    case 0x41:
        resourceId = element->data;
        resource = &g_fa6020[resourceId];
        if (g_6ed9dc == resource)
            g_6ed9dc = 0;
        if (resource->ref != -1)
            d2_DecrementRefcount(resource->ref);
        memset(&g_fa6020[resourceId], 0, sizeof(Resource));
        break;
    case 0x45:
        d2_DestroySurface(element->surface);
        break;
    case 9:
        if (element->parent)
            element->parent->control = 0;
        break;
    case 0x47:
        if (element->buffer) {
            m_FreeTracked(element->buffer);
            element->buffer = 0;
        }
        break;
    }
    if (element->kind < 0x40)
        d2_DecrementRefcount(element->resource);
    parent = element->parent;
    if (parent) {
        count = parent->count;
        i = 0;
        while (i < count && parent->list[i++] != slot) {
        }
        --i;
        if (i != count)
            fcn_005df860(parent->list + i, parent->list + i + 1, (count - i) * 4);
        --parent->count;
    }
    window = element->window;
    if (window) {
        if (window->active)
            d2_QueueDirtyRect(element->x, element->y, element->w, element->h, window);
        else
            d2_AddDirtyRect(element->x, element->y, element->w, element->h);
    } else {
        d2_AddDirtyRect(element->x, element->y, element->w, element->h);
    }
    stack = g_6ed964;
    i = 0;
    do {
        if (stack[i] == element) {
            if (i == 0x2ff)
                stack[0x2ff] = 0;
            else
                fcn_005df860(stack + i, stack + i + 1, 0xbf8 - i * 4);
            break;
        }
        ++i;
    } while (i < 0x2ff);
    if (slot == g_6ed94c)
        g_6ed94c = slot - 1;
    memset(&g_f8f080[slot], 0, sizeof(*element));
    g_f8f080[slot].id = slot;
}
