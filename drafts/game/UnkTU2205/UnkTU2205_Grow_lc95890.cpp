// UnkTU2205: grows a vector of 0x28-byte entries (counted resource reference inside) to a new capacity.
// Names and layouts are placeholders.
#include <new>

#include "base/UnkCountedResource.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "types.h"

struct UnkEntry_7100c95890 {
    u32 field_0x0[6];
    UnkCountedResource* res;
    u64 field_0x20;

    UnkEntry_7100c95890(const UnkEntry_7100c95890& o)
        : field_0x0{o.field_0x0[0], o.field_0x0[1], o.field_0x0[2], o.field_0x0[3], o.field_0x0[4], o.field_0x0[5]}, res(nullptr) {
        UnkCountedResource* r = o.res;
        if (r) {
            ++r->ref_count;
            if (res && --res->ref_count == 0)
                fn_710001737c(res);
            res = r;
        }
        field_0x20 = o.field_0x20;
    }
    ~UnkEntry_7100c95890() {
        if (res && --res->ref_count == 0)
            fn_710001737c(res);
    }
};

void fn_7100c95890(base::global::CRntVector<UnkEntry_7100c95890>* self, u32 n) {
    if (self->capacity >= n)
        return;
    auto* p = static_cast<UnkEntry_7100c95890*>(
        self->allocator->Allocate((u64)n * sizeof(UnkEntry_7100c95890), 8, self->flags));
    if (UnkEntry_7100c95890* src = self->data) {
        UnkEntry_7100c95890* dst = p;
        for (u32 i = 0; i < self->count; ++i, ++dst, ++src)
            {
            new (dst) UnkEntry_7100c95890(*src);
            src->~UnkEntry_7100c95890();
        }
        self->allocator->Free(self->data);
    }
    self->data = p;
    self->capacity = n;
}
