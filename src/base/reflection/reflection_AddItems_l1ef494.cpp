// Unit 271 (base::reflection): looks two types up by their ids in the target's hash table and passes the second one's
// items on to the scene with the flag, leaving out those the first one (when it is there) has already.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "engine/UnkSceneGroupItem.h"
#include "types.h"

extern "C" [[noreturn]] void __assert_fail(const char* expr, const char* file, int line, const char* func);

struct UnkSceneGroupItemCursor;

// Passes the flag on to the item unless the cursor's list holds it.
void fn_71001f1ab4(UnkSceneGroupItemCursor* self, const UnkSceneGroupItem* item);

struct UnkItemList_l1ef494 {
    UnkSceneGroupItem* data;
    u32 count;

    UnkSceneGroupItem* begin() const { return data; }
    UnkSceneGroupItem* end() const { return data + count; }
};

struct UnkType_l1ef494 {
    u8 pad_0x0[0x10];
    UnkItemList_l1ef494 items;  // 0x10
};

// A position in a type's item list.
struct UnkItemCursor_l1ef494 {
    UnkItemList_l1ef494* items;
    u32 count;
    u32 index;

    explicit UnkItemCursor_l1ef494(UnkItemList_l1ef494& items) : items(&items), count(items.count), index(0) {}
};

struct UnkTypeNode_l1ef494 {
    u64 id;
    UnkType_l1ef494* type;
    u8 pad_0x10[0x10];
    UnkTypeNode_l1ef494* bucket_next;  // 0x20
};

struct UnkKeyTarget281;

// The target as the owner of the types' hash table.
struct UnkTypeTable_l1ef494 {
    u8 pad_0x0[0x118];
    UnkTypeNode_l1ef494** buckets;  // 0x118
    u32 bucket_count;               // 0x120
    u32 bucket_capacity;            // 0x124

    UnkTypeNode_l1ef494* Find(u64 id) const {
        if (bucket_count == 0)
            return nullptr;
        u32 i = ((u32)(id >> 32) ^ (u32)id) % bucket_capacity;
        if (bucket_count <= i)
            __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
        UnkTypeNode_l1ef494* const* bucket = &buckets[i];
        if (!bucket)
            return nullptr;
        UnkTypeNode_l1ef494* node = *bucket;
        while (node && node->id != id)
            node = node->bucket_next;
        return node;
    }
};

// The walk's state: what fn_71001f1ab4 reads as its cursor.
struct UnkItemWalk_l1ef494 {
    UnkKeyTarget281* target;
    UnkType_l1ef494* type;
    bool flag;
    UnkItemCursor_l1ef494 cursor;  // 0x18

    UnkItemWalk_l1ef494(UnkKeyTarget281* target, UnkType_l1ef494* type, bool flag,
                        const UnkItemCursor_l1ef494& cursor)
        : target(target), type(type), flag(flag), cursor(cursor) {}
};
static_assert(sizeof(UnkItemWalk_l1ef494) == 0x28, "UnkItemWalk_l1ef494 layout");

inline void AddMissingItems_l1ef494(UnkKeyTarget281* target, UnkType_l1ef494* from, bool flag,
                                    UnkType_l1ef494* against) {
    const UnkItemCursor_l1ef494 cursor(against->items);
    UnkSceneGroupItem* const begin = from->items.begin();
    UnkSceneGroupItem* const end = from->items.end();
    UnkItemWalk_l1ef494 walk(target, against, flag, cursor);
    for (UnkSceneGroupItem* item = begin; item != end; ++item)
        fn_71001f1ab4(reinterpret_cast<UnkSceneGroupItemCursor*>(&walk), item);
}

// Passes the flag on to every item of the type `id` names; false when there is none.
inline bool AddItems_l1ef494(UnkScene* scene, bool flag, const u64* id) {
    UnkTypeNode_l1ef494* node = reinterpret_cast<UnkTypeTable_l1ef494*>(scene)->Find(*id);
    if (!node)
        return false;
    UnkSceneGroupItem* const end = node->type->items.end();
    for (UnkSceneGroupItem* item = node->type->items.begin(); item != end; ++item)
        fn_71001f9e34(item, scene, flag);
    return true;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
u32 fn_71001ef494(UnkKeyTarget281* target, bool flag, const u64* first, const u64* second) {
    const UnkTypeTable_l1ef494* table = reinterpret_cast<UnkTypeTable_l1ef494*>(target);
    UnkTypeNode_l1ef494* against = table->Find(*first);
    if (against) {
        if (UnkTypeNode_l1ef494* from = table->Find(*second)) {
            AddMissingItems_l1ef494(target, from->type, flag, against->type);
            return 1;
        }
        return 0;
    }
    return AddItems_l1ef494(reinterpret_cast<UnkScene*>(target), flag, second);
}
