// CChozoCommanderZeroLaserGroundedAttack (tools/tu_map.py): its copy assignment. The array and the
// listener's owner are left alone when assigning to itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "reflected/CChozoCommanderGroundAttack.h"
#include "game/CChozoCommanderZeroLaserGroundedAttackLayout.h"
#include "game_s2/WeakHandle.h"

CChozoCommanderZeroLaserGroundedAttack& CChozoCommanderZeroLaserGroundedAttack::operator=(
    const CChozoCommanderZeroLaserGroundedAttack& other) {
    CChozoCommanderGroundAttack::operator=(other);
    // The plain values up to the words, copied as one block.
    __builtin_memcpy(&field_0x50, &other.field_0x50, 0x14);
    for (int i = 0; i < 3; i++)
        field_0x64.w[i] = other.field_0x64.w[i];
    field_0x70 = other.field_0x70;
    field_0x78 = other.field_0x78;
    __builtin_memcpy(&field_0xa0.field_0x8, &other.field_0xa0.field_0x8, 0x10);
    if (this != &other)
        CopyWeakRef(&field_0xa0.source.ptr, other.field_0xa0.source.ptr);
    return *this;
}

extern "C" void fn_7100448cf8() __attribute__((alias("_ZN38CChozoCommanderZeroLaserGroundedAttackaSERKS_")));
