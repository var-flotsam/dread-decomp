// Unit 1115: looks up the entity registered under a key in the owner's table, fetches the graph node of
// both entities and forwards them to a callee. Names and layouts are placeholders.
#include "types.h"

struct UnkWorldGraphHolder;
struct UnkEntity_ad0294;
void* CWorldGraph_GetNodeAt(UnkWorldGraphHolder* self, u32 index);
bool fn_7100ad0294(UnkEntity_ad0294* self, bool force, u32 mode, UnkEntity_ad0294* other);

struct UnkOwner_l6faf58;

struct UnkEntity_l6faf58 {
    u8 pad_0x0[0x8];
    u32 index;  // 0x8
    u8 pad_0xc[0x5c];
    UnkOwner_l6faf58* owner;  // 0x68

    void* GetNode();
};

struct UnkOwner_l6faf58 {
    u8 pad_0x0[0x40];
    UnkEntity_l6faf58** values;  // 0x40
    u32* keys;                   // 0x48
    u32 count;                   // 0x50
    u8 pad_0x54[0x74];
    UnkWorldGraphHolder* graph;  // 0xc8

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
};

inline void* UnkEntity_l6faf58::GetNode() {
    if (owner && owner->graph)
        return CWorldGraph_GetNodeAt(owner->graph, index);
    return nullptr;
}

bool fn_71006faf58(UnkEntity_l6faf58* self, bool force, u32 mode, u32 key) {
    UnkOwner_l6faf58* owner = self->owner;
    UnkEntity_l6faf58* other = nullptr;
    if (owner->Has(key))
        other = owner->At(key);
    if (!owner)
        return false;
    void* node = self->GetNode();
    if (!other || !node)
        return false;
    return fn_7100ad0294(static_cast<UnkEntity_ad0294*>(node), force, mode,
                         static_cast<UnkEntity_ad0294*>(other->GetNode()));
}
