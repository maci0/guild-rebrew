typedef struct Item {
    char pad[0x40];
    union {
        unsigned int word;
        unsigned char bytes[4];
    } current, saved;
} Item;

typedef struct Entry {
    Item *item;
    int reserved;
} Entry;

typedef struct State {
    char pad[0x96d];
    unsigned char flags;
} State;

typedef struct Limit {
    char pad[8];
    int count;
} Limit;

typedef struct Owner {
    char pad1[0x1cc];
    Limit *limit;
    char pad2[0x1c];
    State *state;
} Owner;

typedef struct Node {
    int count;
    Owner *owner;
    struct Node *next;
    Entry entries[1];
} Node;

typedef struct List {
    char pad[0x198];
    Node *head;
} List;

typedef struct Context {
    char pad[0x1e8];
    List *list;
} Context;

extern unsigned char g_633450;

/* ADDRESS: GOLD 0x00451e70 */
void __cdecl d3_RestoreItemStates(Context *context)
{
    Node *node;
    Owner *owner;
    State *state;
    Limit *limit;
    Entry *entry;
    Item *item;
    int count;

    for (node = context->list->head; node; node = node->next) {
        owner = node->owner;
        if (!owner)
            continue;
        state = owner->state;
        if (!state || (state->flags & 0x40))
            continue;
        limit = owner->limit;
        if (!limit)
            continue;
        count = node->count;
        if (limit->count < count)
            continue;
        if (g_633450) {
            int left;
            entry = node->entries;
            for (left = count; left > 0; --left) {
                item = entry->item;
                ++entry;
                item->current.word = item->saved.word;
            }
        } else {
            int left;
            entry = node->entries;
            for (left = count; left > 0; --left) {
                item = entry->item;
                ++entry;
                item->current.bytes[2] = item->saved.bytes[2] >> 2;
            }
        }
    }
}
