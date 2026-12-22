// querysystem::CChozoRobotSoldierIsInShootingPositionPathFilter unit: rejects when the owner's Chozo
// robot soldier AI finds the given object on one of its listed navigation-mesh cells. Names and
// layouts are placeholders.
#include "base/UnkCountedArray.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkNavMeshHit.h"
#include "types.h"

// The result of fn_7100473a08, as its definition declares it: the words of a UnkNavMeshHit.
struct UnkValue {
    u32 x;
    u32 y;
    u32 z;
    UnkValue();  // fn_7100287598
    UnkValue(const UnkValue& other) : x(other.x), y(other.y), z(other.z) {}
};

struct UnkSelf_7100473a08;
UnkValue fn_7100473a08(UnkSelf_7100473a08* self, void* owner);

// Owns the looked-up hit and destroys it as a UnkNavMeshHit is.
struct UnkScopedHit_l477708 {
    UnkValue value;
    ~UnkScopedHit_l477708() { fn_710028760c(reinterpret_cast<UnkElem_7100286624*>(&value)); }
    const UnkNavMeshHit& Hit() const { return reinterpret_cast<const UnkNavMeshHit&>(value); }
};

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
                UnkScopedHit_l477708 result{fn_7100473a08(reinterpret_cast<UnkSelf_7100473a08*>(ai), target)};
                const UnkNavMeshHit& hit = result.Hit();
                if (hit.IsValid() && UnkHasCell_l477708(ai->cells, hit.cell))
                    return false;
            }
        }
    }
    return true;
}
