// CAutomperAutomaticIrradiationAttack (name from reflection,
// src/reflection/CAutomperAutomaticIrradiationAttack.cpp): the two copy assignments its descriptor
// points at (0x40 bytes, polymorphic: everything after the vtable is copied, level by level of the
// class chain).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkLevel0.h"
#include "game/UnkPolyBase.h"
#include "types.h"

namespace {
struct CAutomperAutomaticIrradiationAttackValue : UnkLevel0 {
    u32 field_0x28[6];
};

inline CAutomperAutomaticIrradiationAttackValue* Assign(
    CAutomperAutomaticIrradiationAttackValue* dst, const CAutomperAutomaticIrradiationAttackValue* src) {
    if (dst != src)
        *dst = *src;
    return dst;
}
}  // namespace

void* fn_71003be350(void* dst, const void* src) {
    return Assign(static_cast<CAutomperAutomaticIrradiationAttackValue*>(dst),
                  static_cast<const CAutomperAutomaticIrradiationAttackValue*>(src));
}
void* fn_71003be37c(void* dst, const void* src) {
    return Assign(static_cast<CAutomperAutomaticIrradiationAttackValue*>(dst),
                  static_cast<const CAutomperAutomaticIrradiationAttackValue*>(src));
}
