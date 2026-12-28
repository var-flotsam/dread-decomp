// The copy assignments of the three callback-set array types whose copy constructors are in
// fn_710090dbb4.cpp (fn_710090ce1c and its copies): each truncates the array to nothing, reserves
// the source's capacity and pushes a copy of each source element, through that type's own
// out-of-line Truncate, Reserve and PushBack. fn_710090cf20 is in the CCharClassWaterPoolComponent
// unit, fn_7100a3b7f4 in CChangeStateDoorsLogicAction's, fn_7100a955cc in CThermalDeviceComponent's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CChangeStateDoorsLogicAction.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/UnkCallbackSet_7101a33fa0.h"
#include "game/UnkTU1601.h"

// Truncate (one copy per array type; fn_710090dbb4.cpp).
void fn_7100a3bbc8(UnkCallbackSetVector_7101a33fa0* v, u32 size);
// Reserve (one copy per array type)
// PushBack of a copy (one per array type)

namespace {
template <void (*Truncate)(UnkCallbackSetVector_7101a33fa0*, u32), void (*Reserve)(UnkCallbackSetVector_7101a33fa0*, u32),
          void (*PushBack)(UnkCallbackSetVector_7101a33fa0*, const UnkCallbackSetElem_7101a33fa0*)>
inline UnkCallbackSetVector_7101a33fa0* Assign(UnkCallbackSetVector_7101a33fa0* self,
                                    const UnkCallbackSetVector_7101a33fa0* other) {
    if (self != other) {
        Truncate(self, 0);
        Reserve(self, other->capacity);
        for (const UnkCallbackSetElem_7101a33fa0 *p = other->data, *end = p + other->count; p != end; ++p)
            PushBack(self, p);
    }
    return self;
}
}  // namespace

UnkCallbackSetVector_7101a33fa0* fn_710090cf20(UnkCallbackSetVector_7101a33fa0* self, const UnkCallbackSetVector_7101a33fa0* other) {
    return Assign<fn_710090d2f4, fn_710090d00c, fn_710090d1bc>(self, other);
}

UnkCallbackSetVector_7101a33fa0* fn_7100a3b7f4(UnkCallbackSetVector_7101a33fa0* self, const UnkCallbackSetVector_7101a33fa0* other) {
    return Assign<fn_7100a3bbc8, fn_7100a3b8e0, fn_7100a3ba90>(self, other);
}

UnkCallbackSetVector_7101a33fa0* fn_7100a955cc(UnkCallbackSetVector_7101a33fa0* self, const UnkCallbackSetVector_7101a33fa0* other) {
    return Assign<fn_7100a959a0, fn_7100a956b8, fn_7100a95868>(self, other);
}
