// CDropComponent's unit: marks which of eight sectors around the actor a drop may not go into (-1), from the way
// its movement faces and from a side the parameters choose relative to the actor's axes.
// Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCoreXAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkTU55.h"
#include "reflected/CCharClassDropComponent.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkVec3;

// The angle between two neighbouring directions.
extern f32 g_unk_7101a715b8;

// The mark of a closed sector.
static constexpr s32 kClosed = -1;

// What fn_71004dad10 returns for the actor: its drop component is at +0x10.
struct UnkDropRecord_l7c2ac8 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;
};

struct UnkDropMoveState_l7c2ac8 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

// The movement at the actor's +0x218.
struct UnkDropMovement_l7c2ac8 {
    u8 pad_0x0[0x128];
    UnkDropMoveState_l7c2ac8* field_0x128;
    u8 pad_0x130[0x18];
    CVector3D field_0x148;
    u8 pad_0x154[0x10];
    u8 field_0x164;
    u8 pad_0x165[0x87f];
    f32 field_0x9e4;
    f32 field_0x9e8;
};
static_assert(__builtin_offsetof(UnkDropMovement_l7c2ac8, field_0x9e4) == 0x9e4, "layout");

struct UnkDropParams_l7c2ac8 {
    u8 pad_0x0[0x80];
    u32 side;  // 0: none; 1 to 8: which side of the actor
    u8 pad_0x84[0x4];
    bool narrow;
};

static inline Vector3 Column_71007c2ac8(const base::math::Matrix44& m, int i) {
    return Vector3(m.m[i], m.m[i + 4], m.m[i + 8]);
}

static inline Vector3 Negated_71007c2ac8(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

static inline bool IsDoorShield_71007c2ac8(UnkActor* actor) {
    ReflectedObject* life = static_cast<ReflectedObject*>(actor->field_0x1b8);
    return life && fn_710009d50c(life->refl_GetDynamicClass(), fn_71008ddcf0());
}

// The way the actor faces: a door shield looks along its negated x axis, anything else along z.
static inline Vector3 Forward_71007c2ac8(UnkActor* actor) {
    if (IsDoorShield_71007c2ac8(actor))
        return Negated_71007c2ac8(Column_71007c2ac8(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38)), 0));
    return Column_71007c2ac8(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38)), 2);
}

static inline Vector3 Backward_71007c2ac8(UnkActor* actor) {
    if (IsDoorShield_71007c2ac8(actor))
        return Column_71007c2ac8(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38)), 0);
    return Negated_71007c2ac8(
        Column_71007c2ac8(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38)), 2));
}

static inline Vector3 Up_71007c2ac8(UnkActor* actor) {
    return Column_71007c2ac8(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38)), 1);
}

static inline void Set_71007c2ac8(CVector2D* out, const Vector3& v) {
    fn_710007b444(out, reinterpret_cast<const UnkVec3*>(&v));
}

static inline void Project_71007c2ac8(CVector2D* out, const Vector3& v) {
    fn_710007b430(out, reinterpret_cast<const CVector3D*>(&v));
}

// Sector i's mark: closed when it points the way the movement faces, or away from the chosen side.
static inline s32 SectorMark_71007c2ac8(f32 i, bool hasFacing, const CVector2D& facing, bool hasSide, const CVector2D& dir,
                             const UnkDropParams_l7c2ac8* params) {
    f32 angle = g_unk_7101a715b8 * i;
    f32 c = cosf(angle);
    f32 s = sinf(angle);
    s32 mark = 0;
    if (hasFacing && c * facing.x + s * facing.y > 0.7f)
        mark = kClosed;
    if (hasSide && mark == 0 && c * dir.x + s * dir.y < (params->narrow ? 0.8f : 0.1f))
        mark = kClosed;
    return mark;
}

