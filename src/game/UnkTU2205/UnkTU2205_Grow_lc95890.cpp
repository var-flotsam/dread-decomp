// UnkTU2205: grows a vector of 0x28-byte entries (a counted asset reference inside) to a new capacity.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/core/CAsset.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkHead_7100c95890 {
    u64 field_0x0;
    u64 field_0x8;
    u64 field_0x10;
};

static inline void AssignAsset_7100c95890(base::core::CAsset** slot, base::core::CAsset* asset) {
    if (*slot != asset) {
        if (asset)
            ++asset->ref_count;
        if (base::core::CAsset* old = *slot) {
            if (--old->ref_count == 0)
                fn_710001737c(old);
        }
        *slot = asset;
    }
}

struct UnkEntry_7100c95890 {
    UnkHead_7100c95890 head;      // 0x0
    base::core::CAsset* asset;    // 0x18
    u64 field_0x20;               // 0x20

    UnkEntry_7100c95890(const UnkEntry_7100c95890& o) : head(o.head), asset(nullptr) {
        AssignAsset_7100c95890(&asset, o.asset);
        field_0x20 = o.field_0x20;
    }
    ~UnkEntry_7100c95890() {
        if (base::core::CAsset* p = asset) {
            if (--p->ref_count == 0)
                fn_710001737c(p);
        }
    }
};

void fn_7100c95890(base::global::CRntVector<UnkEntry_7100c95890>* self, u32 n) {
    if (self->capacity >= n)
        return;
    auto* p = static_cast<UnkEntry_7100c95890*>(
        self->allocator->Allocate((u64)n * sizeof(UnkEntry_7100c95890), 8, self->flags));
    if (UnkEntry_7100c95890* src = self->data) {
        UnkEntry_7100c95890* dst = p;
        for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
            new (dst) UnkEntry_7100c95890(*src);
            src->~UnkEntry_7100c95890();
        }
        self->allocator->Free(self->data);
    }
    self->data = p;
    self->capacity = n;
}
