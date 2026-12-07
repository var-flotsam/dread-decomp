// Unit 2567: destroys an array of 0x100-byte records holding two inline-storage strings and frees both arrays.
// Names and layouts are placeholders.
#include "base/UnkFreedVectorPair.h"
#include "base/global/CRntString.h"
#include "types.h"

struct UnkTwoStringRecord_leb7590 {
    u8 pad_0x0[0x10];
    alignas(8) u8 first[0x80];
    alignas(8) u8 second[0x70];

    ~UnkTwoStringRecord_leb7590() {
        CRntString_Clear(reinterpret_cast<base::global::CRntString*>(second));
        CRntString_Destroy(reinterpret_cast<base::global::CRntString*>(second));
        CRntString_Clear(reinterpret_cast<base::global::CRntString*>(first));
        CRntString_Destroy(reinterpret_cast<base::global::CRntString*>(first));
    }
};
static_assert(sizeof(UnkTwoStringRecord_leb7590) == 0x100, "layout");

void fn_7100eb7590(UnkSecondPtrArray<UnkTwoStringRecord_leb7590>* self) {
    if (self->data)
        for (u64 i = 0; i < self->count; ++i)
            self->data[i].~UnkTwoStringRecord_leb7590();
    self->count = 0;
    if (self->field_0x8)
        self->allocator->Free(self->field_0x8);
    if (self->data)
        self->allocator->Free(self->data);
}
