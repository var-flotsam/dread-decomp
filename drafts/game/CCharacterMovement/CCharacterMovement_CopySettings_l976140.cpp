// CCharacterMovement's unit (tools/tu_map.py, unit 1445): copies the settings of another entity's movement (two
// assigned slots, thirteen words) and the object it refers to, when that movement is a CCharacterMovement too.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkAssignedSlot.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// CCharacterMovement's class (what fn_7100975b3c returns).
__attribute__((visibility("hidden"))) extern base::reflection::CClass g_unk_717273a930;

struct UnkMovementSettings_l976140 {
    UnkAssignedSlot slot_a;  // 0x0
    UnkAssignedSlot slot_b;  // 0x8
    u32 values[13];          // 0x10

    UnkMovementSettings_l976140& operator=(const UnkMovementSettings_l976140& other) {
        if (this != &other) {
            slot_a = other.slot_a;
            slot_b = other.slot_b;
            for (u32 i = 0; i < 13; ++i)
                values[i] = other.values[i];
        }
        return *this;
    }
};

// A weak reference to an object (through its weak handle).
struct UnkWeakRef_l976140 {
    WeakHandle* handle;
};

static inline void AssignWeakRef(UnkWeakRef_l976140& dst, const UnkWeakRef_l976140& src) {
    if (&dst != &src)
        CopyWeakRef(&dst.handle, src.handle);
}

// Any entity's movement component.
struct UnkMovementBase_l976140 {
    virtual const base::reflection::CClass* vf_0x0();
    u8 pad_0x8[0x230 - 0x8];
};

struct UnkCharacterMovement_l976140 : UnkMovementBase_l976140 {
    UnkMovementSettings_l976140 settings;  // 0x230
    UnkWeakRef_l976140 target;             // 0x278
};

struct UnkMovementEntity_l976140 {
    u8 pad_0x0[0x1f0];
    UnkMovementBase_l976140* movement;  // 0x1f0
};

struct UnkMoveCopyFrom_l0d9a1c;
struct UnkSamusMovementOwner_e9390;

void fn_7100976140(UnkMoveCopyFrom_l0d9a1c* to, UnkSamusMovementOwner_e9390* from) {
    auto* self = reinterpret_cast<UnkCharacterMovement_l976140*>(to);
    auto* entity = reinterpret_cast<UnkMovementEntity_l976140*>(from);
    if (!entity)
        return;
    UnkMovementBase_l976140* movement = entity->movement;
    if (!movement)
        return;
    const base::reflection::CClass* type = movement->vf_0x0();
    fn_7100975b3c();
    if (!fn_710009d50c(type, &g_unk_717273a930))
        return;
    const auto* other = static_cast<const UnkCharacterMovement_l976140*>(movement);
    self->settings = other->settings;
    AssignWeakRef(self->target, other->target);
}
