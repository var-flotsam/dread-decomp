// Unit base::reflection: looks two ids up in the target's chained hash map; with both found, merges the
// second's scene group items into the first's sorted list, with only the second, passes the flag on to
// each of its items.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "engine/UnkSceneGroupItem.h"
#include "types.h"

extern "C" [[noreturn]] void __assert_fail(const char* expr, const char* file, int line, const char* func);

struct UnkSceneGroupItems {
    UnkSceneGroupItem* data;
    u32 size;
};

struct UnkSceneGroupItemCursor;
void fn_71001f1ab4(UnkSceneGroupItemCursor* self, const UnkSceneGroupItem* item);

struct UnkKeyGroup281 {
    u8 pad_0x0[0x10];
    UnkSceneGroupItems items;  // 0x10
};

struct UnkKeyNode281 {
    u64 key;
    UnkKeyGroup281* value;
    u8 pad_0x10[0x10];
    UnkKeyNode281* next;  // 0x20
};

struct UnkKeyMap281 {
    UnkKeyNode281** buckets;
    u32 count;
    u32 capacity;

    UnkKeyNode281* Find(u64 key) {
        if (count == 0)
            return nullptr;
        u32 i = ((u32)(key >> 32) ^ (u32)key) % capacity;
        if (count <= i)
            __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
        UnkKeyNode281** bucket = &buckets[i];
        if (!bucket)
            return nullptr;
        for (UnkKeyNode281* n = *bucket; n; n = n->next) {
            if (n->key == key)
                return n;
        }
        return nullptr;
    }
};

struct UnkKeyTarget281 {
    u8 pad_0x0[0x118];
    UnkKeyMap281 map;  // 0x118
};

// The cursor fn_71001f1ab4 walks the first group's sorted items with.
struct UnkKeyMergeCursor281 {
    UnkKeyTarget281* target;
    UnkKeyGroup281* group;
    bool flag;
    UnkSceneGroupItems* items;
    u32 count;
    u32 cursor;
};

u32 fn_71001ef494(UnkKeyTarget281* target, bool flag, const u64* first, const u64* second) {
    UnkKeyNode281* a = target->map.Find(*first);
    UnkKeyNode281* b = target->map.Find(*second);
    if (a && b) {
        UnkSceneGroupItems& from = b->value->items;
        UnkKeyGroup281* into = a->value;
        UnkKeyMergeCursor281 cursor = {target, into, flag, &into->items, into->items.size, 0};
        for (UnkSceneGroupItem *it = from.data, *end = from.data + from.size; it != end; ++it)
            fn_71001f1ab4(reinterpret_cast<UnkSceneGroupItemCursor*>(&cursor), it);
        return 1;
    }
    if (b) {
        UnkSceneGroupItems& items = b->value->items;
        for (UnkSceneGroupItem *it = items.data, *end = items.data + items.size; it != end; ++it)
            fn_71001f9e34(it, reinterpret_cast<UnkScene*>(target), flag);
        return 1;
    }
    return 0;
}
