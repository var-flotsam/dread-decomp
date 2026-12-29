// CBillboardCollisionComponent's unit (tools/tu_map.py unit 1151): the (re)initialisation: sixteen lock-on
// entries, the keyed table, the per-billboard flag array and the link with the sub-area manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <stdio.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSubAreaCallbackSets.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU883.h"
#include "types.h"

using base::global::CStrId;

// Two arrays that share a count: the keys at +0x0 and the values at +0x8.
struct UnkBbTable_l723f50 {
    u64* keys;
    u64* values;
    u32 count;     // 0x10
    u32 capacity;  // 0x14
    u32 step;      // 0x18
    u32 flags;     // 0x1c
    base::IAllocator* allocator;  // 0x20

    void Reserve(u32 n) {
        u64* new_keys = static_cast<u64*>(allocator->Allocate(n * sizeof(u64), 8, flags));
        u64* new_values = static_cast<u64*>(allocator->Allocate(n * sizeof(u64), 8, flags));
        if (keys) {
            __builtin_memcpy(new_keys, keys, count * sizeof(u64));
            allocator->Free(keys);
        }
        if (values) {
            __builtin_memcpy(new_values, values, count * sizeof(u64));
            allocator->Free(values);
        }
        keys = new_keys;
        values = new_values;
        capacity = n;
    }
};

struct UnkBbDefinition_l723f50 {
    u8 pad_0x0[0x110];
    u32 field_0x110;
};

struct UnkBbOwner_l723f50 {
    u8 pad_0x0[0x10];
    UnkBbDefinition_l723f50* definition;  // 0x10
};

// The component's callback in the sub-area manager's list.
struct UnkBbLink_l723f50 {
    void* dispatcher;

    // Moves the callback to the dispatcher at +0xa60 of `manager`.
    void Connect(void* manager) {
        if (dispatcher) {
            fn_71005c4828(dispatcher, reinterpret_cast<void**>(this));
            dispatcher = nullptr;
        }
        void* to = &static_cast<UnkSubAreaCallbackSets*>(manager)->field_0xa60;
        dispatcher = to;
        fn_71005c41bc(to, reinterpret_cast<UnkCallback_ac3184*>(this));
    }
};

struct UnkBillboardCollision_l723f50 {
    void** vtable;
    u8 pad_0x8[0x128];
    UnkBbOwner_l723f50* owner;  // 0x130
    u8 pad_0x138[8];
    UnkBbTable_l723f50 table;  // 0x140
    base::global::CRntVector<void*> lockons;  // 0x168
    base::global::CRntVector<u32> flags;      // 0x190
    UnkBbLink_l723f50 link;                   // 0x1b8
};
static_assert(__builtin_offsetof(UnkBillboardCollision_l723f50, lockons) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkBillboardCollision_l723f50, flags) == 0x190, "layout");
static_assert(__builtin_offsetof(UnkBillboardCollision_l723f50, link) == 0x1b8, "layout");

struct UnkCollisionContainer;
void fn_71008614c0(UnkCollisionContainer* self);

using UnkBbBuild_l723f50 = void* (*)(UnkBillboardCollision_l723f50*, const CStrId&, const CStrId&, const CStrId&,
                                     const CStrId&, u32, u32, u32, void*, s32, void*, s32, void*, s32, bool,
                                     bool, bool);

// Grows the array to n zeroed elements; a smaller n only lowers the count.
static inline void ResizeZeroed_l723f50(base::global::CRntVector<u32>& array, u32 n) {
    u32 old = array.count;
    if (old < n) {
        u32* data;
        if (array.capacity >= n) {
            data = array.data;
        } else {
            data = static_cast<u32*>(array.allocator->Allocate((u64)n * sizeof(u32), 8, array.flags));
            if (array.data) {
                __builtin_memcpy(data, array.data, (u64)array.count * sizeof(u32));
                array.allocator->Free(array.data);
            }
            old = array.count;
            array.data = data;
            array.capacity = n;
        }
        __builtin_memset(data + old, 0, (u64)(n - old) * sizeof(u32));
        array.count = n;
    } else if (old > n) {
        array.count = n;
    }
}

// The sub-area manager, created on first use.
static inline UnkManager* SubAreaManager_l723f50() {
    if (!g_unk_7101d47360) {
        void* manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return g_unk_7101d47360;
}

void fn_7100723f50(UnkBillboardCollision_l723f50* self) {
    fn_71008614c0(reinterpret_cast<UnkCollisionContainer*>(self));
    self->lockons.count = 0;
    self->lockons.Resize(16);
    self->table.count = 0;
    if (self->table.capacity < 16)
        self->table.Reserve(16);
    for (u32 i = 0; i < 16; ++i) {
        char name[16];
        sprintf(name, "lockon%d", i);
        CStrId id(name, true);
        const CStrId& slot = GameManagerIdTable().field_0x9f0;
        void* entry = reinterpret_cast<UnkBbBuild_l723f50>(self->vtable[0x168 / 8])(
            self, id, id, CStrId::Empty(), slot, 0, 1, 0, nullptr, -1, nullptr, -1, nullptr, -1, false,
            false, true);
        self->lockons.PushBack(entry);
    }
    ResizeZeroed_l723f50(self->flags, self->owner->definition->field_0x110);
    self->link.Connect(SubAreaManager_l723f50());
}
