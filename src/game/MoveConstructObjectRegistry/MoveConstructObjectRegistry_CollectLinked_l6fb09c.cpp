// Unit 1115 (the registry of objects): collects the registered objects behind the neighbour ids that an
// object accepts (null for an id the registry lacks).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkEntity_l6faf58;

bool fn_71006faf58(UnkEntity_l6faf58* self, bool force, u32 mode, u32 key);

// The registry's index from an id to its object, kept as two parallel arrays.
struct UnkObjectIndex_l6fb09c {
    void** values;  // 0x0
    u32* keys;      // 0x8
    u32 count;      // 0x10

    void** End() { return &values[count]; }
    void** Find(u32 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    bool Has(u32 key) { return Find(key) != End(); }
    void*& At(u32 key) {
        u64 i = 0;
        while (i < count && keys[i] != key)
            ++i;
        return values[i];
    }
    void* Get(u32 key) {
        if (!Has(key))
            return nullptr;
        return At(key);
    }
};

struct UnkRegistry_l6fb09c {
    u8 pad_0x0[0x40];
    UnkObjectIndex_l6fb09c index;  // 0x40
};

struct UnkObject_l6fb09c {
    u8 pad_0x0[0x18];
    base::global::CRntVector<u32> neighbours;  // 0x18
    u8 pad_0x40[0x28];
    UnkRegistry_l6fb09c* registry;  // 0x68
};

void fn_71006fb09c(void* source, bool flag, u32 mode, base::global::CRntVector<void*>* out) {
    auto* self = static_cast<UnkObject_l6fb09c*>(source);
    out->count = 0;
    GetDefaultAllocator();
    for (u32 key : self->neighbours) {
        if (fn_71006faf58(reinterpret_cast<UnkEntity_l6faf58*>(self), flag, mode, key))
            out->PushBack(self->registry->index.Get(key));
    }
}
