// CChozoCommanderPowerPulseAttack (name from reflection, src/reflection/CChozoCommanderPowerPulseAttack.cpp):
// the two copy assignments its descriptor points at (0x78 bytes, polymorphic: everything after the
// vtable is copied).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkLevel0.h"
#include "game/UnkPolyBase.h"
#include "types.h"

namespace {

struct UnkLevel1 : UnkLevel0 {
    u32 field_0x28[8];
};
struct UnkLevel2 : UnkLevel1 {
    u64 field_0x48;
};
struct UnkLevel3 : UnkLevel2 {
    u64 field_0x50;
};
struct CChozoCommanderPowerPulseAttackValue : UnkLevel3 {
    u16 field_0x58[15];
};

inline CChozoCommanderPowerPulseAttackValue* Assign(
    CChozoCommanderPowerPulseAttackValue* dst, const CChozoCommanderPowerPulseAttackValue* src) {
    if (dst != src)
        *dst = *src;
    return dst;
}
}  // namespace

void* fn_7100439ef8(void* dst, const void* src) {
    return Assign(static_cast<CChozoCommanderPowerPulseAttackValue*>(dst),
                  static_cast<const CChozoCommanderPowerPulseAttackValue*>(src));
}
void* fn_7100439f4c(void* dst, const void* src) {
    return Assign(static_cast<CChozoCommanderPowerPulseAttackValue*>(dst),
                  static_cast<const CChozoCommanderPowerPulseAttackValue*>(src));
}
