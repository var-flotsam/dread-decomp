// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"
#include "base/file/IDevice.h"

using base::global::CStrId;


struct UnkRegistryString_l087ddc {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkRegistryKey_l087ddc {
    UnkRegistryString_l087ddc* id;
    UnkRegistryString_l087ddc* path;  // 0x8
};

class UnkRegistryHandler_l087ddc {
public:
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual u32 vf_0x38(UnkRegistryString_l087ddc* const* path);
};

struct UnkRegistryNode_l087ddc {
    UnkRegistryString_l087ddc* key;
    UnkRegistryHandler_l087ddc* value;  // 0x8
    u8 pad_0x10[0x10];
    UnkRegistryNode_l087ddc* next;  // 0x20
};

struct UnkRegistry_l087ddc {
    u8 pad_0x0[0x18];
    UnkRegistryNode_l087ddc** buckets;  // 0x18
    u32 count;                        // 0x20
    u32 capacity;                     // 0x24
    u8 pad_0x28[0x30];
    UnkRegistryHandler_l087ddc* default_a;  // 0x58
    void* context;                        // 0x60
    void (*on_error)(void* context, UnkRegistryHandler_l087ddc* handler, u32 result);  // 0x68

    __attribute__((always_inline)) UnkRegistryHandler_l087ddc** Slot(UnkRegistryString_l087ddc* const* pkey) {
        auto* empty = reinterpret_cast<UnkRegistryString_l087ddc*>(g_unk_7101d592c8.data);
        UnkRegistryString_l087ddc* key = *pkey;
        if (key != empty) {
            if (count == 0)
                return nullptr;
            u32 i = ((u32)(key->hash >> 32) ^ (u32)key->hash) % capacity;
            UnkRegistryNode_l087ddc** bucket = &buckets[i];
            if (!bucket)
                return nullptr;
            for (UnkRegistryNode_l087ddc* n = *bucket; n; n = n->next) {
                if (n->key == key)
                    return &n->value;
            }
            return nullptr;
        }
        return &default_a;
    }

    __attribute__((always_inline)) bool Done(UnkRegistryHandler_l087ddc* handler, u32 result) {
        if (result == 0)
            return true;
        if (result != 1 && on_error)
            on_error(context, handler, result);
        return false;
    }
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100087ddc(UnkRegistry_l087ddc* self, const UnkRegistryKey_l087ddc* key) {
    UnkRegistryHandler_l087ddc** slot = self->Slot(&key->id);
    if (!slot || !*slot)
        return false;
    UnkRegistryHandler_l087ddc* h = *slot;
    return self->Done(h, h->vf_0x38(&key->path));
}
