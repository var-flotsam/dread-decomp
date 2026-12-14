// SLogicPathNode unit: erase the 8-byte entry (two words) an index iterator names from a vector and move the
// later entries down one. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkPathPair_l060300 {
    u32 field_0x0;
    u32 field_0x4;
};

static inline void EraseAt_l060300(base::global::CRntVector<UnkPathPair_l060300>* self, u32 index) {
    if (index >= self->count)
        return;
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkPathPair_l060300* dst = &self->data[i];
        u32 a = dst[1].field_0x0;
        u32 b = dst[1].field_0x4;
        dst->field_0x0 = a;
        dst->field_0x4 = b;
    }
    self->count = self->count - 1;
}

void fn_7101060300(base::global::CRntVector<UnkPathPair_l060300>* self, const u32* it) {
    UnkPathPair_l060300* base = reinterpret_cast<UnkPathPair_l060300*>(self);
    u64 offset = (u64)*it * sizeof(UnkPathPair_l060300);
    UnkPathPair_l060300* p = reinterpret_cast<UnkPathPair_l060300*>(reinterpret_cast<char*>(base) + offset);
    EraseAt_l060300(self, (u32)(p - base));
}
