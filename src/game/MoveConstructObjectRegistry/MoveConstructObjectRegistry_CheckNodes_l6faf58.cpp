// Unit 1115: looks up the entity registered under a key in the owner's table, fetches the graph node of
// both entities and forwards them to a callee.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection.h"
#include "types.h"

struct UnkWorldGraphHolder;
struct UnkRecord_b257g;
struct UnkChild_b257g;

void* CWorldGraph_GetNodeAt(UnkWorldGraphHolder* self, u32 index);

struct UnkOwner_l6faf58;

struct UnkEntity_l6faf58 {
    u8 pad_0x0[0x8];
    u32 index;  // 0x8
    u8 pad_0xc[0x5c];
    UnkOwner_l6faf58* owner;  // 0x68

    void* GetNode();
};

struct UnkEntityMap_l6faf58 {
    UnkEntity_l6faf58** values;  // 0x0
    u32* keys;                   // 0x8
    u32 count;                   // 0x10

    UnkEntity_l6faf58** End() { return &values[count]; }
    UnkEntity_l6faf58** Find(u32 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    bool Has(u32 key) { return Find(key) != End(); }
    UnkEntity_l6faf58*& At(u32 key) {
        u64 i = 0;
        while (i < count && keys[i] != key)
            ++i;
        return values[i];
    }
    UnkEntity_l6faf58* Get(u32 key) {
        if (!Has(key))
            return nullptr;
        return At(key);
    }
};

struct UnkOwner_l6faf58 {
    u8 pad_0x0[0x40];
    UnkEntityMap_l6faf58 map;  // 0x40
    u8 pad_0x58[0x70];
    UnkWorldGraphHolder* graph;  // 0xc8
};

inline void* UnkEntity_l6faf58::GetNode() {
    if (owner && owner->graph)
        return CWorldGraph_GetNodeAt(owner->graph, index);
    return nullptr;
}

bool fn_71006faf58(UnkEntity_l6faf58* self, bool force, u32 mode, u32 key) {
    UnkEntity_l6faf58* other = self->owner->map.Get(key);
    void* node = self->GetNode();
    if (!other || !node)
        return false;
    return fn_7100ad0294(static_cast<UnkRecord_b257g*>(node), force, mode,
                         static_cast<UnkChild_b257g*>(other->GetNode()));
}
