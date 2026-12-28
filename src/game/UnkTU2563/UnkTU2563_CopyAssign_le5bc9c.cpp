// Unit 2563 (CMinimapData hint): copy assignment of the keyed array of 0x28-byte entries: clears it, makes
// room for the other's count, then copies the entries and the string id keys.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/UnkTU2563.h"
#include "types.h"

using base::global::CStrId;

struct UnkMinimapId_o0313;
struct UnkBoundsItem_o0313;
template <class V>
using UnkKeyedItems_o0313 = base::global::CRntSmallDictionary<UnkMinimapId_o0313, V>;

// Shrinks both arrays to the count.
void fn_7100e5bdf0(UnkKeyedItems_o0313<UnkBoundsItem_o0313>* self);

struct UnkMinimapEntry_e5bc9c {
    base::math::Vector3 min;  // 0x0
    base::math::Vector3 max;  // 0xc
    CStrId id;  // 0x18
    u16 field_0x20;

    UnkMinimapEntry_e5bc9c(const UnkMinimapEntry_e5bc9c& o)
        : min(o.min), max(o.max), id(o.id), field_0x20(o.field_0x20) {}
};
static_assert(sizeof(UnkMinimapEntry_e5bc9c) == 0x28, "placeholder layout");

struct UnkMinimapEntries_e5bc9c {
    UnkMinimapEntry_e5bc9c* values;  // 0x0
    CStrId* keys;                    // 0x8
    u32 count;                       // 0x10
    u32 capacity;                    // 0x14
};

UnkMinimapEntries_e5bc9c* fn_7100e5bc9c(UnkMinimapEntries_e5bc9c* self, const UnkMinimapEntries_e5bc9c* other) {
    if (self != other) {
        fn_7100e4ee60(reinterpret_cast<UnkIdRecordTable<UnkIdRecord28>*>(self));
        if (other->count != self->capacity) {
            fn_7100e5bdf0(
                reinterpret_cast<UnkKeyedItems_o0313<UnkBoundsItem_o0313>*>(self));
            fn_7100e5ba88(self, other->count);
        }
        self->count = other->count;
        for (u64 i = 0; i < self->count; ++i) {
            const UnkMinimapEntry_e5bc9c& src = other->values[i];
            new (&self->values[i]) UnkMinimapEntry_e5bc9c(src);
        }
        self->count = other->count;
        for (u64 i = 0; i < self->count; ++i)
            new (&self->keys[i]) CStrId(other->keys[i]);
    }
    return self;
}
