// querysystem::CChozoRobotSoldierIsInShootingPositionPathFilter unit: rejects unless the owner's Chozo
// robot soldier AI finds the given object on one of its listed navigation-mesh cells.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkNavMeshHit.h"
#include "types.h"

struct UnkSelf_7100473a08;
UnkNavMeshHit fn_7100473a08(UnkSelf_7100473a08* self, void* owner);

// The part of CChozoRobotSoldierAIComponent this function reads.
struct UnkSoldierAI_l477708 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x14b84];
    u32 field_0x14b8c;  // 0x14b8c
    u8 pad_0x14b90[0x11980];
    base::UnkCountedArray<u16, 1> cells;  // 0x26510: navigation-mesh cells (capacity not known)
};
static_assert(__builtin_offsetof(UnkSoldierAI_l477708, field_0x14b8c) == 0x14b8c, "");
static_assert(__builtin_offsetof(UnkSoldierAI_l477708, cells) == 0x26510, "");

struct UnkFilterActor_l477708 {
    u8 pad_0x0[0x240];
    UnkSoldierAI_l477708* ai;  // 0x240
};

struct UnkFilter_l477708;

static inline bool UnkHasCell_l477708(base::UnkCountedArray<u16, 1>& cells, u16 cell) {
    u16* it = cells.begin();
    u16* end = cells.end();
    for (; it != end; ++it) {
        if (*it == cell)
            break;
    }
    return it != cells.end();
}

bool fn_7100477708(UnkFilter_l477708* self, UnkFilterActor_l477708* owner, void* target) {
    if (owner) {
        UnkSoldierAI_l477708* ai = owner->ai;
        if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710046ea2c())) {
            if (ai->field_0x14b8c != 0) {
                const UnkNavMeshHit hit = fn_7100473a08(reinterpret_cast<UnkSelf_7100473a08*>(ai), target);
                if (hit.IsValid() && UnkHasCell_l477708(ai->cells, hit.cell))
                    return false;
            }
        }
    }
    return true;
}
