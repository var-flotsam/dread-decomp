// behaviortree::CTakumakuChaseAction's unit (tools/tu_map.py unit 1076): the node's run (fn_71006d1394): it
// projects the actor and its target onto the AI's current path segment and, by how far apart they are, has the
// navigation go to a point short of the target, turn on the spot, or back off and play a turn.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/AnimTime.h"
#include "game/UnkActionSend.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2702.h"
#include "game/UnkVec3fOps.h"
#include "game/malloc.h"
#include "game_s2/UnkParams.h"
#include "reflected/CAIGotoPointNavigationState/SPointTarget.h"
#include "reflected/CCharClassTakumakuIgnoreJumpbackTrack.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CType;
using base::reflection::UnkReflValue;

// The two directions a move request faces: one when the target is ahead in x, the other otherwise.
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_710164a7b8;
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_710164a7c4;

extern void* g_unk_7101a25b38[];
extern void* g_unk_7101a25b60[];

struct UnkUnit110Vec2 {
    f32 x;
    f32 y;
    UnkUnit110Vec2() {}
    UnkUnit110Vec2(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkUnit110Vec2(const UnkUnit110Vec2& o) : x(o.x), y(o.y) {}
};

struct UnkPathPoint_l6d1394 {
    CVector2D pos;
    f32 field_0x8;
};

struct UnkTakumakuAI_l6d1394 {
    u8 pad_0x0[0x4c];
    s32 point;  // 0x4c: the current path point, or negative for none
    u8 pad_0x50[0x18];
    UnkPathPoint_l6d1394* points;  // 0x68
    u32 point_count;               // 0x70
    u8 pad_0x74[0x20];
    u8 looped;  // 0x94: whether the path's last point leads back to the first
    u8 pad_0x95[0x14699 - 0x95];
    bool field_0x14699;
    u8 pad_0x1469a[0x14758 - 0x1469a];
    bool field_0x14758;

    // How many segments the path's points make: one fewer than the points unless it loops.
    u32 SegmentCount() const {
        return point_count - ((looped == 0) & (point_count != 0));
    }
};
static_assert(__builtin_offsetof(UnkTakumakuAI_l6d1394, field_0x14758) == 0x14758, "layout");

f32 fn_71006d3e10(UnkTakumakuAI_l6d1394* ai);
const CStrId& fn_71006d3e04(UnkTakumakuAI_l6d1394* ai);
const CStrId& fn_71006d3e20(UnkTakumakuAI_l6d1394* ai);
void fn_71006d3e2c(UnkTakumakuAI_l6d1394* ai);
bool fn_71006d5d68(void* self);

struct UnkTakumakuCharClass_l6d1394 {
    u8 pad_0x0[0x634];
    f32 near_distance;  // 0x634
    f32 far_distance;   // 0x638
};

struct UnkTakumakuChase_l6d1394 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
    u8 pad_0x20[0x10];
    UnkTakumakuAI_l6d1394* ai;                // 0x30
    UnkTakumakuCharClass_l6d1394* charclass;  // 0x38
    Vector3 goal;                             // 0x40
    s32 turns;                                // 0x4c

    void SetGoal(Vector3 v) { goal = v; }
};

// A move request (kind 5) facing one way.
struct UnkMoveParams_l6d1394 {
    void** vtable;
    CVector3D dir;  // 0x8
    bool field_0x14;
    u8 pad_0x15[3];
    f32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20[2];
    bool field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    u8 pad_0x38;
    bool field_0x39;
    u8 pad_0x3a;
    bool field_0x3b;
    u8 pad_0x3c;
    bool field_0x3d;

    UnkMoveParams_l6d1394() {
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        field_0x14 = false;
        field_0x1c = false;
        field_0x20[0] = 0;
        field_0x20[1] = 0;
        vtable = g_unk_7101a25b10 + 2;
        field_0x39 = false;
        field_0x3b = false;
        field_0x3d = false;
        kind = 5;
        field_0x30 = false;
    }
};

// A go-to-point request: the point is held as a reflected value.
struct UnkGotoParams_l6d1394 {
    void** vtable;
    CVector3D dir;  // 0x8
    bool field_0x14;
    u8 pad_0x15[3];
    f32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20[2];
    bool field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    u8 pad_0x38[4];
    bool field_0x3c;
    u8 pad_0x3d;
    bool field_0x3e;
    bool field_0x3f;
    bool field_0x40;
    u8 pad_0x41[7];
    u64 field_0x48[2];
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[5];
    UnkReflValue target;  // 0x70
    bool field_0x88;

    UnkGotoParams_l6d1394() {
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        field_0x14 = false;
        field_0x1c = false;
        field_0x20[0] = 0;
        field_0x20[1] = 0;
        field_0x30 = false;
        field_0x3c = false;
        field_0x3e = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        target = base::reflection::refl_EmptyValue();
        kind = 1;
        vtable = g_unk_7101a25b38 + 2;
        field_0x48[0] = 0;
        field_0x48[1] = 0;
        field_0x58 = false;
        field_0x88 = true;
    }
    ~UnkGotoParams_l6d1394() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target);
    }

    // Stores the object as the target: in place when it already holds a compatible type.
    void SetTarget(const CType* type, const void* object) {
        const CType* current = target.type;
        if (current && target.by_reference == 0 &&
            (current == type ? type->m_copyAssign != nullptr : fn_710009d52c(type, current))) {
            fn_71000a1cc8(&target, type, object);
        } else {
            fn_71000a1c60(&target);
            fn_71000a18d4(&target, type, object, false);
        }
    }
};
static_assert(__builtin_offsetof(UnkGotoParams_l6d1394, target) == 0x70, "layout");

// CAIGotoPointNavigationState::SPointTarget: a point to go to.
struct UnkPointTarget_l6d1394 {
    void** vtable;
    Vector3 pos;
};

