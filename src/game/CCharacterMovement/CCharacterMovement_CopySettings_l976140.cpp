// CCharacterMovement's unit (tools/tu_map.py, unit 1445): copies the settings of another entity's movement (two
// assigned slots, thirteen words) and the object it refers to, when that movement is a CCharacterMovement too.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkAssignedSlot.h"
#include "game_s2/WeakHandle.h"
#include "base/reflection/ReflectedClass.h"
#include "reflected/CCharacterMovement.h"
#include "reflected/base/tunable/CTunable.h"
#include "reflected/CCharacterMovement/CTunableCharacterMovement.h"
#include "types.h"

// CCharacterMovement's class (what fn_7100975b3c returns).
// The class's description, getter and dynamic getter, as tools/gen_reflection.py writes them; the unit's functions
// below use the getter's result, which the compiler folds to the class object.
struct CCharacterMovement::CTunableCharacterMovement::refl_Description : base::reflection::ClassDescription {
    static constexpr u64 size = sizeof(CTunableCharacterMovement);
    static constexpr auto equals = &refl_Equals;
    static constexpr auto hash = &refl_Hash;
    static constexpr auto type_of = &refl_TypeOf;
    static constexpr auto construct = &refl_Construct;
    static constexpr auto copy_construct = &refl_CopyConstruct;
    static constexpr auto move_construct = &refl_MoveConstruct;
    static constexpr auto destroy = &refl_Destroy;
    static constexpr auto copy_assign = &refl_CopyAssign;
    static constexpr auto move_assign = &refl_MoveAssign;
};
DREAD_REFLECTED_DECLARED_CLASS(CCharacterMovement::CTunableCharacterMovement, base::tunable::CTunable);
const base::reflection::CClass* CCharacterMovement::CTunableCharacterMovement::refl_GetDynamicClass() const { return refl_GetClass(); }
struct CCharacterMovement::refl_Description : base::reflection::ClassDescription {
    static constexpr u64 size = sizeof(CCharacterMovement);
    static constexpr bool abstract = true;
    static constexpr auto equals = &refl_Equals;
    static constexpr auto hash = &refl_Hash;
    static constexpr auto type_of = &refl_TypeOf;
    static constexpr auto destroy = &refl_Destroy;
};
DREAD_REFLECTED_DECLARED_CLASS(CCharacterMovement, CMovementComponent);
const base::reflection::CClass* CCharacterMovement::refl_GetDynamicClass() const { return refl_GetClass(); }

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
    if (!fn_710009d50c(type, CCharacterMovement::refl_GetClass()))
        return;
    const auto* other = static_cast<const UnkCharacterMovement_l976140*>(movement);
    self->settings = other->settings;
    AssignWeakRef(self->target, other->target);
}