void fn_71007c2ac8(UnkActor* self, UnkDropParams_l7c2ac8* params, s32* sectors) {
    UnkDropMovement_l7c2ac8* movement = static_cast<UnkDropMovement_l7c2ac8*>(self->field_0x218);
    UnkDropRecord_l7c2ac8* record = reinterpret_cast<UnkDropRecord_l7c2ac8*>(fn_71004dad10(self));
    ReflectedObject* component = record ? record->component : nullptr;
    bool restricted = false;
    if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_71007be344()))
        restricted = reinterpret_cast<CCharClassDropComponent*>(component)->bRestrictFloorSectors;

    CVector2D facing = {0.0f, 0.0f};
    bool hasFacing = false;
    if (movement && restricted) {
        if (fn_71010cc3a4(movement) == 1) {
            facing = {-movement->field_0x9e4, -movement->field_0x9e8};
            hasFacing = true;
        } else if (movement->field_0x128 && movement->field_0x128->field_0x10 && (movement->field_0x164 & 0x20)) {
            Set_71007c2ac8(&facing, reinterpret_cast<const Vector3&>(movement->field_0x148));
            hasFacing = true;
        }
    }

    const u32 side = params->side;
    const bool hasSide = side != 0;
    CVector2D dir = {0.0f, 0.0f};
    if (hasSide) {
        switch (side) {
            case 1:
                Set_71007c2ac8(&dir, Forward_71007c2ac8(self));
                break;
            case 2:
                Set_71007c2ac8(&dir, Backward_71007c2ac8(self));
                break;
            case 3:
                Set_71007c2ac8(&dir, Up_71007c2ac8(self));
                break;
            case 4:
                Set_71007c2ac8(&dir, Negated_71007c2ac8(Up_71007c2ac8(self)));
                break;
            case 5: {
                Set_71007c2ac8(&dir, Forward_71007c2ac8(self));
                CVector2D up;
                Project_71007c2ac8(&up, Up_71007c2ac8(self));
                dir = up + dir;
                Normalize(dir);
                break;
            }
            case 6: {
                Set_71007c2ac8(&dir, Forward_71007c2ac8(self));
                CVector2D up;
                Project_71007c2ac8(&up, Up_71007c2ac8(self));
                dir = CVector2D{-up.x, -up.y} + dir;
                Normalize(dir);
                break;
            }
            case 7: {
                Set_71007c2ac8(&dir, Backward_71007c2ac8(self));
                CVector2D up;
                Project_71007c2ac8(&up, Up_71007c2ac8(self));
                dir = up + dir;
                Normalize(dir);
                break;
            }
            case 8: {
                Set_71007c2ac8(&dir, Backward_71007c2ac8(self));
                CVector2D up;
                Project_71007c2ac8(&up, Up_71007c2ac8(self));
                dir = CVector2D{-up.x, -up.y} + dir;
                Normalize(dir);
                break;
            }
        }
    }

    if (!(hasFacing || hasSide)) {
        for (u32 i = 0; i < 8; ++i)
            sectors[i] = 0;
        return;
    }
    sectors[0] = SectorMark_71007c2ac8(0.0f, hasFacing, facing, hasSide, dir, params);
    sectors[1] = SectorMark_71007c2ac8(1.0f, hasFacing, facing, hasSide, dir, params);
    sectors[2] = SectorMark_71007c2ac8(2.0f, hasFacing, facing, hasSide, dir, params);
    sectors[3] = SectorMark_71007c2ac8(3.0f, hasFacing, facing, hasSide, dir, params);
    sectors[4] = SectorMark_71007c2ac8(4.0f, hasFacing, facing, hasSide, dir, params);
    sectors[5] = SectorMark_71007c2ac8(5.0f, hasFacing, facing, hasSide, dir, params);
    sectors[6] = SectorMark_71007c2ac8(6.0f, hasFacing, facing, hasSide, dir, params);
    sectors[7] = SectorMark_71007c2ac8(7.0f, hasFacing, facing, hasSide, dir, params);
}
