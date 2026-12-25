// Unit 437 (tools/tu_map.py, CAimComponent by its hint): the aim angle towards the target, relative to
// `base`: from the aim action's shot pose when there is one, else from the shooting point (an offset per
// pose track) to the target, wrapped into (-pi, pi].
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU437.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassIgnoreCalculateAimAngleToTargetTrack.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;

struct UnkAimTurn_ovb0198g;  // The callers' name for the component.

struct UnkSamusAimAction_ovb0115;
bool fn_7100c9adbc(UnkSamusAimAction_ovb0115* self, f32* angle, const base::math::Matrix44* frame, const u64* boneId,
                   const base::math::CVector3D* target, bool flag, bool flag2);

// The pose track names of the id table (UnkGameManagerIdTable) this function reads.
struct UnkAimPoseIds_l3493d8 {
    u8 pad_0x0[0xcb8];
    CStrId field_0xcb8;
    u8 pad_0xcc0[0xfe0 - 0xcc0];
    CStrId field_0xfe0;
    u8 pad_0xfe8[0x12e8 - 0xfe8];
    CStrId field_0x12e8;
    u8 pad_0x12f0[0x17c0 - 0x12f0];
    CStrId field_0x17c0;
    u8 pad_0x17c8[0x1d90 - 0x17c8];
    CStrId field_0x1d90;
};

static inline const UnkAimPoseIds_l3493d8& PoseIds_l3493d8() {
    return reinterpret_cast<const UnkAimPoseIds_l3493d8&>(GameManagerIdTable());
}

struct UnkAimOwner_l3493d8 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkAimOwner_l3493d8, animation) == 0x220, "layout");

struct UnkAimBlock_l3493d8 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkAimComponent_l3493d8 {
    u8 pad_0x0[0x30];
    UnkAimOwner_l3493d8* owner;  // 0x30
    u8 pad_0x38[0x680 - 0x38];
    UnkAimBlock_l3493d8* field_0x680;
};

struct UnkAimInfo_l3493d8 {
    u8 pad_0x0[0x4];
    f32 angle;  // 0x4
    u8 pad_0x8[0x18 - 0x8];
    CVector3D direction;  // 0x18
    CVector3D target;     // 0x24
    u8 pad_0x30[0x48 - 0x30];
    UnkAimBlock_l3493d8* field_0x48;
    CVector3D origin;  // 0x50
};

static inline f32 Yaw_l3493d8(UnkAimComponent_l3493d8* self) {
    return self->owner->xform.GetAngle().y;
}

// The part of `v` that goes along `line`.
static inline CVector3D ProjectOn_l3493d8(const CVector3D& v, const CVector3D& line) {
    return line * (Dot(v, line) / Dot(line, line));
}

static inline bool Changed_l3493d8(const CVector3D& a, const CVector3D& b) {
    return UNK_CHANGED(a.x, b.x) || UNK_CHANGED(a.y, b.y) || UNK_CHANGED(a.z, b.z);
}

static inline CVector3D Position_l3493d8(UnkAimComponent_l3493d8* self) {
    const Transform& xform = self->owner->xform;
    return CVector3D{xform.m[0][3], xform.m[1][3], xform.m[2][3]};
}

static inline const CVector3D& Offset_l3493d8(const base::math::Vector3& v) {
    return reinterpret_cast<const CVector3D&>(v);
}

void fn_71003493d8(UnkAimTurn_ovb0198g* turn, f32* out, f32 base) {
    auto* self = reinterpret_cast<UnkAimComponent_l3493d8*>(turn);
    auto* info = reinterpret_cast<UnkAimInfo_l3493d8*>(out);
    if (!info->field_0x48 || !info->field_0x48->field_0x10) {
        info->angle = 0.0f;
        return;
    }
    UnkAnimationComponent* animation = self->owner->animation;
    UnkTrackAction* action = fn_710070d500(CAnimationComponent_FindTrackByNameHash(animation, 0xf4061ff25a2163d6));
    f32 angle;
    if (action && fn_710009d50c(action->vf_0x18(), fn_7100c9a598())) {
        angle = base;
        if (!fn_710117b348(animation, CCharClassIgnoreCalculateAimAngleToTargetTrack::refl_GetClass())) {
            f32 degrees = 0.0f;
            const base::math::Matrix44& matrix = self->owner->xform.GetMatrix();
            u64 bone = StringCrc64("DC_Shot", 7);
            if (fn_7100c9adbc(reinterpret_cast<UnkSamusAimAction_ovb0115*>(action), &degrees, &matrix, &bone,
                              &info->target, false, false))
                angle = degrees * 3.141592653589793 / 180.0;
        }
    } else {
        CVector3D offset;
        if (fn_710117ae38(self->owner->animation, PoseIds_l3493d8().field_0xfe0.data->Key(), false))
            offset = Offset_l3493d8(g_unk_71726b1758);
        else if (fn_710117ae38(self->owner->animation, PoseIds_l3493d8().field_0x1d90.data->Key(), false))
            offset = Offset_l3493d8(g_unk_71726b1740);
        else if (fn_710117ae38(self->owner->animation, PoseIds_l3493d8().field_0xcb8.data->Key(), false))
            offset = Offset_l3493d8(g_unk_71726b174c);
        else if (fn_710117ae38(self->owner->animation, PoseIds_l3493d8().field_0x12e8.data->Key(), false))
            offset = Offset_l3493d8(g_unk_71726b1764);
        else if (fn_710117ae38(self->owner->animation, PoseIds_l3493d8().field_0x17c0.data->Key(), false))
            offset = Offset_l3493d8(g_unk_71726b1770);
        else if (fn_710117ae38(self->owner->animation, 0x548ed9651a046f0b, false))
            offset = Offset_l3493d8(g_unk_71726b177c);
        else
            offset = CVector3D{0.0f, 0.0f, 0.0f};

        if (Yaw_l3493d8(self) < 0.0f)
            offset.x = -offset.x;
        CVector3D point = Position_l3493d8(self) + offset;
        if (Changed_l3493d8(info->direction, g_unk_710164779c) && !(self->field_0x680 && self->field_0x680->field_0x10))
            point = info->origin + ProjectOn_l3493d8(point - info->origin, info->direction);

        CVector3D aim = Normalized(info->target - point);
        angle = atan2f(aim.y, Yaw_l3493d8(self) < 0.0f ? -aim.x : aim.x);
        if (angle < 0.0f)
            angle += 6.2831855f;
    }
    info->angle = angle - base;
    info->angle = fn_710007a1d0(info->angle);
}
