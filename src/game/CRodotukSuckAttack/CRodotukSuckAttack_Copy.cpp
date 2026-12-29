// CRodotukSuckAttack: two identical copies of a layered value's copy constructor (fn_710066c884 and
// fn_710066c8f8, the reflection descriptor's slots 0x30 and 0x38): the base part (vtable
// g_unk_7101a24060, 0x20 bytes at +0x8), then its own vtable g_unk_7101a5da10, the member at +0x28
// (fn_710066c9d8), 0x12 bytes at +0x58 and the member at +0x70
// (fn_7100d62b68).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CRodotukSuckAttack.h"
#include "game/UnkRodotukSuckAttack.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

void fn_710066c9d8(char* self, const char* other);

namespace {
inline void CopyConstruct(char* self, const char* other) {
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    *reinterpret_cast<CAttack*>(self) = *reinterpret_cast<const CAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a5da10[2];
    auto* attack = reinterpret_cast<UnkRodotukSuckAttack_b49a3*>(self);
    auto* source = reinterpret_cast<const UnkRodotukSuckAttack_b49a3*>(other);
    fn_710066c9d8(reinterpret_cast<char*>(&attack->list), reinterpret_cast<const char*>(&source->list));
    __builtin_memcpy(self + 0x58, other + 0x58, 18);
    CPolygonCollectionShape_CopyConstruct(reinterpret_cast<char*>(attack->field_0x70),
                                          reinterpret_cast<const char*>(source->field_0x70));
}
}  // namespace

void fn_710066c884(void* dst, const void* src) {
    CopyConstruct(static_cast<char*>(dst), static_cast<const char*>(src));
}

void fn_710066c8f8(void* dst, const void* src) {
    CopyConstruct(static_cast<char*>(dst), static_cast<const char*>(src));
}
