// CAutclastChargeAttack (tools/tu_map.py): whether the owner is already in reach of its target: close to
// it along its facing axis, or (with a navigation record) close to the record's point. Otherwise a clear
// path check from the owner's position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAttack.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCharClassAutclastAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkActorPosition.h"
#include "game/UnkTU2523.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::CType;

struct UnkNavKind_l3b49b8 {
    u8 pad_0x0[0x10];
    u32 field_0x10;
};

struct UnkNavSlot_l3b49b8 {
    u8 pad_0x0[0x10];
    UnkNavKind_l3b49b8* field_0x10;
};

// The point the navigation goes to (CAIGotoPointNavigationState::STarget).
struct UnkNavTarget_l3b49b8 {
    void** vtable;

    base::math::Vector3 Position() const {
        return reinterpret_cast<base::math::Vector3 (*)(const UnkNavTarget_l3b49b8*)>(vtable[0x18 / 8])(this);
    }
};

struct UnkNavRecord_l3b49b8 {
    u8 pad_0x0[0xe8];
    f32 field_0xe8;
    u8 field_0xec;
    u8 pad_0xed[0x120 - 0xed];
    base::reflection::CTypedValue target;  // 0x120

    const UnkNavTarget_l3b49b8* Target() {
        fn_710009d50c(target.type, reinterpret_cast<const CType*>(fn_71007019f0()));
        return base::reflection::refl_ArgValue<UnkNavTarget_l3b49b8>(&target);
    }
    f32 Tolerance() const { return field_0xec ? field_0xe8 : 0.0f; }
};
static_assert(__builtin_offsetof(UnkNavRecord_l3b49b8, target) == 0x120, "layout");

struct UnkNavRecords_l3b49b8 {
    UnkNavSlot_l3b49b8* field_0x0;
    UnkNavRecord_l3b49b8* field_0x8;
};

struct UnkNavigation_l3b49b8 {
    u8 pad_0x0[0xb0];
    UnkNavRecords_l3b49b8* field_0xb0;
};

struct UnkAutclastTunable_l3b49b8 {
    u8 pad_0x0[0x50];
    f32 field_0x50;
};

extern f32 g_unk_7101a2adf8;

bool fn_71003b5a14(CAttack* self, s32 direction);
bool fn_71003b49b8(CAttack* self);

static inline const base::math::Matrix44& Matrix(UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

// The matrix's second and third columns: the actor's up and facing axes.
static inline CVector3D UpAxis(UnkActor* actor) {
    const base::math::Matrix44& m = Matrix(actor);
    return CVector3D{m.m[1], m.m[5], m.m[9]};
}

static inline CVector3D FacingAxis(UnkActor* actor) {
    const base::math::Matrix44& m = Matrix(actor);
    return CVector3D{m.m[2], m.m[6], m.m[10]};
}

static inline CVector3D Translation(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline CVector3D operator-(const CVector3D& a, const CVector3D& b) {
    return CVector3D{a.x - b.x, a.y - b.y, a.z - b.z};
}

static inline f32 Dot(const CVector3D& a, const CVector3D& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline s32 Sign(s32 v) {
    return (v > 0) - (v < 0);
}

// Moves a coordinate to the middle of its 100-unit cell.
static inline void SnapToCellMiddle(f32* c) {
    s32 cell = (s32)*c / 100 * 100;
    *c = (f32)(cell + Sign(cell) * 50);
}

bool fn_71003b49b8(CAttack* self) {
    UnkActor* target = fn_7100d7c990(OwnerActor(self));
    f32 reach = reinterpret_cast<const UnkAutclastTunable_l3b49b8*>(&g_tunable_char_class_autclast_ai_component)->field_0x50;
    reach += g_unk_7101a2adf8;
    reach += 50.0f;

    bool along_x = __builtin_fabsf(Matrix(OwnerActor(self)).m[2]) > 0.95f;
    f32 owner_coordinate = along_x ? OwnerActor(self)->field_0x44 : OwnerActor(self)->field_0x54;
    f32 target_coordinate = along_x ? target->field_0x44 : target->field_0x54;
    if (__builtin_fabsf(owner_coordinate - target_coordinate) < reach)
        return true;

    CVector3D to_target = Translation(target) - Translation(OwnerActor(self));
    if (fn_71003b5a14(self, Dot(to_target, FacingAxis(OwnerActor(self))) > 0.0f))
        return true;

    UnkNavRecords_l3b49b8* records =
        reinterpret_cast<UnkNavigation_l3b49b8*>(OwnerActor(self)->field_0x298)->field_0xb0;
    UnkNavRecord_l3b49b8* record;
    if (records->field_0x0 && records->field_0x0->field_0x10 && records->field_0x0->field_0x10->field_0x10 == 1 &&
        (record = records->field_0x8)) {
        base::math::Vector3 point = record->Target()->Position();
        UnkActor* owner = OwnerActor(self);
        f32 dx = __builtin_fabsf(owner->field_0x44 - point.x);
        f32 dy = __builtin_fabsf(owner->field_0x54 - point.y);
        f32 distance = (dx > dy ? dx : dy) - owner->field_0x37c;
        return distance < record->Tolerance();
    }

    CVector2D up;
    {
        CVector3D axis = UpAxis(OwnerActor(self));
        fn_710007b430(&up, &axis);
    }
    UnkActorPosition position = fn_7100d7b7a8(OwnerActor(self));
    CVector2D from;
    fn_710007b430(&from, reinterpret_cast<const CVector3D*>(&position));
    if (__builtin_fabsf(up.x) > 0.95f)
        SnapToCellMiddle(&from.y);
    else if (__builtin_fabsf(up.y) > 0.95f)
        SnapToCellMiddle(&from.x);
    return fn_71003b514c(reinterpret_cast<UnkAutclastBody_ovb0088*>(self->owner), &from, &up);
}
