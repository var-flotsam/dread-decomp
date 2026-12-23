// CAutclastChargeAttack (tools/tu_map.py): whether the owner is already in reach of its target: close to
// it along its facing axis, or (with a navigation record) close to the record's point. Otherwise a clear
// path check from the owner's position. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAttack.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCharClassAutclastAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkActorPosition.h"
#include "game/UnkTU2523.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkNavKind_l3b49b8 {
    u8 pad_0x0[0x10];
    u32 field_0x10;
};

struct UnkNavSlot_l3b49b8 {
    u8 pad_0x0[0x10];
    UnkNavKind_l3b49b8* field_0x10;
};

struct UnkNavType_l3b49b8 {
    u8 pad_0x0[0x18];
    u64 field_0x18;
};

struct UnkNavObject_l3b49b8 {
    void** vtable;
    base::math::Vector3 Position() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkNavObject_l3b49b8*)>(vtable[0x18 / 8])(this);
    }
};

struct UnkNavRecord_l3b49b8 {
    u8 pad_0x0[0xe8];
    f32 field_0xe8;
    u8 field_0xec;
    u8 pad_0xed[0x120 - 0xed];
    UnkNavObject_l3b49b8* field_0x120;
    UnkNavType_l3b49b8* field_0x128;
    u8 pad_0x130[4];
    u32 field_0x134;
};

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

bool fn_71003b5a14(CAttack* self, bool positive);
bool fn_71003b49b8(CAttack* self);

static inline const base::math::Matrix44& Matrix(UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

static inline void SnapToCellMiddle(f32* c) {
    s32 cell = (s32)*c / 100 * 100;
    s32 sign = (cell > 0) - (cell < 0);
    *c = (f32)(cell + sign * 50);
}

bool fn_71003b49b8(CAttack* self) {
    UnkActor* target = fn_7100d7c990(OwnerActor(self));
    f32 reach = reinterpret_cast<const UnkAutclastTunable_l3b49b8*>(&g_tunable_char_class_autclast_ai_component)->field_0x50;
    reach += g_unk_7101a2adf8;
    reach += 50.0f;

    bool alongX = __builtin_fabsf(Matrix(OwnerActor(self)).m[2]) > 0.95f;
    f32 ownerCoordinate = alongX ? OwnerActor(self)->field_0x44 : OwnerActor(self)->field_0x54;
    f32 targetCoordinate = alongX ? target->field_0x44 : target->field_0x54;
    if (__builtin_fabsf(ownerCoordinate - targetCoordinate) < reach)
        return true;

    f32 tx = target->field_0x44;
    f32 ty = target->field_0x54;
    f32 tz = target->field_0x64;
    UnkActor* ownerActor = OwnerActor(self);
    f32 dx = tx - ownerActor->field_0x44;
    f32 dy = ty - ownerActor->field_0x54;
    f32 dz = tz - ownerActor->field_0x64;
    const base::math::Matrix44& m = Matrix(OwnerActor(self));
    f32 along = dx * m.m[2] + dy * m.m[6] + dz * m.m[10];
    if (fn_71003b5a14(self, along > 0))
        return true;

    UnkNavRecords_l3b49b8* records =
        reinterpret_cast<UnkNavigation_l3b49b8*>(OwnerActor(self)->field_0x298)->field_0xb0;
    UnkNavRecord_l3b49b8* record;
    if (records->field_0x0 && records->field_0x0->field_0x10 && records->field_0x0->field_0x10->field_0x10 == 1 &&
        (record = records->field_0x8)) {
        UnkNavObject_l3b49b8* object = reinterpret_cast<UnkNavObject_l3b49b8*>(&record->field_0x120);
        fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(record->field_0x128),
                      reinterpret_cast<const base::reflection::CType*>(fn_71007019f0()));
        if (record->field_0x134 == 1 || record->field_0x128->field_0x18 < 9)
            object = record->field_0x120;
        base::math::Vector3 point = object->Position();
        UnkActor* owner = OwnerActor(self);
        f32 ax = __builtin_fabsf(owner->field_0x44 - point.x);
        f32 ay = __builtin_fabsf(owner->field_0x54 - point.y);
        f32 distance = (ax > ay ? ax : ay) - owner->field_0x37c;
        return distance < (record->field_0xec ? record->field_0xe8 : 0.0f);
    }

    CVector2D up;
    {
        const base::math::Matrix44& um = Matrix(OwnerActor(self));
        CVector3D axisVec{um.m[1], um.m[5], um.m[9]};
        fn_710007b430(&up, &axisVec);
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