static inline const CVector3D& MoveDirection_l6d1394(f32 dx) { return dx > 0.0f ? g_unk_710164a7b8 : g_unk_710164a7c4; }

// A point seen from the side: its x and y.
struct UnkFlatPoint_l6d1394 {
    CVector2D point;
    explicit UnkFlatPoint_l6d1394(const Vector3& v) {
        fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&v));
    }
    const UnkUnit110Vec2* Ptr() const { return reinterpret_cast<const UnkUnit110Vec2*>(&point); }
};

// The point `reach` short of `to` when coming along `dir`, whose reciprocal length is `inv`.
inline Vector3 ShortOf_l6d1394(const Vector3& to, const Vector3& dir, f32 inv, f32 reach) {
    return to - dir * inv * reach;
}

static inline Vector3 PosOf_l6d1394(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

s32 fn_71006d1394(UnkTakumakuChase_l6d1394* self) {
    UnkActor* target = self->actor ? fn_7100d7c990(self->actor) : nullptr;
    UnkAnimationComponent* animation =
        self->actor ? static_cast<UnkAnimationComponent*>(self->actor->field_0x220) : nullptr;
    if (!self->ai)
        return 6;
    UnkNavigation* navigation = fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(self->ai));
    UnkTakumakuAI_l6d1394* ai = self->ai;
    if (!ai)
        return 6;
    if (!animation || !navigation || !self->charclass)
        return 6;

    s32 point = ai->point;
    bool tracking = point >= 0 && !fn_710117b348(animation, CCharClassTakumakuIgnoreJumpbackTrack::refl_GetClass());
    UnkTakumakuCharClass_l6d1394* charclass = self->charclass;
    if (ai->SegmentCount() == 0 || !tracking)
        return 2;

    f32 near_distance = charclass->near_distance;
    f32 far_distance = charclass->far_distance;
    u32 index = point;
    UnkSegment2D segment(ai->points[index].pos,
                         (ai->point_count - 1 == index ? ai->points[0] : ai->points[index + 1]).pos);

    // The actor and its target, each moved onto the segment.
    Vector3 from = PosOf_l6d1394(self->actor);
    {
        UnkUnit110Vec2 on = fn_71001261e8(reinterpret_cast<const UnkUnit110Segment*>(&segment), UnkFlatPoint_l6d1394(from).Ptr());
        from = Vector3(on.x, on.y, 0.0f);
    }
    Vector3 to = PosOf_l6d1394(target);
    {
        UnkUnit110Vec2 on = fn_71001261e8(reinterpret_cast<const UnkUnit110Segment*>(&segment), UnkFlatPoint_l6d1394(to).Ptr());
        to = Vector3(on.x, on.y, 0.0f);
    }

    Vector3 dir(to.x - from.x, 0.0f, to.z - from.z);
    f32 distance = __builtin_fabsf(dir.x);
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->actor->field_0x38));
    Vector3 ahead(m.m[2], m.m[6], m.m[10]);
    f32 facing = Dot(dir, ahead);

    if (distance > far_distance && facing > 0.001f) {
        // Too far: go to a point short of the target.
        self->SetGoal(ShortOf_l6d1394(to, dir, 1.0f / distance, __builtin_fminf(far_distance, distance)));
        UnkGotoParams_l6d1394 params;
        UnkPointTarget_l6d1394 point_target;
        point_target.vtable = g_unk_7101a25b60 + 2;
        point_target.pos = self->goal;
        params.SetTarget(CAIGotoPointNavigationState::SPointTarget::refl_GetClass(), &point_target);
        params.field_0x3f = false;
        params.field_0x40 = true;
        params.dir = MoveDirection_l6d1394(dir.x);
        params.field_0x14 = true;
        params.field_0x18 = 1.0f;
        params.field_0x1c = true;
        fn_71006f4b0c(navigation, &params, 1);
        return 2;
    }

    if (!(distance < near_distance && facing > 0.001f) || self->ai->field_0x14699) {
        // Close enough: stay where the actor is.
        self->goal = from;
        UnkMoveParams_l6d1394 params;
        params.dir = MoveDirection_l6d1394(dir.x);
        params.field_0x14 = true;
        fn_71006f4b0c(navigation, &params, 1);
        return 2;
    }

    // Too close: back off, turning when the AI's speed calls for it.
    f32 limit = near_distance - distance;
    f32 reported = 0.0f;
    if (fn_71010fc778(self->ai, &reported))
        limit = reported < limit ? reported : limit;
    CStrId turn = g_empty_str_id;
    if (fn_71006d3e10(self->ai) > limit) {
        turn = fn_71006d3e04(self->ai);
        fn_71006d3e10(self->ai);
    } else {
        turn = fn_71006d3e20(self->ai);
        fn_71006d3e2c(self->ai);
    }
    if (self->turns != 0 && !fn_710117b348(animation, fn_7100d2b3a8()) &&
        !fn_71011057fc(reinterpret_cast<UnkRobotSoldierAI_A2_b69*>(self->ai)) && fn_71006d5d68(self->ai) &&
        turn.data != &g_string_pool->empty) {
        if (UnkSendAction(animation, turn.data->Key(), 0xf4061ff25a2163d6, 0,
                          base::global::timeline::AllLayers().bits)) {
            if (self->turns > 0 && --self->turns == 0)
                self->ai->field_0x14758 = true;
        }
    }
    self->goal = ShortOf_l6d1394(to, dir, 1.0f / distance, near_distance);
    UnkMoveParams_l6d1394 params;
    params.dir = MoveDirection_l6d1394(dir.x);
    params.field_0x14 = true;
    fn_71006f4b0c(navigation, &params, 1);
    return 2;
}
